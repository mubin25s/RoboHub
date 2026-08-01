/*
 * =========================================================
 *  ULTRASONIC DISTANCE SENSOR – HC-SR04
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    VCC   -> 5V
 *    GND   -> GND
 *    TRIG  -> D9   (trigger pulse)
 *    ECHO  -> D10  (echo response)
 * ---------------------------------------------------------
 *  Formula:
 *    distance (cm) = pulse_duration (µs) / 58
 *    distance (in) = pulse_duration (µs) / 148
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

// ── Range Limits ───────────────────────────────────────────
const float MIN_DISTANCE_CM = 2.0;    // HC-SR04 minimum valid range
const float MAX_DISTANCE_CM = 400.0;  // HC-SR04 maximum valid range

// ── Variables ──────────────────────────────────────────────
long   duration    = 0;
float  distanceCM  = 0.0;
float  distanceIN  = 0.0;

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.println(F("=== HC-SR04 Ultrasonic Distance Sensor ==="));
  Serial.println(F("Distance (cm) | Distance (in) | Status"));
  Serial.println(F("--------------+---------------+-------"));
}

// ───────────────────────────────────────────────────────────
float measureDistance() {
  // Send 10µs trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo pulse duration (timeout = 30 000µs ≈ 516 cm)
  long dur = pulseIn(ECHO_PIN, HIGH, 30000UL);
  return dur / 58.0; // Convert to centimetres
}

// ───────────────────────────────────────────────────────────
void loop() {
  distanceCM = measureDistance();
  distanceIN = distanceCM / 2.54;

  // --- Validate reading -----------------------------------
  String status;
  if (distanceCM < MIN_DISTANCE_CM || distanceCM > MAX_DISTANCE_CM) {
    status = "OUT OF RANGE";
    distanceCM = 0;
    distanceIN = 0;
  } else if (distanceCM < 20) {
    status = "VERY CLOSE  ";
  } else if (distanceCM < 100) {
    status = "NEARBY      ";
  } else {
    status = "FAR         ";
  }

  // --- Serial Output --------------------------------------
  Serial.print(distanceCM, 1);
  Serial.print(F(" cm\t\t| "));
  Serial.print(distanceIN, 1);
  Serial.print(F(" in\t\t| "));
  Serial.println(status);

  delay(100); // 10 Hz measurement rate
}
