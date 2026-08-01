/*
 * =========================================================
 *  MOTORS – DC Motor with L298N H-Bridge Driver
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring (L298N → Arduino):
 *    ENA  -> D3  (PWM – speed of Motor A)
 *    IN1  -> D4  (direction Motor A)
 *    IN2  -> D5  (direction Motor A)
 *    IN3  -> D6  (direction Motor B)
 *    IN4  -> D7  (direction Motor B)
 *    ENB  -> D9  (PWM – speed of Motor B)
 *    GND  -> GND (shared ground!)
 *    5V   -> 5V  (logic supply)
 *    12V  -> External motor power (7–35V)
 *  Motor A terminals -> Motor A wires
 *  Motor B terminals -> Motor B wires
 * =========================================================
 */

// ── Motor A Pins ───────────────────────────────────────────
const int ENA = 3;  // PWM
const int IN1 = 4;
const int IN2 = 5;

// ── Motor B Pins ───────────────────────────────────────────
const int IN3 = 6;
const int IN4 = 7;
const int ENB = 9;  // PWM

// ── Speed ──────────────────────────────────────────────────
int motorSpeed = 180; // 0–255 (0 = stop, 255 = full speed)

// ───────────────────────────────────────────────────────────
// Motor A: FORWARD
void motorA_Forward(int speed) {
  analogWrite(ENA, speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

// Motor A: BACKWARD
void motorA_Backward(int speed) {
  analogWrite(ENA, speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
}

// Motor A: STOP
void motorA_Stop() {
  analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

// Motor A: BRAKE (short circuit = instant stop)
void motorA_Brake() {
  analogWrite(ENA, 255);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, HIGH);
}

// ───────────────────────────────────────────────────────────
// Motor B: FORWARD
void motorB_Forward(int speed) {
  analogWrite(ENB, speed);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Motor B: BACKWARD
void motorB_Backward(int speed) {
  analogWrite(ENB, speed);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Motor B: STOP
void motorB_Stop() {
  analogWrite(ENB, 0);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ───────────────────────────────────────────────────────────
// Both motors: robot movement helpers
void moveForward(int speed) {
  motorA_Forward(speed);
  motorB_Forward(speed);
  Serial.println(F("→ Moving FORWARD"));
}

void moveBackward(int speed) {
  motorA_Backward(speed);
  motorB_Backward(speed);
  Serial.println(F("← Moving BACKWARD"));
}

void turnLeft(int speed) {
  motorA_Backward(speed);
  motorB_Forward(speed);
  Serial.println(F("↰ Turning LEFT"));
}

void turnRight(int speed) {
  motorA_Forward(speed);
  motorB_Backward(speed);
  Serial.println(F("↱ Turning RIGHT"));
}

void stopAll() {
  motorA_Stop();
  motorB_Stop();
  Serial.println(F("■ STOPPED"));
}

// ── Ramp up/down speed smoothly ───────────────────────────
void rampSpeed(int fromSpeed, int toSpeed, int stepDelay) {
  int step = (fromSpeed < toSpeed) ? 5 : -5;
  for (int s = fromSpeed; (step > 0) ? (s <= toSpeed) : (s >= toSpeed); s += step) {
    analogWrite(ENA, s);
    analogWrite(ENB, s);
    delay(stepDelay);
  }
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);

  stopAll(); // Ensure motors are off at startup

  Serial.println(F("=== L298N DC Motor Driver ==="));
  Serial.println(F("Serial Commands:"));
  Serial.println(F("  'f' = Forward    'b' = Backward"));
  Serial.println(F("  'l' = Left       'r' = Right"));
  Serial.println(F("  's' = Stop       'd' = Demo sequence"));
  Serial.println(F("  '+' = Speed up   '-' = Speed down"));
}

// ───────────────────────────────────────────────────────────
void runDemo() {
  Serial.println(F("--- Demo Sequence Start ---"));
  moveForward(motorSpeed);  delay(1500);
  turnLeft(motorSpeed);     delay(700);
  moveForward(motorSpeed);  delay(1500);
  turnRight(motorSpeed);    delay(700);
  moveBackward(motorSpeed); delay(1000);
  stopAll();
  Serial.println(F("--- Demo Sequence End ---"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();
    switch (cmd) {
      case 'f': moveForward(motorSpeed);  break;
      case 'b': moveBackward(motorSpeed); break;
      case 'l': turnLeft(motorSpeed);     break;
      case 'r': turnRight(motorSpeed);    break;
      case 's': stopAll();                break;
      case 'd': runDemo();                break;
      case '+':
        motorSpeed = min(255, motorSpeed + 25);
        Serial.print(F("Speed: ")); Serial.println(motorSpeed);
        break;
      case '-':
        motorSpeed = max(0, motorSpeed - 25);
        Serial.print(F("Speed: ")); Serial.println(motorSpeed);
        break;
      default: break;
    }
  }
}
