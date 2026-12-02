# DIY_pulse_oximeter
Hello! I made this project just as a way to make medical equipment with cheaper components(while retaining quality of the measurements)

# Description
The device uses MAX30102 breakout board(for easy drop in soldering) to measure pulse and SpO2, and the microcontroller is ESP32-C3 which offers Wi-Fi and Bluetooth capabilities that I will need because I'm planning to make an app for it too! This thing has a TP4056 charging board(not the module) to just drop it in and solder it, and AP2112K-3.3 for regulating and supplying 3.3 volts to the circuit.

# Schematic, PCB
You can view the schematic and PCB layout **[here](https://kicanvas.org/?repo=https%3A%2F%2Fgithub.com%2FTeenEngineer%2FDIY_pulse_oximeter%2Ftree%2Fmain%2FPCB)**
**OR**
Here is the schematic
<img width="929" height="645" alt="2026-12-01_22-52-13" src="https://github.com/user-attachments/assets/47e9eb0d-372d-4e24-8c61-0588a2642e54" />


# PCB
This is the current layout(in 3D):

<img width="648" height="293" alt="2026-12-01_22-50-20" src="https://github.com/user-attachments/assets/f53e8011-c252-46fb-92f2-6289b7a413e7" />
<img width="616" height="293" alt="2026-12-01_22-50-56" src="https://github.com/user-attachments/assets/f147b277-feb3-4cb8-9680-34124af74526" />

# BOM
|Name                                                                                       |Pcs|Price |
|-------------------------------------------------------------------------------------------|---|------|
|Bare PCBs                                                                                  |5  |$5    |
|PCB Shipping                                                                               |1  |$12   |
|0.49" 64x32 OLED screen(https://ali.click/3mfuk1f, including shipping)                     |1  |$2.8  |
|ESP32-C3 SuperMini(https://ali.click/5uyzs1d, including shipping)                          |1  |$5.07 |
|MAX30102 Breakout Board(https://ali.click/24zzs1i, including shipping)                     |1  |$1.56 |
|AP2112K-3.3TRG1(https://www.lcsc.com/product-detail/C51118.html?s_z=n_q_AP2112K-3.3TRG1)   |5  |$0.84 |
|4.7uF capacitor(https://www.lcsc.com/product-detail/C8032.html?s_z=n_q_CL10A475KQ8NNNC)    |10 |$0.13 |
|1uF capacitor(https://www.lcsc.com/product-detail/C2169508.html?s_z=n_q_C0603C105K9RACAUTO)|10 |$0.58 |
|LCSC shipping                                                                              |1  |$12.49|
|Total                                                                                      |   |$40.47|
