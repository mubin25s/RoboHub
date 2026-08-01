/*
 * =========================================================
 *  GAS SENSOR – MQ-2
 * =========================================================
 *  Sensor  : MQ-2 (LPG, Smoke, Hydrogen, Propane, Methane)
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    VCC  -> 5V
 *    GND  -> GND
 *    AO   -> A0   (analog  – gas concentration)
 *    DO   -> D2   (digital – threshold trigger)
 * ---------------------------------------------------------
 *  NOTE: Allow 2-3 min warm-up time before readings
 *        are accurate.
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
const int ANALOG_PIN  = A0;
const int DIGITAL_PIN = 2;
const int BUZZER_PIN  = 8;   // Active buzzer for alarm
const int LED_PIN     = 13;  // Warning LED

// ── Thresholds (adjust after calibration) ─────────────────
const int SAFE_LIMIT    = 300;   // Below this → safe
const int WARNING_LIMIT = 600;   // Below this → warning
                                  // Above this  → danger

// ── Variables ──────────────────────────────────────────────
int  gasAnalog   = 0;
bool gasDetected = false;

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(DIGITAL_PIN, INPUT);
  pinMode(BUZZER_PIN,  OUTPUT);
  pinMode(LED_PIN,     OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN,    LOW);

  Serial.println(F("=== MQ-2 Gas Sensor Monitor ==="));
  Serial.println(F("Warming up... (30 s recommended)"));
  delay(3000); // Short warm-up for demo; use 30 000 for production
  Serial.println(F("Ready!"));
  Serial.println(F("Raw ADC | Digital | Level"));
  Serial.println(F("--------+---------+-------"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  gasAnalog   = analogRead(ANALOG_PIN);
  gasDetected = (digitalRead(DIGITAL_PIN) == HIGH); // HIGH = gas above threshold

  // --- Classify -------------------------------------------
  String level;
  if (gasAnalog < SAFE_LIMIT) {
    level = "SAFE   ";
    digitalWrite(LED_PIN,    LOW);
    digitalWrite(BUZZER_PIN, LOW);
  } else if (gasAnalog < WARNING_LIMIT) {
    level = "WARNING";
    digitalWrite(LED_PIN,    HIGH);
    // Slow beep
    digitalWrite(BUZZER_PIN, HIGH); delay(200);
    digitalWrite(BUZZER_PIN, LOW);
  } else {
    level = "DANGER!";
    digitalWrite(LED_PIN,    HIGH);
    // Fast beep
    digitalWrite(BUZZER_PIN, HIGH); delay(100);
    digitalWrite(BUZZER_PIN, LOW);  delay(100);
  }

  // --- Serial Output --------------------------------------
  Serial.print(gasAnalog);
  Serial.print(F("\t| "));
  Serial.print(gasDetected ? "HIGH" : "LOW ");
  Serial.print(F("     | "));
  Serial.println(level);

  delay(500);
}
