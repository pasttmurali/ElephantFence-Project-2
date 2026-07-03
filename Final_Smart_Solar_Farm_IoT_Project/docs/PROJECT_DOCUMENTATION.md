# Final IoT Project Documentation

## Project title
Smart Solar Farm Protection and Monitoring System with AI Animal Detection Concept, 4-Side Fence Monitoring, Soil Monitoring, Flood Safety, Wire-Cut Alert, SMS, GPS, Firebase and Mobile App Dashboard Mock

## Abstract
This project demonstrates an ESP32-based IoT smart farm protection system. The farm is represented as a rectangular land area with four fence sides: North, South, East and West. The system detects animal intrusion using a PIR motion sensor and an ultrasonic distance sensor. AI animal classification is simulated using four buttons: Elephant, Cow, Human and Unknown. AI direction detection is simulated using four buttons: North, South, East and West. Unsupported sensors such as soil pH, NPK, flood level, rain, battery, solar, fence voltage and water level are simulated using potentiometers.

## Problem statement
Traditional electric-fence systems usually do not provide intelligent animal detection, direction identification, soil monitoring, flood safety, wire-cut alerting, battery/solar monitoring or mobile notifications. This project combines farm safety and smart agriculture monitoring into one academic IoT prototype.

## Objectives
1. Build a 4-side rectangular farm fence prototype.
2. Detect animal movement using PIR and ultrasonic sensors.
3. Simulate AI animal classification using buttons.
4. Simulate AI direction/side detection using buttons.
5. Switch OFF fence relay automatically during flood danger.
6. Detect low fence voltage as wire-cut/fault alert.
7. Monitor soil moisture, soil pH and NPK values.
8. Monitor solar, battery, rain, flood and water levels.
9. Display all important values on OLED.
10. Print SMS, GPS, Firebase and mobile app notification mocks in Serial Monitor.

## Component list
| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 DevKit V1 | 1 | Main IoT controller |
| SSD1306 OLED | 1 | Local status display |
| PCF8574 I2C expander | 1 | Reads 8 buttons using I2C |
| Relay module | 1 | Safe fence power simulation |
| PIR sensor | 1 | Motion detection |
| HC-SR04 ultrasonic sensor | 1 | Distance/proximity detection |
| Pushbuttons | 8 | Animal class and direction simulation |
| Potentiometers | 9 | Simulate unsupported sensors |
| LEDs | 7 | 4 side LEDs + alert + flood + wire-cut |
| Buzzer | 1 | Warning/deterrence sound |
| Breadboard | 1 | Presentation layout |

## Sensor simulation table
| Real sensor/function | Wokwi simulation |
|---|---|
| Soil moisture sensor | Potentiometer |
| Soil pH sensor | Potentiometer mapped to pH 3.5-9.5 |
| NPK sensor | Potentiometer mapped to 0-100% |
| Solar voltage sensor | Potentiometer mapped to 0-24 V |
| Battery voltage sensor | Potentiometer mapped to 9.0-14.2 V |
| Fence voltage monitor | Potentiometer mapped to 0-10 kV |
| Rain sensor | Potentiometer |
| Flood sensor | Potentiometer |
| Water level sensor | Potentiometer |
| AI animal classifier | Elephant/Cow/Human/Unknown buttons |
| AI direction detector | North/South/East/West buttons |
| SMS/GPS/Firebase/mobile app | Serial Monitor mock outputs |

## Rule priority
1. Flood danger or high water level: fence relay OFF immediately.
2. Fence voltage low: wire-cut/fault alert and fence relay OFF.
3. Battery low: fence relay OFF to protect system power.
4. Animal intrusion: side LED ON and buzzer deterrence pattern.
5. Soil dry, pH abnormal or NPK low: agriculture alert.
6. Heavy rain: warning alert.
7. Normal condition: fence power ON and system monitoring.

## Animal response logic
| Animal type | Prototype response | Real-project meaning |
|---|---|---|
| Elephant | Bee-like buzzer pattern | Non-lethal elephant deterrence concept |
| Human | Slow warning tone | Voice warning/speaker concept |
| Cow | Siren pattern | Livestock intrusion warning |
| Unknown | Siren pattern | Unknown object alert |

## OLED pages
The OLED rotates through four pages:
1. Fence and intrusion status
2. Power and safety status
3. Soil monitoring status
4. IoT mock output status

Emergency pages such as flood danger and wire-cut alert override the normal page rotation.

## Serial Monitor output
The Serial Monitor prints:
- SMS alert mock
- Mobile app notification mock
- GPS location link mock
- Firebase JSON payload mock

## Real project expansion
For real hardware, replace simulation components with:
- ESP32-CAM or Raspberry Pi camera for animal detection
- YOLO / TensorFlow Lite model for Elephant/Cow/Human classification
- Real soil pH and NPK sensors
- Real flood/water sensor
- SIM800L or similar GSM module for SMS
- GPS module such as NEO-6M
- Firebase or MQTT cloud dashboard
- Certified electric fence energizer control input

## Safety statement
This project must be presented as a safe academic prototype. It does not generate electric shock. The relay and LEDs only represent fence control. Real electric fences require certified energizers and professional installation.
