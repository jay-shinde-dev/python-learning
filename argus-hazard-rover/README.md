# ARGUS - Hazard-Response Rover

**TECHNEX-26 | Hack the Hardware | Domain: Safety & Disaster Management**

ARGUS (Autonomous Rover for Guarding Unsafe Sites) is an ESP32-based rover that **senses** hazards,
**decides** how serious they are, and **acts** automatically, while showing live status on a display and a log.

![Concept sketch](docs/concept_sketch.png)

## How it works

| Step | What happens |
|------|--------------|
| Sense | Flame, gas/smoke, temperature/humidity, water/rain readings |
| Decide | Classifies the zone as **NORMAL / WARNING / CRITICAL**; a missing or invalid sensor shows a fault, never a false "safe" |
| Act | Warning: pulsing motors, beeping buzzer, blinking LED. Critical: motors stop, continuous buzzer, solid red LED |
| Report | 16x2 LCD status and timestamped serial event log (Wi-Fi dashboard planned for the hardware build) |

### Safety logic
- **Debounce:** a critical reading must repeat 3 times in a row before CRITICAL is declared.
- **Hysteresis:** the state only eases down after 5 seconds of calmer readings, so it does not flicker.
- **Fault handling:** if the temperature sensor returns no data, the state becomes WARNING with "Sensor fault".

## Simulation (Wokwi)
This repository holds the Round 1 simulation code. Parts are stand-ins:

| Real hardware (planned) | Wokwi stand-in | ESP32 pin |
|---|---|---|
| DHT11 | DHT22 | GPIO 4 |
| IR flame sensor | Pushbutton to GND | GPIO 27 |
| MQ-2 gas/smoke sensor | Potentiometer | GPIO 34 |
| Rain/water sensor | Potentiometer | GPIO 35 |
| Active buzzer | Buzzer | GPIO 13 |
| Red LED (+ 220 ohm) | LED | GPIO 14 |
| Left / right motors | Two LEDs | GPIO 16 / 17 |
| 16x2 I2C LCD | LCD 1602 I2C | GPIO 21 (SDA), 22 (SCL) |

### Run it
1. Go to https://wokwi.com and start a new **ESP32** project.
2. Add the parts above and wire them to the listed pins.
3. Add the libraries listed in `libraries.txt` (Library Manager tab).
4. Paste `src/argus_sim.ino` into the code editor and press Start.
5. Try the three states:
   - **Normal:** leave everything at default.
   - **Warning:** set the DHT22 temperature to 40 C or turn the gas potentiometer up.
   - **Critical:** hold the flame button (or push the gas potentiometer to maximum).

## Planned hardware (Round 2)
ESP32, DHT11, IR flame sensor, MQ-2 (with voltage divider), rain sensor, HC-SR04 + IR obstacle sensors,
motor driver and chassis, 16x2 LCD, buzzer, red LED, battery with 5 V buck converter.
The ESP32 will also host its own Wi-Fi access point and a web dashboard with an event log, so no venue Wi-Fi is needed.
Safe test stand-ins will be used (no open flames or hazardous chemicals).

## Notes on originality
Our earlier ATMOS rover (Arduino Nano) was used only as a reference. The controller, decision logic, alert
behaviour and software in this repository are new for this competition.

## Team
Team name: *(add here)*  
Members: *(add names here)*

## Licence
Add a licence of your choice (for example MIT) before sharing publicly, or keep all rights reserved.
