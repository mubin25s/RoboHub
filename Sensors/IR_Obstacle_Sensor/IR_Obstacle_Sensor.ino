/*
 * =========================================================
 *  IR OBSTACLE / PROXIMITY SENSOR
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    VCC  -> 5V
 *    GND  -> GND
 *    OUT  -> D2  (LOW = obstacle detected)
 *
 *  Range: ~2 cm – 30 cm (adjustable via potentiometer)
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
const int IR_PIN  = 2;
const int LED_PIN = 13;

// ── State ──────────────────────────────────────────────────
bool obstacleDetected = false;
bool lastState        = false;
unsigned long eventCount = 0;

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(IR_PIN,  INPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.println(F("=== IR Obstacle Sensor Monitor ==="));
  Serial.println(F("Timestamp (ms) | Event           | Count"));
  Serial.println(F("---------------+-----------------+------"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  obstacleDetected = (digitalRead(IR_PIN) == LOW); // LOW = obstacle
  digitalWrite(LED_PIN, obstacleDetected ? HIGH : LOW);

  // --- Edge detection -------------------------------------
  if (obstacleDetected != lastState) {
    lastState = obstacleDetected;
    if (obstacleDetected) {
      eventCount++;
      Serial.print(millis());
      Serial.print(F(" ms   | OBSTACLE DETECTED | "));
      Serial.println(eventCount);
    } else {
      Serial.print(millis());
      Serial.println(F(" ms   | Object cleared    |"));
    }
  }

  delay(20); // ~50 Hz polling
}
