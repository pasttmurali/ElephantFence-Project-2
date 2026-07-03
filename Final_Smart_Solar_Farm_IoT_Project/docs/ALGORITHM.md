# Algorithm

1. Start ESP32 and OLED.
2. Initialize PCF8574 button expander.
3. Read animal class buttons: Elephant, Cow, Human, Unknown.
4. Read direction buttons: North, South, East, West.
5. Read PIR motion status.
6. Read ultrasonic distance.
7. Read potentiometer values:
   - soil moisture
   - soil pH
   - NPK
   - solar voltage
   - battery voltage
   - fence voltage
   - rain level
   - flood level
   - water level
8. If flood level or water level is dangerous, switch OFF relay and show flood alert.
9. Else if fence voltage is low, switch OFF relay and show wire-cut alert.
10. Else if battery voltage is low, switch OFF relay and show battery alert.
11. Else keep fence power simulation ON.
12. If motion is detected and distance is near and animal + direction are selected:
    - activate that side LED
    - activate alert LED
    - play animal-specific buzzer pattern
13. If soil moisture is low, pH is abnormal or NPK is low, show agriculture alert.
14. Print SMS/GPS/Firebase/mobile app mock output in Serial Monitor.
15. Repeat continuously.
