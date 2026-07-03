# Final Smart Solar Farm Protection and Monitoring System

This is the final merged IoT project made from the uploaded PDF and both ZIP packages.
It is a safe academic Wokwi prototype and also includes real-project expansion notes.

## Main Wokwi files
- `diagram.json` - Wokwi circuit layout
- `sketch.ino` - Arduino/ESP32 code for Wokwi
- `SmartFence_Final.ino` - same code with project name
- `libraries.txt` - Wokwi/Arduino libraries

## Final features included
- ESP32 DevKit V1 controller
- SSD1306 OLED display
- Rectangular 4-side electric-fence layout: North, South, East, West
- Main relay for fence power ON/OFF simulation
- North/South/East/West side LEDs
- Alert LED
- Flood danger LED
- Wire-cut alert LED
- Warning buzzer
- PIR motion sensor
- HC-SR04 ultrasonic distance sensor
- Four AI animal classification buttons: Elephant, Cow, Human, Unknown
- Four AI direction buttons: North, South, East, West
- Potentiometer-simulated sensors:
  - Soil moisture
  - Soil pH
  - NPK value
  - Solar voltage
  - Battery voltage
  - Fence voltage / wire-cut detection
  - Rain level
  - Flood level
  - Water level
- Serial Monitor SMS mock
- Firebase JSON mock
- Mobile app notification mock
- GPS location mock

## Tamil explanation
இந்த project ஒரு real high-voltage electric fence circuit இல்லை. Wokwi simulation-ல் relay மற்றும் LEDs மட்டும் fence power-ஐ represent பண்ணும். Flood level அதிகமானால் relay OFF ஆகும். Fence voltage குறைந்தால் wire-cut alert வரும். PIR motion + ultrasonic near distance + animal button + direction button சரியாக இருந்தால் அந்த side LED ON ஆகி buzzer warning வரும்.

## How to run in Wokwi
1. Create a new ESP32 Wokwi project.
2. Replace `diagram.json` with this package `diagram.json`.
3. Replace `sketch.ino` with this package `sketch.ino`.
4. Add `libraries.txt` libraries.
5. Start simulation.
6. Open Serial Monitor at 115200 baud.
7. Press animal and direction buttons, trigger PIR, and adjust ultrasonic distance below 150 cm.

## Important safety note
This prototype is only for academic presentation. It must not be used to build a homemade high-voltage fence. For real farm use, use a certified electric fence energizer and professional installation.
