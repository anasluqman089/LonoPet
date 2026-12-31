# LonoPet

LonoPet is a small handheld virtual pet built around an ESP32-S3. It has a
240 x 320 color display, six buttons, an accelerometer, battery monitoring,
a buzzer, and a single RGB status LED. The pet has hunger, happiness,
energy, and hygiene stats that change over time, and its state is saved in the ESP32 flash.

The device also reacts to shaking. A hard shake wakes the pet, shows a dizzy
animation, and slightly raises happiness.


## Features

- Feed, play, sleep, and clean actions
- Persistent pet state using ESP32 Preferences
- Battery percentage from the MAX17048 fuel gauge
- Motion detection with the MPU-6050
- Status LED colors for normal, sleeping, dizzy, and low-stat states
- Confirmation, button, and shake sounds
- 3D-printable enclosure and KiCad PCB design


## Hardware

The main parts are:

- ESP32-S3-WROOM-1U-N16R8
- 2.0 inch ST7789 LCD, 240 x 320
- MPU-6050 accelerometer
- MAX17048 battery fuel gauge
- BQ24075 battery charger
- SK6812 or compatible RGB LED
- Passive buzzer
- Li-ion battery with JST-PH connector

The schematic and PCB files are in the PCB folder. The CAD enclosure and production files are in CAD and Production folder.


### Connections

The firmware currently uses these ESP32 pins:

I2C SDA: 8
I2C SCL: 9

LCD MOSI: 11
LCD SCLK: 12
LCD CS: 10
LCD DC: 13
LCD RST: 14
LCD backlight: 21

Buttons: up 4, down 5, left 6, right 7, A 15, B 16
Buzzer: 17
RGB LED: 48

These are assigned near the top of Firmware/LonoPet.ino. If they do not match
a changed board or schematic, update them there before flashing.


## CAD

Onshape - https://cad.onshape.com/documents/c6f785b2d9a9257b7303e3d1/w/e29e9bc39083d148a622ad4f/e/b392446693ac621c6ac09623?renderMode=0&uiState=6b36029f5a01974e4c096c17

## Using it

Left and right move through Feed, Play, Sleep, and Clean.

A executes the selected action. B wakes the pet if it is sleeping. A second shake can put the pet into a short dizzy state.

Pet stats slowly decrease while it is awake. Sleeping restores energy and pauses the normal awake-time losses.


## Arduino setup

Open Firmware/LonoPet.ino in the Arduino IDE and select an ESP32-S3 board.
Install these libraries before compiling:

- LovyanGFX
- Adafruit MPU6050
- Adafruit Unified Sensor
- Adafruit MAX1704X
- Adafruit NeoPixel

The standard Arduino libraries Arduino.h, Wire.h, and Preferences.h are also
used. Upload the sketch using the ESP32-S3 USB serial port.

## Repository layout

Firmware/LonoPet.ino contains the game logic and display code.

PCB has the KiCad project, schematic, and PCB layout.

CAD contains the STEP model for the enclosure.

Production contains the Gerbers, pick-and-place files, BOM for JLC PCBA and STL parts.

BOM.csv is the combined parts and cost sheet.



## License

This project is released under CC0 1.0, as described in LICENSE.

## Schematics
<img width="1034" height="526" alt="image" src="https://github.com/user-attachments/assets/edfc34f8-fb44-4029-887c-8f15c8ef5e63" />

## PCB 
<img width="481" height="612" alt="image" src="https://github.com/user-attachments/assets/741672a2-f839-4978-91a9-04369f070992" />
<img width="491" height="600" alt="image" src="https://github.com/user-attachments/assets/f6cb355e-cf8c-4030-adc4-cd30ef4d9eb9" />
<img width="356" height="443" alt="image" src="https://github.com/user-attachments/assets/d0c87b07-8b0d-4b87-b85a-1889e4926df6" />

## CAD
<img width="504" height="386" alt="image" src="https://github.com/user-attachments/assets/249887d6-d14d-4073-8b60-de3a74f09ba3" />
<img width="381" height="474" alt="image" src="https://github.com/user-attachments/assets/65bdb316-fe96-44b7-85c4-363af00fbea2" />
<img width="426" height="510" alt="image" src="https://github.com/user-attachments/assets/d728f9d0-5f1b-4d7e-aac7-b43bc5d3182f" />







