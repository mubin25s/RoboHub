/*
 * =========================================================
 *  MOTOR – Stepper Motor with A4988 / DRV8825 Driver
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring (A4988 → Arduino):
 *    STEP  -> D3  (one pulse = one microstep)
 *    DIR   -> D4  (HIGH = CW, LOW = CCW)
 *    SLEEP -> D5  (HIGH = awake, LOW = sleep)
 *    RESET -> Connect to SLEEP (tie together)
 *    MS1   -> GND (or set microstepping: see below)
 *    MS2   -> GND
 *    MS3   -> GND (all GND = full step)
 *    VMOT  -> 8–35V motor power
 *    GND   -> GND (both motor and logic GND!)
 *    VDD   -> 3.3V or 5V (logic)
 * ---------------------------------------------------------
 *  Microstepping (A4988 MS1/MS2/MS3):
 *    Full:   LOW  LOW  LOW   → 200 steps/rev
 *    Half:   HIGH LOW  LOW   → 400 steps/rev
 *    1/4:    LOW  HIGH LOW   → 800 steps/rev
 *    1/8:    HIGH HIGH LOW   → 1600 steps/rev
 *    1/16:   HIGH HIGH HIGH  → 3200 steps/rev
 * ---------------------------------------------------------
 *  IMPORTANT: Set A4988 current limit BEFORE powering motor!
 *    Vref = I_limit × 0.8  (e.g., 0.5A motor → Vref = 0.4V)
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
const int STEP_PIN  = 3;
const int DIR_PIN   = 4;
const int SLEEP_PIN = 5;

// ── Motor Configuration ────────────────────────────────────
const int STEPS_PER_REV     = 200;    // Typical NEMA17 = 200 full steps
const int MICROSTEP_DIVISOR = 1;      // 1 = full step (change to 2,4,8,16 for microstepping)
const int EFFECTIVE_STEPS   = STEPS_PER_REV * MICROSTEP_DIVISOR;

// ── Speed (step delay in µs) ───────────────────────────────
unsigned int stepDelayUs = 1000; // Lower = faster (min ~200µs for A4988)

// ───────────────────────────────────────────────────────────
void wakeDriver() {
  digitalWrite(SLEEP_PIN, HIGH);
  delayMicroseconds(1000); // Allow driver to wake up
}

void sleepDriver() {
  digitalWrite(SLEEP_PIN, LOW);
}

// ───────────────────────────────────────────────────────────
void stepMotor(int steps, bool clockwise) {
  wakeDriver();
  digitalWrite(DIR_PIN, clockwise ? HIGH : LOW);
  delayMicroseconds(5); // Direction setup time

  for (int i = 0; i < abs(steps); i++) {
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(stepDelayUs);
    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(stepDelayUs);
  }
}

// ───────────────────────────────────────────────────────────
void rotateAngle(float angleDeg, bool clockwise) {
  int steps = (int)((angleDeg / 360.0) * EFFECTIVE_STEPS);
  Serial.print(clockwise ? F("CW ") : F("CCW "));
  Serial.print(angleDeg);
  Serial.print(F("° = "));
  Serial.print(steps);
  Serial.println(F(" steps"));
  stepMotor(steps, clockwise);
}

// ───────────────────────────────────────────────────────────
void accelerateTest() {
  Serial.println(F("Acceleration test (3000→500µs)"));
  wakeDriver();
  digitalWrite(DIR_PIN, HIGH);
  for (int d = 3000; d >= 500; d -= 50) {
    digitalWrite(STEP_PIN, HIGH); delayMicroseconds(d);
    digitalWrite(STEP_PIN, LOW);  delayMicroseconds(d);
  }
  Serial.println(F("Done"));
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(STEP_PIN,  OUTPUT);
  pinMode(DIR_PIN,   OUTPUT);
  pinMode(SLEEP_PIN, OUTPUT);

  sleepDriver(); // Start in low-power mode

  Serial.println(F("=== A4988 Stepper Motor Control ==="));
  Serial.print(F("Steps/rev (with microstep x"));
  Serial.print(MICROSTEP_DIVISOR);
  Serial.print(F("): "));
  Serial.println(EFFECTIVE_STEPS);
  Serial.println(F("Commands:"));
  Serial.println(F("  'f' = 1 full revolution CW"));
  Serial.println(F("  'b' = 1 full revolution CCW"));
  Serial.println(F("  'h' = half revolution CW"));
  Serial.println(F("  '9' = 90° CW   '8' = 90° CCW"));
  Serial.println(F("  '+' = faster    '-' = slower"));
  Serial.println(F("  'a' = acceleration test"));
  Serial.println(F("  'z' = sleep mode"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();
    switch (cmd) {
      case 'f': rotateAngle(360.0, true);  sleepDriver(); break;
      case 'b': rotateAngle(360.0, false); sleepDriver(); break;
      case 'h': rotateAngle(180.0, true);  sleepDriver(); break;
      case '9': rotateAngle(90.0, true);   sleepDriver(); break;
      case '8': rotateAngle(90.0, false);  sleepDriver(); break;
      case '+':
        stepDelayUs = max(200u, stepDelayUs - 100);
        Serial.print(F("Delay: ")); Serial.print(stepDelayUs); Serial.println(F("µs"));
        break;
      case '-':
        stepDelayUs = min(5000u, stepDelayUs + 100);
        Serial.print(F("Delay: ")); Serial.print(stepDelayUs); Serial.println(F("µs"));
        break;
      case 'a': accelerateTest(); sleepDriver(); break;
      case 'z': sleepDriver(); Serial.println(F("Driver sleeping...")); break;
      default: break;
    }
  }
}
