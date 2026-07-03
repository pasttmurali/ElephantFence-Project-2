# Real Project Resources

## Real hardware replacements
| Wokwi prototype | Real project component |
|---|---|
| ESP32 DevKit V1 | ESP32 / industrial ESP32 gateway |
| PIR + ultrasonic | PIR + ultrasonic on each side, or AI camera per side |
| Animal buttons | ESP32-CAM / Raspberry Pi Camera + AI model |
| Direction buttons | Four camera nodes or four side sensor nodes |
| Soil moisture pot | Capacitive soil moisture sensor |
| Soil pH pot | Soil pH sensor |
| NPK pot | RS485 NPK sensor |
| Flood/water pots | Water level/flood sensor |
| Solar/battery pots | Voltage divider + BMS/charge controller data |
| Fence voltage pot | Isolated fence voltage monitoring circuit |
| Serial SMS mock | SIM800L/SIM7600 GSM module |
| Serial GPS mock | NEO-6M or similar GPS module |
| Firebase JSON mock | Firebase/MQTT/ThingsBoard cloud |

## Professional architecture
- Four side detection nodes: North, South, East, West
- Gateway ESP32 collects side-node data
- Camera AI model classifies Elephant/Cow/Human/Unknown
- Certified electric fence energizer is controlled only through a safe low-voltage enable input
- Firebase/mobile app displays live alert, GPS, battery, soil and fence status
- SMS is sent only for critical alerts: animal intrusion, flood, wire cut and battery low
