# DIY_pulse_oximeter
Hello! I made this project just as a way to make medical equipment with cheaper components
**DISCLAIMER!!! THIS IS NOT A TRUE MEDICAL DEVICE!**

# Description
The device uses MAX30102 breakout board(for easy drop in soldering) to measure pulse and SpO2, and the microcontroller is ESP32-C3 which offers Wi-Fi and Bluetooth capabilities that I will need because I'm planning to make an app for it too! This thing has a TP4056 charging board to just drop it in and solder it, and AP2112K-3.3 for regulating and supplying 3.3 volts to the circuit.

# Enclosure & Code
About the enclosure, it's planned(I am not sure about the dimensions of the final product, so I will make the enclosure later). And the firmware in the repo is an example and might not work properly. The firmware will get updated as soon as I get my hands on the PCB and parts

# Usage
You should press a button that wakes up the esp32 from sleep to take the reading. You put your finger on top of the sensor, and wait until the readings are shown on the display. That's it. After some time, the device should go to sleep by itself.

# Schematic, PCB
You can view the schematic and PCB layout **[here](https://kicanvas.org/?repo=https%3A%2F%2Fgithub.com%2FTeenEngineer%2FDIY_pulse_oximeter%2Ftree%2Fmain%2FPCB)**
**OR**
Here is the schematic
<img width="1149" height="782" alt="2026-12-02_22-32-30" src="https://github.com/user-attachments/assets/783d522c-99ed-4dfe-8db7-fbc14eeb9d41" />

# PCB
This is the current layout(in 3D):

<img width="636" height="329" alt="2026-12-02_22-44-50" src="https://github.com/user-attachments/assets/7acabe19-d4c4-454e-8c85-b0e14287634e" />
<img width="605" height="276" alt="2026-12-02_22-45-05" src="https://github.com/user-attachments/assets/8026de00-971b-443c-b475-d6c20041d02b" />

# BOM
|Name                                                                                       |Pcs|Price |
|-------------------------------------------------------------------------------------------|---|------|
|Bare PCBs                                                                                  |5  |$5    |
|PCB Shipping                                                                               |1  |$12   |
|0.49" 64x32 OLED screen(https://ali.click/3mfuk1f, including shipping)                     |1  |$2.8  |
|ESP32-C3 SuperMini(https://ali.click/5uyzs1d, including shipping)                          |1  |$5.07 |
|MAX30102 Breakout Board(https://ali.click/24zzs1i, including shipping)                     |1  |$1.56 |
|1100 mAh li-po 103035 battery(https://ali.click/bo0mu10, including shipping)               |1  |$9.1  |
|TP4056 breakout board(https://ali.click/gt0mu1f, including shipping)                       |1  |$3.5  |
|AP2112K-3.3TRG1(https://www.lcsc.com/product-detail/C51118.html?s_z=n_q_AP2112K-3.3TRG1)   |5  |$0.84 |
|4.7uF capacitor(https://www.lcsc.com/product-detail/C8032.html?s_z=n_q_CL10A475KQ8NNNC)    |10 |$0.13 |
|1uF capacitor(https://www.lcsc.com/product-detail/C2169508.html?s_z=n_q_C0603C105K9RACAUTO)|10 |$0.58 |
|A tiny button(https://www.lcsc.com/product-detail/C221694.html)                            |1  |$2.36 |
|LCSC shipping                                                                              |1  |$14   |
|Total                                                                                      |   |$56.94|
