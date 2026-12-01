# DIY_pulse_oximeter
Hello! I made this project just as a way to make medical equipment with cheaper components(while retaining quality of the measurements)

# Description
The device uses MAX30102 to measure pulse and SpO2, and the microcontroller is Atmega328p(like the one on arduino nano). I am planning to use a 64x32 0.49" OLED screen to display info, and I also integrated a MCP73831 charging circuit for the battery(planning to use 250mAh tiny li-po), and CH340C for quickly writing firmware. It also used DW01A for over-discharge protection, with FS8205A responsible for cutting off power. And finally, AP2112K-3.3TRG1 supplies 3.3V stable current from the battery.

About assembling the PCB, I am going to order from Aivon(cuz JLCPCB doesn't offer PCBA in my country)

# Schematic, PCB
You can view the schematic and PCB layout **[here](https://kicanvas.org/?repo=https://github.com/TeenEngineer/DIY_pulse_oximeter)**
**OR**
Here is the schematic
<img width="929" height="645" alt="2026-12-01_22-52-13" src="https://github.com/user-attachments/assets/47e9eb0d-372d-4e24-8c61-0588a2642e54" />


# PCB
This is the current layout(in 3D):

<img width="648" height="293" alt="2026-12-01_22-50-20" src="https://github.com/user-attachments/assets/f53e8011-c252-46fb-92f2-6289b7a413e7" />
<img width="616" height="293" alt="2026-12-01_22-50-56" src="https://github.com/user-attachments/assets/f147b277-feb3-4cb8-9680-34124af74526" />

# BOM
|Name                                                                  |Price                   |
|----------------------------------------------------------------------|------------------------|
|Bare PCBs 5pcs                                                        |5$                      |
|PCB Assembly for 5pcs                                                 |36$                     |
|Shipping(Fedex, the only cheap option)                                |0$(First order discount)|
|0.49" 64x32 OLED screen(https://ali.click/3mfuk1f, including shipping)|2.68$                   |
|Total                                                                 |44$(in case price of oled goes up                |
