/*
 * =========================================================
 *  WATER LEVEL SENSOR
 * =========================================================
 *  Sensor  : Analog Water Level / Depth Detection Module
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    "+" -> D7 (power on only during measurement to prevent
 *               electrolysis corrosion)
 *    "-" -> GND
 *    S   -> A0 (analog signal)
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
const int SENSOR_POWER_PIN = 7;   // Drive power through this pin
const int SENSOR_ANALOG_PIN = A0;

// ── Level Thresholds ───────────────────────────────────────
const int EMPTY   = 0;
const int LOW_LVL = 200;
const int MID_LVL = 500;
const int HIGH_LVL = 750;

// ── Variables ──────────────────────────────────────────────
int waterLevel = 0;

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(SENSOR_POWER_PIN, OUTPUT);
  digitalWrite(SENSOR_POWER_PIN, LOW); // Start with sensor OFF

  Serial.println(F("=== Water Level Sensor Monitor ==="));
  Serial.println(F("Raw ADC | Level  | Status"));
  Serial.println(F("--------+--------+------------------"));
}

// ───────────────────────────────────────────────────────────
int readWaterLevel() {
  digitalWrite(SENSOR_POWER_PIN, HIGH); // Power the sensor
  delayMicroseconds(10);                // Settle time
  int val = analogRead(SENSOR_ANALOG_PIN);
  digitalWrite(SENSOR_POWER_PIN, LOW);  // Power off (anti-corrosion)
  return val;
}

// ───────────────────────────────────────────────────────────
void loop() {
  waterLevel = readWaterLevel();

  // Map 0-1023 to percentage
  int pct = map(waterLevel, 0, 1023, 0, 100);
  pct = constrain(pct, 0, 100);

  // --- Classify -------------------------------------------
  String status;
  if      (waterLevel < LOW_LVL)  status = "EMPTY / No Water";
  else if (waterLevel < MID_LVL)  status = "LOW LEVEL       ";
  else if (waterLevel < HIGH_LVL) status = "MEDIUM LEVEL    ";
  else                            status = "HIGH / FULL     ";

  // --- Serial Output --------------------------------------
  Serial.print(waterLevel);
  Serial.print(F("\t| "));
  Serial.print(pct);
  Serial.print(F("%\t| "));
  Serial.println(status);

  delay(1000);
}
