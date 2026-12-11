# ARGUS – Smart Hazard Detection & Response Rover

### An ESP32-Based Autonomous Safety and Disaster-Response System

ARGUS is a smart robotic rover designed to detect environmental hazards and assist in monitoring potentially dangerous environments. Using an ESP32 microcontroller and a multi-sensor system, the rover monitors flame, gas/smoke, temperature, humidity, and water-related conditions.

The system processes sensor data, classifies environmental conditions into **Normal, Warning, and Critical** states, and initiates appropriate responses through motor control, audible alerts, and visual indicators. An ESP32-hosted Wi-Fi dashboard provides remote monitoring of sensor readings and system status.

## Key Features

- Multi-sensor environmental hazard detection.
- Three-level hazard classification: Normal, Warning, and Critical.
- Automated rover response based on detected conditions.
- Obstacle detection using ultrasonic and IR sensors.
- Real-time monitoring through a Wi-Fi dashboard.
- LCD-based local status display.
- Audible and visual hazard alerts.
- Event logging for monitoring and analysis.
- Fail-safe mechanism for critical conditions and sensor faults.

## Hardware Components

| Component | Function |
|---|---|
| ESP32 | Main controller and Wi-Fi communication |
| DHT11 | Temperature and humidity monitoring |
| MQ-2 | Gas and smoke detection |
| IR Flame Sensor | Flame/infrared detection |
| Rain Sensor | Water presence detection |
| HC-SR04 | Ultrasonic obstacle detection |
| IR Sensors | Obstacle detection |
| L298N / L9110 | Motor driver |
| DC Motors | Rover movement |
| 16×2 LCD | System status display |
| Buzzer | Audible warning |
| Red LED | Visual warning |
| Li-ion Battery | Power supply |

## System Architecture

ARGUS follows a sensor–controller–response architecture.

1. **Sensing:** Environmental sensors collect information about surrounding conditions.
2. **Processing:** ESP32 processes sensor readings and evaluates predefined thresholds.
3. **Classification:** The system determines the current hazard level.
4. **Response:** Motors, buzzer, and LED respond according to the detected condition.
5. **Monitoring:** The LCD and Wi-Fi dashboard display system information.

## Operating Modes

| State | System Response |
|---|---|
| Normal | Normal rover movement and monitoring |
| Warning | Reduced speed, warning buzzer, blinking LED |
| Critical | Automatic motor stop, continuous buzzer, solid red LED |
| Sensor Fault | Fault indication instead of reporting a safe condition |

## Software Architecture

The software is organized into independent functional modules:

- **Sensor Management:** Collects and processes sensor readings.
- **Hazard Classification:** Evaluates thresholds and determines hazard severity.
- **Motor Control:** Manages rover movement and speed.
- **Alert Management:** Controls audible and visual alerts.
- **LCD Interface:** Displays local system information.
- **Web Server:** Hosts the ESP32-based monitoring dashboard.
- **Event Logger:** Records detected events and corresponding sensor conditions.

## Technology Stack

| Category | Technology |
|---|---|
| Microcontroller | ESP32 |
| Programming Language | C++ |
| Framework | Arduino Framework |
| IDE | Arduino IDE / PlatformIO |
| Communication | Wi-Fi |
| Web Interface | HTML, CSS, JavaScript |
| Sensors | DHT11, MQ-2, IR Flame, Rain, HC-SR04 |
| Display | 16×2 LCD (I2C) |
| Version Control | Git & GitHub |

## Safety & Reliability

- Sensor validation and fault detection.
- Confirmation of critical readings to minimize false alarms.
- Hysteresis to prevent unnecessary state switching.
- Separate power regulation for motors and controller.
- Automatic stopping during communication loss in remote-control mode.
- Independent Wi-Fi access point operation without requiring internet connectivity.

## Future Scope

- Camera integration for visual hazard assessment.
- GPS-based location tracking.
- LoRa-based long-range communication.
- Multi-rover coordination and environmental mapping.
- AI-assisted environmental anomaly detection.
- Advanced sensor integration and data analysis.

## Project Objective

The objective of ARGUS is to develop an affordable, modular, and intelligent robotic platform that can assist safety personnel in monitoring hazardous environments, identifying dangerous conditions, and providing timely alerts while reducing unnecessary human exposure to potential risks.

---

**Project Name:** ARGUS  
**Category:** Robotics | Embedded Systems | IoT | Safety & Disaster Management  
**Controller:** ESP32  
**Programming Language:** C++  
**Development Framework:** Arduino Framework
