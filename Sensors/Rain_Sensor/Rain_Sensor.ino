/*
 * =========================================================
 *  RAIN SENSOR
 * =========================================================
 *  Sensor  : FC-37 / YL-83 Rain / Raindrop Module
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    VCC  -> 5V
 *    GND  -> GND
 *    AO   -> A0   (analog output  – moisture level)
 *    DO   -> D2   (digital output – threshold trigger)
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
const int ANALOG_PIN  = A0;   // Analog moisture reading
const int DIGITAL_PIN = 2;    // Digital threshold output

// ── Thresholds ─────────────────────────────────────────────
const int DRY_THRESHOLD  = 900;  // ADC value above this → dry
const int WET_THRESHOLD  = 400;  // ADC value below this → heavy rain

// ── Variables ──────────────────────────────────────────────
int  analogValue  = 0;
bool isRaining    = false;

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(DIGITAL_PIN, INPUT);
  Serial.println(F("=== Rain Sensor Monitor ==="));
  Serial.println(F("Analog  | Digital | Status"));
  Serial.println(F("--------+---------+--------"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  // --- Read sensor ----------------------------------------
  analogValue = analogRead(ANALOG_PIN);
  isRaining   = (digitalRead(DIGITAL_PIN) == LOW); // LOW = rain detected

  // --- Classify moisture level ----------------------------
  String status;
  if (analogValue > DRY_THRESHOLD)       status = "DRY        ";
  else if (analogValue > WET_THRESHOLD)  status = "LIGHT RAIN ";
  else                                   status = "HEAVY RAIN ";

  // --- Print to Serial Monitor ----------------------------
  Serial.print(analogValue);
  Serial.print(F("\t| "));
  Serial.print(isRaining ? "RAIN" : "DRY ");
  Serial.print(F("    | "));
  Serial.println(status);

  delay(500); // Read every 500 ms
}
