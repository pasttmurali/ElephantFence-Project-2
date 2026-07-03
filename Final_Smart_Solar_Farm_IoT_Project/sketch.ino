/*
  FINAL SMART SOLAR FARM PROTECTION AND MONITORING SYSTEM
  Academic Wokwi Prototype + Real Project Feature Mapping

  Controller: ESP32 DevKit V1
  Display: SSD1306 OLED

  SAFETY NOTE:
  This is an academic, non-harmful prototype. The relay and LEDs only simulate
  fence power/control. Do not build a homemade high-voltage fence circuit.
  In a real farm, use only a certified agricultural fence energizer.

  Final features included from all uploaded files:
  - Rectangular 4-side farm fence: North, South, East, West
  - ESP32 + OLED display
  - Relay fence power ON/OFF simulation
  - Four side fence LEDs
  - Alert LED, flood danger LED, wire-cut LED
  - PIR motion detection
  - Ultrasonic distance/proximity detection
  - 4 AI animal class buttons: Elephant, Cow, Human, Unknown
  - 4 AI direction buttons: North, South, East, West
  - Potentiometer simulations: soil moisture, soil pH, NPK, solar, battery,
    fence voltage, rain, flood level, and water level
  - Buzzer deterrence patterns
  - SMS, GPS, Firebase and mobile app mock outputs via Serial Monitor

  Why PCF8574 is used:
  The full feature set needs many buttons and sensors. To keep the ESP32 pin map
  clean, 8 pushbuttons are read through a Wokwi-supported PCF8574 I2C expander.
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// -------------------- I2C --------------------
const byte PCF8574_ADDR = 0x20;

// PCF8574 button bit map, active-low
const byte BTN_ELEPHANT_BIT = 0;
const byte BTN_COW_BIT      = 1;
const byte BTN_HUMAN_BIT    = 2;
const byte BTN_UNKNOWN_BIT  = 3;
const byte BTN_NORTH_BIT    = 4;
const byte BTN_SOUTH_BIT    = 5;
const byte BTN_EAST_BIT     = 6;
const byte BTN_WEST_BIT     = 7;

// -------------------- ESP32 pins --------------------
const int PIN_PIR = 13;
const int PIN_ULTRASONIC_TRIG = 5;
const int PIN_ULTRASONIC_ECHO = 18;

const int PIN_RELAY_FENCE = 23;
const int PIN_BUZZER = 4;

const int PIN_LED_NORTH = 33;
const int PIN_LED_SOUTH = 19;
const int PIN_LED_EAST  = 16;
const int PIN_LED_WEST  = 17;
const int PIN_LED_ALERT = 27;
const int PIN_LED_FLOOD = 26;
const int PIN_LED_WIRECUT = 25;

// Potentiometer simulations for unsupported/real-world sensors
const int PIN_SOIL_MOISTURE = 32;
const int PIN_SOIL_PH       = 35;
const int PIN_NPK           = 34;
const int PIN_SOLAR         = 36;  // VP
const int PIN_BATTERY       = 39;  // VN
const int PIN_FENCE_VOLTAGE = 14;
const int PIN_RAIN          = 12;
const int PIN_FLOOD         = 15;
const int PIN_WATER_LEVEL   = 2;

// -------------------- Thresholds --------------------
const float NEAR_DISTANCE_CM = 150.0;
const float FLOOD_DANGER_PERCENT = 65.0;
const float WATER_DANGER_PERCENT = 70.0;
const float RAIN_HEAVY_PERCENT = 75.0;
const float BATTERY_MINIMUM_VOLTAGE = 11.2;
const float FENCE_MINIMUM_KV = 4.5;
const float SOIL_DRY_PERCENT = 30.0;
const float SOIL_PH_LOW = 5.5;
const float SOIL_PH_HIGH = 7.5;
const float NPK_LOW_PERCENT = 35.0;

// Mock GPS base location. Change this for your real farm location.
const float GPS_LATITUDE = 6.9271;
const float GPS_LONGITUDE = 79.8612;

// -------------------- State --------------------
enum AnimalType { ANIMAL_NONE, ANIMAL_ELEPHANT, ANIMAL_COW, ANIMAL_HUMAN, ANIMAL_UNKNOWN };
enum ZoneType { ZONE_NONE, ZONE_NORTH, ZONE_SOUTH, ZONE_EAST, ZONE_WEST };

AnimalType selectedAnimal = ANIMAL_NONE;
ZoneType selectedZone = ZONE_NONE;
byte lastButtonState = 0xFF;

unsigned long lastOledPageChange = 0;
unsigned long lastSerialPrint = 0;
String lastAlertSignature = "";
int oledPage = 0;

// -------------------- Utility functions --------------------
float mapFloat(float x, float inMin, float inMax, float outMin, float outMax) {
  return (x - inMin) * (outMax - outMin) / (inMax - inMin) + outMin;
}

float readPercent(int pin) {
  int raw = analogRead(pin);
  raw = constrain(raw, 0, 4095);
  return constrain(mapFloat(raw, 0, 4095, 0, 100), 0, 100);
}

float readSoilPH() {
  return mapFloat(analogRead(PIN_SOIL_PH), 0, 4095, 3.5, 9.5);
}

float readSolarVoltage() {
  return mapFloat(analogRead(PIN_SOLAR), 0, 4095, 0.0, 24.0);
}

float readBatteryVoltage() {
  return mapFloat(analogRead(PIN_BATTERY), 0, 4095, 9.0, 14.2);
}

float readFenceKV() {
  return mapFloat(analogRead(PIN_FENCE_VOLTAGE), 0, 4095, 0.0, 10.0);
}

float readDistanceCm() {
  digitalWrite(PIN_ULTRASONIC_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_ULTRASONIC_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_ULTRASONIC_TRIG, LOW);

  unsigned long duration = pulseIn(PIN_ULTRASONIC_ECHO, HIGH, 30000);
  if (duration == 0) return 999.0;
  return duration / 58.0;
}

byte readPCF8574() {
  Wire.requestFrom((int)PCF8574_ADDR, 1);
  if (Wire.available()) return Wire.read();
  return 0xFF;
}

bool bitJustPressed(byte currentState, byte previousState, byte bitNo) {
  bool wasHigh = bitRead(previousState, bitNo) == 1;
  bool isLow = bitRead(currentState, bitNo) == 0;
  return wasHigh && isLow;
}

const char* animalText(AnimalType animal) {
  switch (animal) {
    case ANIMAL_ELEPHANT: return "Elephant";
    case ANIMAL_COW: return "Cow";
    case ANIMAL_HUMAN: return "Human";
    case ANIMAL_UNKNOWN: return "Unknown";
    default: return "None";
  }
}

const char* zoneText(ZoneType zone) {
  switch (zone) {
    case ZONE_NORTH: return "North";
    case ZONE_SOUTH: return "South";
    case ZONE_EAST: return "East";
    case ZONE_WEST: return "West";
    default: return "None";
  }
}

String deterrenceText() {
  switch (selectedAnimal) {
    case ANIMAL_ELEPHANT: return "Bee sound";
    case ANIMAL_HUMAN: return "Voice warning";
    case ANIMAL_COW: return "Siren";
    case ANIMAL_UNKNOWN: return "Siren";
    default: return "Monitoring";
  }
}

void readButtons() {
  byte currentState = readPCF8574();

  if (bitJustPressed(currentState, lastButtonState, BTN_ELEPHANT_BIT)) selectedAnimal = ANIMAL_ELEPHANT;
  if (bitJustPressed(currentState, lastButtonState, BTN_COW_BIT)) selectedAnimal = ANIMAL_COW;
  if (bitJustPressed(currentState, lastButtonState, BTN_HUMAN_BIT)) selectedAnimal = ANIMAL_HUMAN;
  if (bitJustPressed(currentState, lastButtonState, BTN_UNKNOWN_BIT)) selectedAnimal = ANIMAL_UNKNOWN;

  if (bitJustPressed(currentState, lastButtonState, BTN_NORTH_BIT)) selectedZone = ZONE_NORTH;
  if (bitJustPressed(currentState, lastButtonState, BTN_SOUTH_BIT)) selectedZone = ZONE_SOUTH;
  if (bitJustPressed(currentState, lastButtonState, BTN_EAST_BIT)) selectedZone = ZONE_EAST;
  if (bitJustPressed(currentState, lastButtonState, BTN_WEST_BIT)) selectedZone = ZONE_WEST;

  lastButtonState = currentState;
}

void setSideLeds(ZoneType zone, bool on) {
  digitalWrite(PIN_LED_NORTH, LOW);
  digitalWrite(PIN_LED_SOUTH, LOW);
  digitalWrite(PIN_LED_EAST, LOW);
  digitalWrite(PIN_LED_WEST, LOW);

  if (!on) return;
  if (zone == ZONE_NORTH) digitalWrite(PIN_LED_NORTH, HIGH);
  else if (zone == ZONE_SOUTH) digitalWrite(PIN_LED_SOUTH, HIGH);
  else if (zone == ZONE_EAST) digitalWrite(PIN_LED_EAST, HIGH);
  else if (zone == ZONE_WEST) digitalWrite(PIN_LED_WEST, HIGH);
  else {
    // If no side is selected yet, blink all sides as a general intrusion prompt.
    bool blink = (millis() / 250) % 2 == 0;
    digitalWrite(PIN_LED_NORTH, blink);
    digitalWrite(PIN_LED_SOUTH, blink);
    digitalWrite(PIN_LED_EAST, blink);
    digitalWrite(PIN_LED_WEST, blink);
  }
}

void updateBuzzer(bool intrusion, bool floodDanger, bool wireCut, bool soilAlert, bool batteryLow) {
  if (floodDanger || wireCut || batteryLow) {
    if ((millis() / 200) % 2 == 0) ledcWriteTone(PIN_BUZZER, 1800);
    else ledcWriteTone(PIN_BUZZER, 0);
    return;
  }

  if (!intrusion) {
    if (soilAlert && ((millis() / 700) % 2 == 0)) ledcWriteTone(PIN_BUZZER, 700);
    else ledcWriteTone(PIN_BUZZER, 0);
    return;
  }

  unsigned long phase = millis();
  switch (selectedAnimal) {
    case ANIMAL_ELEPHANT:
      // Bee-like rapid deterrence pulse
      if ((phase / 120) % 2 == 0) ledcWriteTone(PIN_BUZZER, 2300);
      else ledcWriteTone(PIN_BUZZER, 0);
      break;
    case ANIMAL_HUMAN:
      // Human voice-warning concept simulated using slower warning tone
      if ((phase / 450) % 2 == 0) ledcWriteTone(PIN_BUZZER, 1200);
      else ledcWriteTone(PIN_BUZZER, 0);
      break;
    case ANIMAL_COW:
    case ANIMAL_UNKNOWN:
      // Siren pattern
      if ((phase / 250) % 2 == 0) ledcWriteTone(PIN_BUZZER, 900);
      else ledcWriteTone(PIN_BUZZER, 1600);
      break;
    default:
      ledcWriteTone(PIN_BUZZER, 0);
      break;
  }
}

String mainAlertMessage(bool intrusion, bool floodDanger, bool wireCut, bool batteryLow,
                        bool soilDry, bool soilPHBad, bool npkLow, bool heavyRain) {
  if (floodDanger) return "Flood danger - fence OFF";
  if (wireCut) return "Fence wire cut/fault";
  if (batteryLow) return "Battery low - fence OFF";
  if (intrusion) return String(zoneText(selectedZone)) + " " + String(animalText(selectedAnimal)) + " alert";
  if (soilDry) return "Soil dry - irrigate";
  if (soilPHBad) return "Soil pH abnormal";
  if (npkLow) return "NPK low - fertilizer";
  if (heavyRain) return "Heavy rain warning";
  return "System normal";
}

void updateOLED(bool intrusion, bool fencePower, bool floodDanger, bool wireCut,
                bool batteryLow, bool soilDry, bool soilPHBad, bool npkLow,
                bool heavyRain, float distanceCm, float soilMoisture, float soilPH,
                float npk, float solarV, float batteryV, float fenceKV,
                float rain, float flood, float water) {
  if (millis() - lastOledPageChange > 3000) {
    oledPage = (oledPage + 1) % 4;
    lastOledPageChange = millis();
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);

  if (floodDanger) {
    display.println("FLOOD DANGER");
    display.println("Fence relay: OFF");
    display.print("Flood: "); display.print(flood, 0); display.println("%");
    display.print("Water: "); display.print(water, 0); display.println("%");
    display.println("SMS/App mock sent");
    display.display();
    return;
  }

  if (wireCut) {
    display.println("WIRE CUT ALERT");
    display.print("Zone: "); display.println(zoneText(selectedZone));
    display.print("Fence: "); display.print(fenceKV, 1); display.println(" kV");
    display.println("Check fence line");
    display.println("SMS/App mock sent");
    display.display();
    return;
  }

  if (oledPage == 0) {
    display.println("4-Side Smart Fence");
    display.print("Fence: "); display.println(fencePower ? "POWER ON" : "OFF");
    display.print("Motion side: "); display.println(zoneText(selectedZone));
    display.print("Animal: "); display.println(animalText(selectedAnimal));
    display.print("Dist: "); display.print(distanceCm, 0); display.println(" cm");
    display.print("Alert: "); display.println(intrusion ? "YES" : "NO");
  } else if (oledPage == 1) {
    display.println("Power & Safety");
    display.print("Battery: "); display.print(batteryV, 1); display.println(" V");
    display.print("Solar: "); display.print(solarV, 1); display.println(" V");
    display.print("Fence: "); display.print(fenceKV, 1); display.println(" kV");
    display.print("Rain: "); display.print(rain, 0); display.println("%");
    display.print("Flood: "); display.print(flood, 0); display.println("%");
  } else if (oledPage == 2) {
    display.println("Soil Monitoring");
    display.print("Moisture: "); display.print(soilMoisture, 0); display.println("%");
    display.print("pH: "); display.println(soilPH, 1);
    display.print("NPK: "); display.print(npk, 0); display.println("%");
    display.print("Soil dry: "); display.println(soilDry ? "YES" : "NO");
    display.print("NPK low: "); display.println(npkLow ? "YES" : "NO");
  } else {
    display.println("IoT Mock Output");
    display.print("GPS: "); display.print(GPS_LATITUDE, 3); display.print(","); display.println(GPS_LONGITUDE, 3);
    display.println("SMS: Serial mock");
    display.println("Firebase: JSON mock");
    display.print("Msg: ");
    String msg = mainAlertMessage(intrusion, floodDanger, wireCut, batteryLow, soilDry, soilPHBad, npkLow, heavyRain);
    if (msg.length() > 16) msg = msg.substring(0, 16);
    display.println(msg);
  }

  display.display();
}

void printSmsIfChanged(bool intrusion, bool floodDanger, bool wireCut, bool batteryLow,
                       bool soilDry, bool soilPHBad, bool npkLow, bool heavyRain,
                       bool fencePower) {
  String signature = String(intrusion) + "|" + String(floodDanger) + "|" + String(wireCut) + "|" +
                     String(batteryLow) + "|" + String(soilDry) + "|" + String(soilPHBad) + "|" +
                     String(npkLow) + "|" + String(heavyRain) + "|" + String(selectedAnimal) + "|" + String(selectedZone);
  if (signature == lastAlertSignature) return;
  lastAlertSignature = signature;

  String msg = mainAlertMessage(intrusion, floodDanger, wireCut, batteryLow, soilDry, soilPHBad, npkLow, heavyRain);

  Serial.println();
  Serial.println("----- SMS / APP NOTIFICATION MOCK -----");
  Serial.print("Message: "); Serial.println(msg);
  Serial.print("Farm: FARM_001 | Zone: "); Serial.println(zoneText(selectedZone));
  Serial.print("Animal: "); Serial.println(animalText(selectedAnimal));
  Serial.print("Fence Power: "); Serial.println(fencePower ? "ON" : "OFF");
  Serial.print("GPS: https://maps.google.com/?q="); Serial.print(GPS_LATITUDE, 4); Serial.print(","); Serial.println(GPS_LONGITUDE, 4);
  Serial.println("---------------------------------------");
}

void printFirebaseJson(bool intrusion, bool fencePower, bool floodDanger, bool wireCut,
                       bool batteryLow, bool soilDry, bool soilPHBad, bool npkLow,
                       bool heavyRain, float distanceCm, float soilMoisture,
                       float soilPH, float npk, float solarV, float batteryV,
                       float fenceKV, float rain, float flood, float water) {
  if (millis() - lastSerialPrint < 4000) return;
  lastSerialPrint = millis();

  String msg = mainAlertMessage(intrusion, floodDanger, wireCut, batteryLow, soilDry, soilPHBad, npkLow, heavyRain);

  Serial.println();
  Serial.println("============== FIREBASE JSON MOCK ==============");
  Serial.println("{");
  Serial.println("  \"farm_id\": \"FARM_001\",");
  Serial.println("  \"device_id\": \"ESP32_GATEWAY_01\",");
  Serial.println("  \"prototype\": \"final_academic_wokwi\",");
  Serial.print("  \"fence_power\": \""); Serial.print(fencePower ? "ON" : "OFF"); Serial.println("\",");
  Serial.print("  \"relay_status\": \""); Serial.print(fencePower ? "ON" : "OFF"); Serial.println("\",");
  Serial.print("  \"animal_detected\": "); Serial.print(intrusion ? "true" : "false"); Serial.println(",");
  Serial.print("  \"animal_type\": \""); Serial.print(animalText(selectedAnimal)); Serial.println("\",");
  Serial.print("  \"animal_side\": \""); Serial.print(zoneText(selectedZone)); Serial.println("\",");
  Serial.print("  \"deterrence\": \""); Serial.print(deterrenceText()); Serial.println("\",");
  Serial.print("  \"distance_cm\": "); Serial.print(distanceCm, 1); Serial.println(",");
  Serial.print("  \"flood_status\": \""); Serial.print(floodDanger ? "DANGER" : "SAFE"); Serial.println("\",");
  Serial.print("  \"wire_cut_status\": \""); Serial.print(wireCut ? "FAULT" : "OK"); Serial.println("\",");
  Serial.print("  \"battery_status\": \""); Serial.print(batteryLow ? "LOW" : "OK"); Serial.println("\",");
  Serial.print("  \"soil_moisture_percent\": "); Serial.print(soilMoisture, 1); Serial.println(",");
  Serial.print("  \"soil_ph\": "); Serial.print(soilPH, 1); Serial.println(",");
  Serial.print("  \"npk_percent\": "); Serial.print(npk, 1); Serial.println(",");
  Serial.print("  \"solar_voltage\": "); Serial.print(solarV, 1); Serial.println(",");
  Serial.print("  \"battery_voltage\": "); Serial.print(batteryV, 1); Serial.println(",");
  Serial.print("  \"fence_voltage_kv\": "); Serial.print(fenceKV, 1); Serial.println(",");
  Serial.print("  \"rain_percent\": "); Serial.print(rain, 1); Serial.println(",");
  Serial.print("  \"flood_percent\": "); Serial.print(flood, 1); Serial.println(",");
  Serial.print("  \"water_level_percent\": "); Serial.print(water, 1); Serial.println(",");
  Serial.print("  \"gps_latitude\": "); Serial.print(GPS_LATITUDE, 4); Serial.println(",");
  Serial.print("  \"gps_longitude\": "); Serial.print(GPS_LONGITUDE, 4); Serial.println(",");
  Serial.print("  \"message\": \""); Serial.print(msg); Serial.println("\"");
  Serial.println("}");
  Serial.println("================================================");
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_ULTRASONIC_TRIG, OUTPUT);
  pinMode(PIN_ULTRASONIC_ECHO, INPUT);

  pinMode(PIN_RELAY_FENCE, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED_NORTH, OUTPUT);
  pinMode(PIN_LED_SOUTH, OUTPUT);
  pinMode(PIN_LED_EAST, OUTPUT);
  pinMode(PIN_LED_WEST, OUTPUT);
  pinMode(PIN_LED_ALERT, OUTPUT);
  pinMode(PIN_LED_FLOOD, OUTPUT);
  pinMode(PIN_LED_WIRECUT, OUTPUT);

  analogReadResolution(12);

  Wire.begin(21, 22);

  // Initialize PCF8574 pins as quasi-inputs by writing HIGH to all pins.
  Wire.beginTransmission(PCF8574_ADDR);
  Wire.write(0xFF);
  Wire.endTransmission();
  lastButtonState = readPCF8574();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found. Check SSD1306 wiring and libraries.txt.");
    while (true) delay(100);
  }

  ledcAttach(PIN_BUZZER, 2000, 8);
  ledcWriteTone(PIN_BUZZER, 0);

  digitalWrite(PIN_RELAY_FENCE, LOW);
  digitalWrite(PIN_LED_NORTH, LOW);
  digitalWrite(PIN_LED_SOUTH, LOW);
  digitalWrite(PIN_LED_EAST, LOW);
  digitalWrite(PIN_LED_WEST, LOW);
  digitalWrite(PIN_LED_ALERT, LOW);
  digitalWrite(PIN_LED_FLOOD, LOW);
  digitalWrite(PIN_LED_WIRECUT, LOW);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Final Smart Farm");
  display.println("Solar Protection");
  display.println("4-side fence demo");
  display.println("Safe relay/LED only");
  display.display();

  Serial.println("FINAL SMART SOLAR FARM PROTECTION SYSTEM STARTED");
  Serial.println("Use PCF8574 buttons: Elephant/Cow/Human/Unknown + North/South/East/West");
  Serial.println("Use potentiometers: soil moisture, pH, NPK, solar, battery, fence kV, rain, flood, water");
  Serial.println("Open Serial Monitor at 115200 baud for SMS/Firebase/GPS/mobile mocks.");
}

void loop() {
  readButtons();

  float soilMoisture = readPercent(PIN_SOIL_MOISTURE);
  float soilPH = readSoilPH();
  float npk = readPercent(PIN_NPK);
  float solarV = readSolarVoltage();
  float batteryV = readBatteryVoltage();
  float fenceKV = readFenceKV();
  float rain = readPercent(PIN_RAIN);
  float flood = readPercent(PIN_FLOOD);
  float water = readPercent(PIN_WATER_LEVEL);
  float distanceCm = readDistanceCm();

  bool motionDetected = digitalRead(PIN_PIR) == HIGH;
  bool nearObject = distanceCm <= NEAR_DISTANCE_CM;
  bool classSelected = selectedAnimal != ANIMAL_NONE;
  bool sideSelected = selectedZone != ZONE_NONE;
  bool intrusion = motionDetected && nearObject && classSelected && sideSelected;

  bool floodDanger = (flood >= FLOOD_DANGER_PERCENT) || (water >= WATER_DANGER_PERCENT);
  bool wireCut = fenceKV < FENCE_MINIMUM_KV;
  bool batteryLow = batteryV < BATTERY_MINIMUM_VOLTAGE;
  bool soilDry = soilMoisture <= SOIL_DRY_PERCENT;
  bool soilPHBad = soilPH < SOIL_PH_LOW || soilPH > SOIL_PH_HIGH;
  bool npkLow = npk <= NPK_LOW_PERCENT;
  bool heavyRain = rain >= RAIN_HEAVY_PERCENT;
  bool soilAlert = soilDry || soilPHBad || npkLow;

  // Priority: flood safety > wire cut > battery protection > normal fence power.
  bool fencePower = !floodDanger && !wireCut && !batteryLow;

  digitalWrite(PIN_RELAY_FENCE, fencePower ? HIGH : LOW);
  digitalWrite(PIN_LED_FLOOD, floodDanger ? HIGH : LOW);
  digitalWrite(PIN_LED_WIRECUT, wireCut ? HIGH : LOW);
  digitalWrite(PIN_LED_ALERT, (intrusion || floodDanger || wireCut || batteryLow || soilAlert || heavyRain) ? HIGH : LOW);

  // Side LEDs show the affected intrusion zone. During flood/wire-cut/battery safety, side LEDs stay OFF.
  if (fencePower) setSideLeds(selectedZone, intrusion);
  else setSideLeds(selectedZone, false);

  updateBuzzer(intrusion, floodDanger, wireCut, soilAlert, batteryLow);

  updateOLED(intrusion, fencePower, floodDanger, wireCut, batteryLow,
             soilDry, soilPHBad, npkLow, heavyRain, distanceCm,
             soilMoisture, soilPH, npk, solarV, batteryV, fenceKV,
             rain, flood, water);

  printSmsIfChanged(intrusion, floodDanger, wireCut, batteryLow, soilDry,
                    soilPHBad, npkLow, heavyRain, fencePower);

  printFirebaseJson(intrusion, fencePower, floodDanger, wireCut, batteryLow,
                    soilDry, soilPHBad, npkLow, heavyRain, distanceCm,
                    soilMoisture, soilPH, npk, solarV, batteryV, fenceKV,
                    rain, flood, water);

  delay(100);
}
