/*
 * =========================================================
 *  COMBINATION – Obstacle-Avoiding Robot
 *  HC-SR04 Ultrasonic + L298N DC Motors + RGB LED + Buzzer
 * =========================================================
 *  Board   : Arduino Uno / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    HC-SR04 TRIG    -> D12
 *    HC-SR04 ECHO    -> D11
 *    L298N ENA       -> D3  (PWM)
 *    L298N IN1       -> D4
 *    L298N IN2       -> D5
 *    L298N IN3       -> D6
 *    L298N IN4       -> D7
 *    L298N ENB       -> D9  (PWM)
 *    RGB R           -> D10 (via 220Ω)
 *    RGB G           -> D13 (via 220Ω)
 *    RGB B           -> D8  (via 220Ω)  ← repurpose if needed
 *    Buzzer          -> D2
 * =========================================================
 */

// ── Ultrasonic Pins ────────────────────────────────────────
#define TRIG_PIN 12
#define ECHO_PIN 11

// ── Motor Pins ─────────────────────────────────────────────
#define ENA 3
#define IN1 4
#define IN2 5
#define IN3 6
#define IN4 7
#define ENB 9

// ── LED & Buzzer ───────────────────────────────────────────
#define LED_R   10
#define LED_G   13
#define LED_B    8
#define BUZZER   2

// ── Robot Config ───────────────────────────────────────────
const int DRIVE_SPEED    = 180;   // Normal drive speed
const int TURN_SPEED     = 160;   // Turning speed
const int STOP_DISTANCE  = 20;    // cm – stop & turn
const int WARN_DISTANCE  = 40;    // cm – slow down/warn
const int TURN_DURATION  = 600;   // ms – how long to turn

// ───────────────────────────────────────────────────────────
void setRGB(bool r, bool g, bool b) {
  digitalWrite(LED_R, r ? HIGH : LOW);
  digitalWrite(LED_G, g ? HIGH : LOW);
  digitalWrite(LED_B, b ? HIGH : LOW);
}

void beep(int freq, int dur) { tone(BUZZER, freq, dur); }

// ───────────────────────────────────────────────────────────
float getDistance() {
  digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long d = pulseIn(ECHO_PIN, HIGH, 30000UL);
  return d / 58.0;
}

// ───────────────────────────────────────────────────────────
void motorForward(int speed) {
  analogWrite(ENA, speed); digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  analogWrite(ENB, speed); digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void motorBackward(int speed) {
  analogWrite(ENA, speed); digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  analogWrite(ENB, speed); digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void motorTurnLeft(int speed) {
  analogWrite(ENA, speed); digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  analogWrite(ENB, speed); digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void motorTurnRight(int speed) {
  analogWrite(ENA, speed); digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  analogWrite(ENB, speed); digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}

void motorStop() {
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(LED_R, OUTPUT); pinMode(LED_G, OUTPUT); pinMode(LED_B, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  motorStop();
  setRGB(false, true, false); // Green = ready

  Serial.println(F("=== Obstacle-Avoiding Robot ==="));
  Serial.println(F("Starting in 3 seconds..."));
  for (int i = 3; i > 0; i--) {
    beep(1000, 100);
    delay(1000);
  }
  setRGB(false, true, false);
}

// ───────────────────────────────────────────────────────────
void loop() {
  float dist = getDistance();

  Serial.print(F("Distance: "));
  Serial.print(dist, 1);
  Serial.print(F(" cm → "));

  if (dist > 0 && dist < STOP_DISTANCE) {
    // ── OBSTACLE TOO CLOSE ──────────────────────────────
    Serial.println(F("STOP & AVOID"));
    motorStop();
    setRGB(true, false, false);  // Red
    beep(800, 200);
    delay(200);

    // Back up slightly
    motorBackward(TURN_SPEED);
    delay(300);
    motorStop();

    // Turn right (or could be random)
    motorTurnRight(TURN_SPEED);
    setRGB(false, false, true); // Blue = turning
    delay(TURN_DURATION);
    motorStop();
    delay(100);

  } else if (dist > 0 && dist < WARN_DISTANCE) {
    // ── OBSTACLE APPROACHING ────────────────────────────
    Serial.println(F("SLOW"));
    int slowSpeed = map((int)dist, (int)STOP_DISTANCE, (int)WARN_DISTANCE, 80, DRIVE_SPEED);
    motorForward(slowSpeed);
    setRGB(true, true, false);  // Yellow = caution
    beep(500, 50);

  } else {
    // ── CLEAR ───────────────────────────────────────────
    Serial.println(F("FORWARD"));
    motorForward(DRIVE_SPEED);
    setRGB(false, true, false); // Green = forward
    noTone(BUZZER);
  }

  delay(50);
}
