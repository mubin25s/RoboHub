/*
 * =========================================================
 *  LIGHT SENSOR – LDR (Light-Dependent Resistor)
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring (voltage divider):
 *    5V ──[LDR]──+──[10kΩ]── GND
 *                |
 *               A0
 *
 *  Alternative: Use pre-built LDR module
 *    VCC -> 5V
 *    GND -> GND
 *    AO  -> A0
 *    DO  -> D2
 * ---------------------------------------------------------
 *  Higher ADC = brighter light
 *  Lower  ADC = darker
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
const int LDR_ANALOG  = A0;
const int LDR_DIGITAL = 2;

// ── Thresholds ─────────────────────────────────────────────
const int DARK_THRESHOLD   = 200;  // Below → dark
const int BRIGHT_THRESHOLD = 800;  // Above → bright

// ── Variables ──────────────────────────────────────────────
int  ldrValue     = 0;
int  luxApprox    = 0;
bool isDigitalLow = false;

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(LDR_DIGITAL, INPUT);
  Serial.println(F("=== LDR Light Sensor Monitor ==="));
  Serial.println(F("ADC Value | Approx Lux | D-OUT | Condition"));
  Serial.println(F("----------+------------+-------+-----------"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  ldrValue     = analogRead(LDR_ANALOG);
  isDigitalLow = (digitalRead(LDR_DIGITAL) == LOW); // LOW = bright (module dependent)

  // Rough lux approximation (non-linear, sensor-specific)
  luxApprox = map(ldrValue, 0, 1023, 0, 1000);

  // --- Classify -------------------------------------------
  String condition;
  if      (ldrValue < DARK_THRESHOLD)   condition = "DARK  ";
  else if (ldrValue < 500)              condition = "DIM   ";
  else if (ldrValue < BRIGHT_THRESHOLD) condition = "NORMAL";
  else                                  condition = "BRIGHT";

  // --- Serial Output --------------------------------------
  Serial.print(ldrValue);
  Serial.print(F("\t  | "));
  Serial.print(luxApprox);
  Serial.print(F(" lux     | "));
  Serial.print(isDigitalLow ? "LOW " : "HIGH");
  Serial.print(F("  | "));
  Serial.println(condition);

  delay(500);
}
