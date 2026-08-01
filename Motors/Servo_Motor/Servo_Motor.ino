/*
 * =========================================================
 *  MOTOR – Servo Motor (SG90 / MG996R)
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    Orange/Yellow (Signal) -> D9  (PWM pin)
 *    Red (VCC)              -> 5V  (use external 5V for MG996R!)
 *    Brown/Black (GND)      -> GND
 * ---------------------------------------------------------
 *  SG90  : 0°–180°, 1.8 kg·cm torque
 *  MG996R: 0°–180°, 9.4 kg·cm torque
 * =========================================================
 */

#include <Servo.h>

// ── Servo Object ───────────────────────────────────────────
Servo myServo;
const int SERVO_PIN = 9;

// ── Current position ───────────────────────────────────────
int currentAngle = 90; // Start at centre
const int MIN_ANGLE = 0;
const int MAX_ANGLE = 180;
const int STEP_SIZE = 5;   // Degrees per step

// ── Slow move with delay ───────────────────────────────────
void moveTo(int targetAngle, int stepDelayMs = 15) {
  targetAngle = constrain(targetAngle, MIN_ANGLE, MAX_ANGLE);
  int step = (targetAngle > currentAngle) ? STEP_SIZE : -STEP_SIZE;
  while (currentAngle != targetAngle) {
    currentAngle += step;
    if ((step > 0 && currentAngle > targetAngle) ||
        (step < 0 && currentAngle < targetAngle)) {
      currentAngle = targetAngle;
    }
    myServo.write(currentAngle);
    delay(stepDelayMs);
  }
  Serial.print(F("Servo at: "));
  Serial.print(currentAngle);
  Serial.println(F("°"));
}

// ── Sweep full range ───────────────────────────────────────
void sweep(int delayMs = 10) {
  Serial.println(F("Sweeping 0° → 180°"));
  moveTo(0, delayMs);
  delay(200);
  moveTo(180, delayMs);
  delay(200);
  moveTo(90, delayMs);
  Serial.println(F("Sweep done."));
}

// ── Wave gesture ───────────────────────────────────────────
void wave(int times = 3) {
  Serial.println(F("Waving!"));
  for (int i = 0; i < times; i++) {
    moveTo(60, 10);
    moveTo(120, 10);
  }
  moveTo(90, 10);
}

// ── Jitter (vibration test) ────────────────────────────────
void jitter(int repetitions = 20) {
  Serial.println(F("Jitter test"));
  for (int i = 0; i < repetitions; i++) {
    myServo.write(currentAngle + 5);
    delay(30);
    myServo.write(currentAngle - 5);
    delay(30);
  }
  myServo.write(currentAngle);
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  myServo.attach(SERVO_PIN);
  myServo.write(90); // Centre position
  delay(500);

  Serial.println(F("=== Servo Motor Control ==="));
  Serial.println(F("Commands:"));
  Serial.println(F("  '0'–'9' → angle × 20° (0°, 20°, 40°...180°)"));
  Serial.println(F("  's' → sweep 0°–180°–90°"));
  Serial.println(F("  'w' → wave gesture"));
  Serial.println(F("  'j' → jitter test"));
  Serial.println(F("  'c' → centre (90°)"));
  Serial.println(F("  '<' → step left  5°"));
  Serial.println(F("  '>' → step right 5°"));
  Serial.println(F("  'a' → attach   'x' → detach"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();

    if (cmd >= '0' && cmd <= '9') {
      int angle = (cmd - '0') * 20; // Map 0-9 → 0°-180°
      moveTo(angle);
    } else {
      switch (cmd) {
        case 's': sweep();      break;
        case 'w': wave();       break;
        case 'j': jitter();     break;
        case 'c': moveTo(90);   break;
        case '<': moveTo(max(MIN_ANGLE, currentAngle - STEP_SIZE)); break;
        case '>': moveTo(min(MAX_ANGLE, currentAngle + STEP_SIZE)); break;
        case 'a':
          myServo.attach(SERVO_PIN);
          Serial.println(F("Servo attached"));
          break;
        case 'x':
          myServo.detach();
          Serial.println(F("Servo detached (free spin)"));
          break;
        default: break;
      }
    }
  }
}
