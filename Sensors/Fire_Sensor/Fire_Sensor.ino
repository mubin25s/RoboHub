/*
 * =========================================================
 *  FIRE / FLAME SENSOR
 * =========================================================
 *  Sensor  : IR Flame Sensor Module (KY-026 / YG1006)
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    VCC  -> 5V
 *    GND  -> GND
 *    AO   -> A0   (analog  – flame intensity)
 *    DO   -> D2   (digital – threshold trigger)
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
const int ANALOG_PIN  = A0;
const int DIGITAL_PIN = 2;
const int BUZZER_PIN  = 8;   // Optional: active buzzer alert

// ── Variables ──────────────────────────────────────────────
int  flameAnalog  = 0;
bool fireDetected = false;

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(DIGITAL_PIN, INPUT);
  pinMode(BUZZER_PIN,  OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println(F("=== Fire / Flame Sensor Monitor ==="));
  Serial.println(F("Analog  | Digital | Alert"));
  Serial.println(F("--------+---------+-------"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  // --- Read sensor ----------------------------------------
  flameAnalog  = analogRead(ANALOG_PIN);
  fireDetected = (digitalRead(DIGITAL_PIN) == LOW); // LOW = flame detected

  // --- Determine alert level ------------------------------
  String alert;
  if (flameAnalog < 200)       { alert = "FIRE!! HIGH INTENSITY"; }
  else if (flameAnalog < 500)  { alert = "FIRE!! LOW  INTENSITY"; }
  else                         { alert = "No Fire              "; }

  // --- Print to Serial Monitor ----------------------------
  Serial.print(flameAnalog);
  Serial.print(F("\t| "));
  Serial.print(fireDetected ? "FIRE" : "SAFE");
  Serial.print(F("     | "));
  Serial.println(alert);

  // --- Buzzer alert ---------------------------------------
  if (fireDetected) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(300);
    digitalWrite(BUZZER_PIN, LOW);
    delay(300);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(500);
}