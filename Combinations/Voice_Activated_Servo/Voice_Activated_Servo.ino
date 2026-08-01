/*
 * =========================================================
 *  COMBINATION – Voice-Activated Servo + Display
 *  Microphone (KY-038) + Servo Motor + LCD Display
 * =========================================================
 *  Board   : Arduino Uno / Nano
 * ---------------------------------------------------------
 *  Wiring:
 *    Mic AO          -> A0
 *    Mic DO          -> D2   (digital interrupt)
 *    Servo Signal    -> D9   (PWM)
 *    LCD SDA         -> A4 (I2C), SCL -> A5
 * ---------------------------------------------------------
 *  HOW IT WORKS:
 *    One clap  → Servo moves to 0°
 *    Two claps → Servo moves to 90°
 *    Three claps → Servo moves to 180°
 * =========================================================
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// ── Pins ───────────────────────────────────────────────────
#define MIC_ANALOG  A0
#define MIC_DIGITAL  2
#define SERVO_PIN    9

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo servo;

// ── Clap Detection Config ──────────────────────────────────
const unsigned long CLAP_DEBOUNCE_MS  = 150;   // Min time between claps
const unsigned long CLAP_SEQUENCE_MS  = 1000;  // Max time to collect claps
const int           CLAP_AMPLITUDE    = 350;   // Min amplitude to count as clap

// ── Clap state ─────────────────────────────────────────────
volatile bool newClapFlag = false;
int  clapCount = 0;
unsigned long lastClapMs    = 0;
unsigned long sequenceStart = 0;
bool  sequenceActive = false;

// ── Servo state ────────────────────────────────────────────
int targetAngle  = 90;
int currentAngle = 90;

// ── LCD update throttle ────────────────────────────────────
unsigned long lastLCDUpdate = 0;

// ───────────────────────────────────────────────────────────
void IRAM_ATTR onClapInterrupt() {
  newClapFlag = true;
}

// ───────────────────────────────────────────────────────────
void smoothMoveTo(int target) {
  int step = (target > currentAngle) ? 3 : -3;
  while (currentAngle != target) {
    currentAngle += step;
    if ((step > 0 && currentAngle > target) || (step < 0 && currentAngle < target)) {
      currentAngle = target;
    }
    servo.write(currentAngle);
    delay(12);
  }
}

// ───────────────────────────────────────────────────────────
void updateLCD(int claps, int angle, bool waiting) {
  if (millis() - lastLCDUpdate < 200) return;
  lastLCDUpdate = millis();

  lcd.setCursor(0, 0);
  if (waiting) {
    lcd.print(F("Claps: "));
    lcd.print(claps);
    lcd.print(F(" waiting.. "));
  } else {
    lcd.print(F("Servo: "));
    lcd.print(angle);
    lcd.print(F("\xDF   "));
    lcd.print(angle == 0 ? F("CLOSED") : angle == 90 ? F("HALF ") : F("OPEN "));
  }

  lcd.setCursor(0, 1);
  lcd.print(F("Clap 1/2/3 times"));
}

// ───────────────────────────────────────────────────────────
void executeAction(int claps) {
  String action;
  switch (claps) {
    case 1:
      targetAngle = 0;
      action = "Servo → 0deg  ";
      break;
    case 2:
      targetAngle = 90;
      action = "Servo → 90deg ";
      break;
    case 3:
      targetAngle = 180;
      action = "Servo → 180deg";
      break;
    default:
      Serial.print(F("Unknown clap count: "));
      Serial.println(claps);
      return;
  }

  Serial.println(action);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("Claps: "));
  lcd.print(claps);
  lcd.setCursor(0, 1);
  lcd.print(action);

  smoothMoveTo(targetAngle);
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(MIC_DIGITAL, INPUT);
  attachInterrupt(digitalPinToInterrupt(MIC_DIGITAL), onClapInterrupt, RISING);

  servo.attach(SERVO_PIN);
  servo.write(90);
  currentAngle = 90;

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0); lcd.print(F("Voice Servo Ctrl"));
  lcd.setCursor(0, 1); lcd.print(F("Clap to control!"));
  delay(2000);
  lcd.clear();

  Serial.println(F("=== Voice-Activated Servo Control ==="));
  Serial.println(F("Clap 1x = 0deg, 2x = 90deg, 3x = 180deg"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  unsigned long now = millis();

  // --- Handle clap interrupt ------------------------------
  if (newClapFlag) {
    newClapFlag = false;

    // Validate via analog (debounce false triggers)
    int amplitude = 0;
    unsigned long t0 = millis();
    while (millis() - t0 < 30) {
      int s = analogRead(MIC_ANALOG);
      if (s > amplitude) amplitude = s;
    }

    if (amplitude > CLAP_AMPLITUDE && (now - lastClapMs > CLAP_DEBOUNCE_MS)) {
      lastClapMs = now;

      if (!sequenceActive) {
        sequenceActive = true;
        sequenceStart  = now;
        clapCount      = 0;
      }
      clapCount++;
      Serial.print(F("Clap "));
      Serial.print(clapCount);
      Serial.print(F(" (amp: "));
      Serial.print(amplitude);
      Serial.println(F(")"));
    }
  }

  // --- Check if sequence window has elapsed ---------------
  if (sequenceActive && (now - sequenceStart > CLAP_SEQUENCE_MS)) {
    sequenceActive = false;
    if (clapCount >= 1 && clapCount <= 3) {
      executeAction(clapCount);
    } else {
      Serial.print(F("Invalid count: ")); Serial.println(clapCount);
    }
    clapCount = 0;
  }

  // --- Update LCD -----------------------------------------
  updateLCD(clapCount, currentAngle, sequenceActive);

  delay(20);
}
