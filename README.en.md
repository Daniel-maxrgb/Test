# Ultimate Console

[Português](README.md) | [English](README.en.md) | [Français](README.fr.md)

A small C++ game for the Arduino Uno, built and tested in Wokwi. It has two modes: **Game**, where you move a character to collect stars, and **Radar**, which displays the distance measured by the ultrasonic sensor.

[Run the Wokwi simulation](https://wokwi.com/projects/483063651347257345)

## How to play

- Move the joystick left or right to move the character.
- Move it up or down to switch between the LCD's two rows.
- Press the joystick button to switch between Game and Radar modes.
- In Game mode, collect the star to increase your score. The score appears briefly on the LCD and is also sent to the Serial Monitor.
- In Radar mode, the measured distance is shown in centimeters and updated every 200 ms.

## Components

- Arduino Uno
- 16x2 LCD
- Analog joystick
- HC-SR04 ultrasonic sensor

## Wiring

| Component | Component pin | Arduino Uno |
| --- | --- | --- |
| 16x2 LCD | RS | 12 |
| 16x2 LCD | E | 11 |
| 16x2 LCD | D4 | 5 |
| 16x2 LCD | D5 | 4 |
| 16x2 LCD | D6 | 3 |
| 16x2 LCD | D7 | 2 |
| 16x2 LCD | VSS, RW, V0 | GND |
| 16x2 LCD | VDD, A | 5V |
| 16x2 LCD | K | GND |
| Joystick | HORZ | A0 |
| Joystick | VERT | A1 |
| Joystick | SEL | A2 |
| Joystick | VCC | 5V |
| Joystick | GND | GND |
| HC-SR04 | TRIG | 8 |
| HC-SR04 | ECHO | 9 |
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |

## Run the project

1. Open the Wokwi link and click **Start Simulation**.
2. Use the virtual joystick to play and press its button to change modes.
3. To view the score and radar readings, open the Serial Monitor at 9600 baud.

The project uses the `LiquidCrystal` library to control the LCD. Wokwi automatically loads the library listed in `libraries.txt`.
