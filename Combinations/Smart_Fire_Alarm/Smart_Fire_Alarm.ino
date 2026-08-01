/*
 * =========================================================
 *  COMBINATION – Smart Fire Alarm
 *  Fire Sensor + Gas Sensor + Buzzer + LED + LCD Display
 * =========================================================
 *  Board   : Arduino Uno / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    Fire Sensor AO  -> A0
 *    Fire Sensor DO  -> D2
 *    MQ-2 Gas AO     -> A1
 *    MQ-2 Gas DO     -> D3
 *    Buzzer          -> D8  (passive buzzer)
 *    Red LED         -> D9  (via 220Ω)
 *    Green LED       -> D10 (via 220Ω)
 *    LCD SDA         -> A4  (I2C)
 *    LCD SCL         -> A5  (I2C)
 * =========================================================
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ── Pins ───────────────────────────────────────────────────
#define FIRE_ANALOG   A0
#define FIRE_DIGITAL   2
#define GAS_ANALOG    A1
#define GAS_DIGITAL    3
#define BUZZER_PIN     8
#define RED_LED        9
#define GREEN_LED     10

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ── Thresholds ─────────────────────────────────────────────
const int FIRE_THRESHOLD = 500;  // Lower ADC = more intense IR
const int GAS_THRESHOLD  = 600;  // Higher ADC = more gas

// ── Alert levels ───────────────────────────────────────────
enum AlertLevel { SAFE, WARNING, DANGER };
AlertLevel currentAlert = SAFE;

// ── Timing ─────────────────────────────────────────────────
unsigned long lastLCDUpdate = 0;
unsigned long alarmStartMs  = 0;
bool alarmActive = false;

// ───────────────────────────────────────────────────────────
void buzzerAlarm(AlertLevel level) {
  if (level == DANGER) {
    tone(BUZZER_PIN, 1500, 150);
  } else if (level == WARNING) {
    tone(BUZZER_PIN, 800, 300);
  } else {
    noTone(BUZZER_PIN);
  }
}

// ───────────────────────────────────────────────────────────
void updateLEDs(AlertLevel level) {
  switch (level) {
    case SAFE:
      digitalWrite(RED_LED,   LOW);
      digitalWrite(GREEN_LED, HIGH);
      break;
    case WARNING:
      digitalWrite(RED_LED,   (millis() / 500) % 2 ? HIGH : LOW); // Slow blink
      digitalWrite(GREEN_LED, LOW);
      break;
    case DANGER:
      digitalWrite(RED_LED,   (millis() / 150) % 2 ? HIGH : LOW); // Fast blink
      digitalWrite(GREEN_LED, LOW);
      break;
  }
}

// ───────────────────────────────────────────────────────────
void updateLCD(int fireVal, int gasVal, AlertLevel level, bool fireDetected, bool gasDetected) {
  if (millis() - lastLCDUpdate < 300) return;
  lastLCDUpdate = millis();

  lcd.setCursor(0, 0);
  switch (level) {
    case SAFE:    lcd.print(F("Status: SAFE    ")); break;
    case WARNING: lcd.print(F("Status: WARNING ")); break;
    case DANGER:  lcd.print(F("Status: DANGER! ")); break;
  }

  lcd.setCursor(0, 1);
  if (fireDetected && gasDetected) lcd.print(F("FIRE+GAS!       "));
  else if (fireDetected)           lcd.print(F("FIRE DETECTED!  "));
  else if (gasDetected)            lcd.print(F("GAS DETECTED!   "));
  else {
    lcd.print(F("F:"));
    lcd.print(fireVal);
    lcd.print(F(" G:"));
    lcd.print(gasVal);
    lcd.print(F("       "));
  }
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);

  pinMode(FIRE_DIGITAL, INPUT);
  pinMode(GAS_DIGITAL,  INPUT);
  pinMode(BUZZER_PIN,   OUTPUT);
  pinMode(RED_LED,      OUTPUT);
  pinMode(GREEN_LED,    OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0); lcd.print(F("Smart Fire Alarm"));
  lcd.setCursor(0, 1); lcd.print(F(" Initializing.. "));
  delay(2000);
  lcd.clear();

  digitalWrite(GREEN_LED, HIGH);
  Serial.println(F("=== Smart Fire Alarm System ==="));
  Serial.println(F("Monitoring Fire & Gas sensors..."));
}

// ───────────────────────────────────────────────────────────
void loop() {
  // --- Read sensors ---------------------------------------
  int  fireAnalog   = analogRead(FIRE_ANALOG);
  int  gasAnalog    = analogRead(GAS_ANALOG);
  bool fireDetected = (digitalRead(FIRE_DIGITAL) == LOW);
  bool gasDetected  = (digitalRead(GAS_DIGITAL)  == HIGH);

  // --- Determine alert level ------------------------------
  AlertLevel newAlert = SAFE;
  if (fireDetected || gasDetected) {
    if ((fireAnalog < FIRE_THRESHOLD) || (gasAnalog > GAS_THRESHOLD + 100)) {
      newAlert = DANGER;
    } else {
      newAlert = WARNING;
    }
  }

  // Log level change
  if (newAlert != currentAlert) {
    currentAlert = newAlert;
    Serial.print(F("[ALERT CHANGE] → "));
    Serial.println(currentAlert == SAFE ? "SAFE" : currentAlert == WARNING ? "WARNING" : "DANGER");
  }

  // --- Outputs --------------------------------------------
  updateLEDs(currentAlert);
  buzzerAlarm(currentAlert);
  updateLCD(fireAnalog, gasAnalog, currentAlert, fireDetected, gasDetected);

  // Serial log
  static unsigned long lastLog = 0;
  if (millis() - lastLog > 1000) {
    lastLog = millis();
    Serial.print(F("Fire ADC: ")); Serial.print(fireAnalog);
    Serial.print(F(" | Gas ADC: ")); Serial.print(gasAnalog);
    Serial.print(F(" | Fire: ")); Serial.print(fireDetected ? "YES" : "no ");
    Serial.print(F(" | Gas: "));  Serial.print(gasDetected  ? "YES" : "no ");
    Serial.print(F(" | Level: "));
    Serial.println(currentAlert == SAFE ? "SAFE" : currentAlert == WARNING ? "WARNING" : "DANGER!");
  }

  delay(100);
}
