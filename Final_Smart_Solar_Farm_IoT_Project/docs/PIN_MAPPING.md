# Final Pin Mapping

## ESP32 pins
| Function | ESP32 pin |
|---|---|
| OLED SDA | GPIO21 |
| OLED SCL | GPIO22 |
| PCF8574 SDA | GPIO21 |
| PCF8574 SCL | GPIO22 |
| PIR OUT | GPIO13 |
| Ultrasonic TRIG | GPIO5 |
| Ultrasonic ECHO | GPIO18 |
| Relay IN | GPIO23 |
| Buzzer | GPIO4 |
| North LED | GPIO33 |
| South LED | GPIO19 |
| East LED | GPIO16 |
| West LED | GPIO17 |
| Alert LED | GPIO27 |
| Flood LED | GPIO26 |
| Wire-cut LED | GPIO25 |
| Soil moisture pot | GPIO32 |
| Soil pH pot | GPIO35 |
| NPK pot | GPIO34 |
| Solar pot | GPIO36 / VP |
| Battery pot | GPIO39 / VN |
| Fence voltage pot | GPIO14 |
| Rain pot | GPIO12 |
| Flood pot | GPIO15 |
| Water level pot | GPIO2 |

## PCF8574 button pins
| PCF8574 pin | Button |
|---|---|
| P0 | Elephant |
| P1 | Cow |
| P2 | Human |
| P3 | Unknown |
| P4 | North |
| P5 | South |
| P6 | East |
| P7 | West |

The PCF8574 is used because the final merged project has many buttons, LEDs and sensors. It keeps the ESP32 pin mapping cleaner.
