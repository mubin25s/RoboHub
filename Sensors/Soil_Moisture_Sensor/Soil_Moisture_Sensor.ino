/*
 * =========================================================
 *  SOIL MOISTURE SENSOR
 * =========================================================
 *  Sensor  : Resistive / Capacitive Soil Moisture Module
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    VCC  -> 5V  (resistive) or 3.3V (capacitive v1.2)
 *    GND  -> GND
 *    AO   -> A0   (analog output)
 *    DO   -> D2   (optional digital threshold output)
 * ---------------------------------------------------------
 *  NOTE: Resistive sensors corrode over time. Prefer
 *        capacitive sensors for long-term deployments.
 *        Higher ADC value = DRIER soil (inverse scale).
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
const int ANALOG_PIN  = A0;
const int DIGITAL_PIN = 2;

// ── Calibration (adjust for your soil & sensor) ───────────
// Run: dip sensor in dry air → record max value (dry)
//      dip sensor in water   → record min value (wet)
const int SENSOR_DRY = 880;  // ADC reading in dry air
const int SENSOR_WET = 380;  // ADC reading fully submerged

// ── Variables ──────────────────────────────────────────────
int rawValue    = 0;
int moisturePct = 0;

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(DIGITAL_PIN, INPUT);

  Serial.println(F("=== Soil Moisture Sensor Monitor ==="));
  Serial.println(F("Raw ADC | Moisture% | Status"));
  Serial.println(F("--------+----------+----------"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  rawValue = analogRead(ANALOG_PIN);

  // Map raw ADC to 0–100% (inverted – higher ADC = drier)
  moisturePct = map(rawValue, SENSOR_DRY, SENSOR_WET, 0, 100);
  moisturePct = constrain(moisturePct, 0, 100);

  // --- Classify -------------------------------------------
  String status;
  if      (moisturePct < 20)  status = "DRY   – Water plant!";
  else if (moisturePct < 60)  status = "MOIST – OK          ";
  else                        status = "WET   – Too wet!    ";

  // --- Serial Output --------------------------------------
  Serial.print(rawValue);
  Serial.print(F("\t| "));
  Serial.print(moisturePct);
  Serial.print(F("%\t   | "));
  Serial.println(status);

  delay(1000);
}
