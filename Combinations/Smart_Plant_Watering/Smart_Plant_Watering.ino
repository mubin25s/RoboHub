/*
 * =========================================================
 *  COMBINATION – Smart Plant Watering System
 *  Soil Moisture + Water Level + DC Pump Motor + LED + LCD
 * =========================================================
 *  Board   : Arduino Uno / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    Soil Sensor AO  -> A0
 *    Water Level S   -> A1  (power via D7)
 *    Water Level "+" -> D7
 *    Relay IN        -> D4  (controls water pump)
 *    Relay VCC       -> 5V, GND -> GND
 *    Pump            -> Relay COM/NO (external 12V supply)
 *    Green LED       -> D9
 *    Blue  LED       -> D10
 *    Red   LED       -> D11
 *    LCD SDA         -> A4 (I2C), SCL -> A5
 * =========================================================
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ── Pins ───────────────────────────────────────────────────
#define SOIL_PIN        A0
#define WATER_LEVEL_PIN A1
#define WATER_POWER_PIN  7
#define PUMP_RELAY_PIN   4
#define LED_GREEN        9
#define LED_BLUE        10
#define LED_RED         11

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ── Calibration ────────────────────────────────────────────
const int SOIL_DRY    = 880; // ADC in dry air
const int SOIL_WET    = 380; // ADC in water
const int WATER_EMPTY = 100; // Tank almost empty
const int WATER_LOW   = 300; // Low tank level

// ── Thresholds ─────────────────────────────────────────────
const int PUMP_ON_PCT  = 25;  // Start pump below this moisture %
const int PUMP_OFF_PCT = 70;  // Stop pump above this moisture %
const unsigned long PUMP_TIMEOUT_MS = 30000; // Safety: max pump-on time

// ── State ──────────────────────────────────────────────────
bool  pumpActive     = false;
unsigned long pumpStartMs = 0;
unsigned long totalWaterings = 0;

// ───────────────────────────────────────────────────────────
int readSoilPct() {
  int raw = analogRead(SOIL_PIN);
  return constrain(map(raw, SOIL_DRY, SOIL_WET, 0, 100), 0, 100);
}

// ───────────────────────────────────────────────────────────
int readWaterLevel() {
  digitalWrite(WATER_POWER_PIN, HIGH);
  delayMicroseconds(50);
  int val = analogRead(WATER_LEVEL_PIN);
  digitalWrite(WATER_POWER_PIN, LOW);
  return val;
}

// ───────────────────────────────────────────────────────────
void setPump(bool on) {
  digitalWrite(PUMP_RELAY_PIN, on ? HIGH : LOW);
  pumpActive = on;
  if (on) {
    pumpStartMs = millis();
    totalWaterings++;
  }
  Serial.println(on ? F("[PUMP ON]") : F("[PUMP OFF]"));
}

// ───────────────────────────────────────────────────────────
void updateLEDs(int soilPct, int waterLevel) {
  bool waterOk = (waterLevel > WATER_LOW);
  if (!waterOk) {
    // Red = no water in tank
    digitalWrite(LED_RED,   HIGH);
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_BLUE,  LOW);
  } else if (pumpActive) {
    // Blue = watering
    digitalWrite(LED_BLUE,  (millis() / 300) % 2);
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED,   LOW);
  } else if (soilPct < PUMP_ON_PCT) {
    // Red blink = dry soil
    digitalWrite(LED_RED,   (millis() / 500) % 2);
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_BLUE,  LOW);
  } else {
    // Green = soil OK
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED,   LOW);
    digitalWrite(LED_BLUE,  LOW);
  }
}

// ───────────────────────────────────────────────────────────
void updateLCD(int soilPct, int waterLevel) {
  lcd.setCursor(0, 0);
  lcd.print(F("Soil:"));
  if (soilPct < 10) lcd.print(F("  "));
  else if (soilPct < 100) lcd.print(F(" "));
  lcd.print(soilPct);
  lcd.print(F("% "));
  lcd.print(pumpActive ? F("PUMP:ON ") : F("PUMP:OFF"));

  lcd.setCursor(0, 1);
  lcd.print(F("Tank:"));
  if (waterLevel < WATER_EMPTY)  lcd.print(F("EMPTY!     "));
  else if (waterLevel < WATER_LOW) lcd.print(F("LOW        "));
  else { lcd.print(waterLevel); lcd.print(F(" OK       ")); }
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);

  pinMode(SOIL_PIN,        INPUT);
  pinMode(WATER_LEVEL_PIN, INPUT);
  pinMode(WATER_POWER_PIN, OUTPUT);
  pinMode(PUMP_RELAY_PIN,  OUTPUT);
  pinMode(LED_GREEN,       OUTPUT);
  pinMode(LED_BLUE,        OUTPUT);
  pinMode(LED_RED,         OUTPUT);

  digitalWrite(PUMP_RELAY_PIN, LOW); // Pump OFF on start
  digitalWrite(WATER_POWER_PIN, LOW);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0); lcd.print(F("Smart Plant     "));
  lcd.setCursor(0, 1); lcd.print(F("Watering System "));
  delay(2000);
  lcd.clear();

  Serial.println(F("=== Smart Plant Watering System ==="));
}

// ───────────────────────────────────────────────────────────
void loop() {
  int soilPct    = readSoilPct();
  int waterLevel = readWaterLevel();

  // --- Pump safety timeout --------------------------------
  if (pumpActive && (millis() - pumpStartMs > PUMP_TIMEOUT_MS)) {
    Serial.println(F("SAFETY: Pump timeout! Stopping pump."));
    setPump(false);
  }

  // --- Pump logic -----------------------------------------
  bool tankEmpty = (waterLevel < WATER_EMPTY);
  if (!pumpActive && soilPct < PUMP_ON_PCT && !tankEmpty) {
    Serial.print(F("Soil dry ("));
    Serial.print(soilPct);
    Serial.println(F("%). Starting pump."));
    setPump(true);
  } else if (pumpActive && (soilPct >= PUMP_OFF_PCT || tankEmpty)) {
    Serial.print(F("Stopping pump. Soil: "));
    Serial.print(soilPct);
    Serial.println(F("%"));
    setPump(false);
  }

  // --- Outputs --------------------------------------------
  updateLEDs(soilPct, waterLevel);
  updateLCD(soilPct, waterLevel);

  // Serial log every 2 seconds
  static unsigned long lastLog = 0;
  if (millis() - lastLog > 2000) {
    lastLog = millis();
    Serial.print(F("Soil: ")); Serial.print(soilPct);
    Serial.print(F("% | Water: ")); Serial.print(waterLevel);
    Serial.print(F(" | Pump: ")); Serial.print(pumpActive ? "ON" : "OFF");
    Serial.print(F(" | Waterings: ")); Serial.println(totalWaterings);
  }

  delay(200);
}
