#include <Wire.h>
#include "MAX30105.h"
#include "heartRate.h"
#include "spo2_algorithm.h"
#include "esp_sleep.h"
#include "driver/gpio.h"

// Pin definitions for ESP32-C3 SuperMini
#define I2C_SDA_PIN 8
#define I2C_SCL_PIN 9
#define WAKE_BUTTON_PIN 2  // Must be RTC-capable (GPIO 0 - 5)

// Sleep & Finger detection settings
#define IR_FINGER_THRESHOLD 50000     // Minimum IR value to consider a finger present
#define INACTIVITY_TIMEOUT_MS 15000   // Sleep after 15 seconds with no finger

MAX30105 particleSensor;

// --- Heart Rate Variables ---
const byte RATE_SIZE = 4;
byte rates[RATE_SIZE];
byte rateSpot = 0;
long lastBeat = 0;
float beatsPerMinute = 0;
int beatAvg = 0;

// --- SpO2 Algorithm Buffers (100 samples = 4 seconds at 25Hz effective) ---
#define BUFFER_LENGTH 100
uint32_t irBuffer[BUFFER_LENGTH];
uint32_t redBuffer[BUFFER_LENGTH];
int32_t spo2;
int8_t validSPO2;
int32_t heartRateAlgo;
int8_t validHeartRate;

unsigned long noFingerStartTime = 0;
bool fingerWasPresent = false;

void goToSleep() {
  Serial.println("No finger detected or button held. Shutting down sensor and sleeping...");
  delay(100);

  // 1. Put MAX30102 into ultra-low-power shutdown (~0.7 uA)
  particleSensor.shutDown();

  // 2. Configure GPIO 2 pull-up and lock its state during deep sleep
  pinMode(WAKE_BUTTON_PIN, INPUT_PULLUP);
  gpio_hold_en((gpio_num_t)WAKE_BUTTON_PIN);
  gpio_deep_sleep_hold_en();

  // 3. Wake when GPIO 2 is pulled LOW (button pressed to GND)
  esp_deep_sleep_enable_gpio_wakeup(1ULL << WAKE_BUTTON_PIN, ESP_GPIO_WAKEUP_GPIO_LOW);

  esp_deep_sleep_start();
}

void setup() {
  Serial.begin(115200);
  delay(500);  // Give native USB CDC a moment to enumerate

  // Release GPIO 2 hold state from any previous deep sleep
  gpio_hold_dis((gpio_num_t)WAKE_BUTTON_PIN);
  pinMode(WAKE_BUTTON_PIN, INPUT_PULLUP);

  // Initialize I2C on ESP32-C3 SuperMini pins
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("MAX30102 not found. Check SDA (8), SCL (9), and 3V3 power!");
    while (1) {
      delay(100);
    }
  }

  // Wake sensor in case it was previously put into shutdown
  particleSensor.wakeUp();

  // Sensor configuration optimized for SpO2 + Heart Rate
  byte ledBrightness = 60;  // 0 = Off to 255 = 50mA (~12mA is gentle & accurate)
  byte sampleAverage = 4;   // Average 4 samples per reading
  byte ledMode = 2;         // 2 = Red + IR (required for SpO2)
  int sampleRate = 100;     // 100 samples per second
  int pulseWidth = 411;     // 411 us (18-bit ADC resolution)
  int adcRange = 4096;      // 4096 nA full scale

  particleSensor.setup(ledBrightness, sampleAverage, ledMode, sampleRate, pulseWidth, adcRange);
  particleSensor.setPulseAmplitudeRed(0x1F);
  particleSensor.setPulseAmplitudeGreen(0);  // MAX30102 has no green LED

  Serial.println("Ready. Place finger on sensor...");
  noFingerStartTime = millis();
}

void loop() {
  // Optional: Manual sleep if user presses the wake button for > 1.5 seconds while awake
  if (digitalRead(WAKE_BUTTON_PIN) == LOW) {
    unsigned long pressStart = millis();
    while (digitalRead(WAKE_BUTTON_PIN) == LOW) {
      if (millis() - pressStart > 1500) {
        // Wait until button is released so it doesn't immediately re-trigger wake
        while (digitalRead(WAKE_BUTTON_PIN) == LOW) delay(10);
        goToSleep();
      }
      delay(10);
    }
  }

  // Check if a finger is on the sensor
  long irValue = particleSensor.getIR();

  if (irValue < IR_FINGER_THRESHOLD) {
    if (fingerWasPresent) {
      Serial.println("Finger removed.");
      fingerWasPresent = false;
      beatAvg = 0;
      noFingerStartTime = millis();
    }

    // Enter deep sleep after INACTIVITY_TIMEOUT_MS without a finger
    if (millis() - noFingerStartTime > INACTIVITY_TIMEOUT_MS) {
      goToSleep();
    }

    delay(50);
    return;
  }

  // Finger is present
  fingerWasPresent = true;
  noFingerStartTime = millis();

  // 1. Collect 100 Red & IR samples for SpO2 calculation
  for (byte i = 0; i < BUFFER_LENGTH; i++) {
    while (!particleSensor.available()) {
      particleSensor.check();
    }

    redBuffer[i] = particleSensor.getRed();
    irBuffer[i] = particleSensor.getIR();
    particleSensor.nextSample();

    // Run real-time beat detection on each IR sample
    if (checkForBeat(irBuffer[i])) {
      long delta = millis() - lastBeat;
      lastBeat = millis();
      beatsPerMinute = 60.0 / (delta / 1000.0);

      if (beatsPerMinute < 255 && beatsPerMinute > 20) {
        rates[rateSpot++] = (byte)beatsPerMinute;
        rateSpot %= RATE_SIZE;

        beatAvg = 0;
        for (byte x = 0; x < RATE_SIZE; x++) {
          beatAvg += rates[x];
        }
        beatAvg /= RATE_SIZE;
      }
    }

    // Abort early if finger is lifted mid-sample
    if (irBuffer[i] < IR_FINGER_THRESHOLD) {
      return;
    }
  }

  // 2. Calculate SpO2 and algorithm HR from the 100-sample window
  maxim_heart_rate_and_oxygen_saturation(
    irBuffer, BUFFER_LENGTH, redBuffer,
    &spo2, &validSPO2, &heartRateAlgo, &validHeartRate
  );

  // 3. Print results
  Serial.print("BPM (Beat Avg): ");
  Serial.print(beatAvg);
  Serial.print(" | SpO2: ");
  if (validSPO2) {
    Serial.print(spo2);
    Serial.println("%");
  } else {
    Serial.println("Calculating...");
  }
}