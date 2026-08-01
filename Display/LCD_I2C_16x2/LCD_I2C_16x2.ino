/*
 * =========================================================
 *  DISPLAY – LCD 16×2 with I2C Backpack (PCF8574)
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring (I2C):
 *    VCC -> 5V
 *    GND -> GND
 *    SDA -> A4 (Uno/Nano)  or  SDA (Mega pin 20)
 *    SCL -> A5 (Uno/Nano)  or  SCL (Mega pin 21)
 * ---------------------------------------------------------
 *  Library: LiquidCrystal_I2C
 *  Install: Library Manager → search "LiquidCrystal I2C"
 *           by Frank de Brabander
 * ---------------------------------------------------------
 *  Default I2C address: 0x27 or 0x3F
 *  To find address: run I2C scanner sketch first
 * =========================================================
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ── LCD Config ─────────────────────────────────────────────
#define LCD_ADDRESS 0x27  // Change to 0x3F if 0x27 doesn't work
#define LCD_COLS    16
#define LCD_ROWS    2

LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);

// ── Custom Characters ──────────────────────────────────────
byte heartChar[8]  = { 0b00000, 0b01010, 0b11111, 0b11111, 0b01110, 0b00100, 0b00000, 0b00000 };
byte bellChar[8]   = { 0b00100, 0b01110, 0b01110, 0b01110, 0b11111, 0b00000, 0b00100, 0b00000 };
byte degreeChar[8] = { 0b01110, 0b01010, 0b01110, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000 };
byte arrowChar[8]  = { 0b00000, 0b00100, 0b00110, 0b11111, 0b11111, 0b00110, 0b00100, 0b00000 };

// ── Demo State ─────────────────────────────────────────────
int  demoScreen   = 0;
unsigned long lastSwitch = 0;
const unsigned long SCREEN_DURATION_MS = 3000;

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  // Register custom characters (slots 0–7)
  lcd.createChar(0, heartChar);
  lcd.createChar(1, bellChar);
  lcd.createChar(2, degreeChar);
  lcd.createChar(3, arrowChar);

  Serial.println(F("=== LCD I2C 16x2 Display Demo ==="));

  // Splash screen
  lcd.setCursor(0, 0);
  lcd.print(F("  Arduino LCD  "));
  lcd.setCursor(0, 1);
  lcd.print(F("   I2C 16x2  "));
  lcd.write(byte(0)); // Heart
  delay(2000);
  lcd.clear();
}

// ───────────────────────────────────────────────────────────
void screenClock() {
  unsigned long elapsed = millis() / 1000;
  int hours = (elapsed / 3600) % 24;
  int mins  = (elapsed /   60) % 60;
  int secs  = elapsed % 60;

  lcd.setCursor(0, 0);
  lcd.print(F("  Uptime Clock  "));
  lcd.setCursor(0, 1);
  // Format HH:MM:SS
  if (hours < 10) lcd.print(F("0")); lcd.print(hours);
  lcd.print(F(":"));
  if (mins  < 10) lcd.print(F("0")); lcd.print(mins);
  lcd.print(F(":"));
  if (secs  < 10) lcd.print(F("0")); lcd.print(secs);
  lcd.print(F("    "));
}

// ───────────────────────────────────────────────────────────
void screenSensorData() {
  // Simulate sensor readings
  float tempC = 24.5 + sin(millis() / 5000.0) * 2;
  int   hum   = 60   + (int)(cos(millis() / 4000.0) * 10);

  lcd.setCursor(0, 0);
  lcd.print(F("Temp: "));
  lcd.print(tempC, 1);
  lcd.write(byte(2)); // degree symbol
  lcd.print(F("C   "));

  lcd.setCursor(0, 1);
  lcd.print(F("Hum:  "));
  lcd.print(hum);
  lcd.print(F(" %      "));
}

// ───────────────────────────────────────────────────────────
void screenProgressBar() {
  int progress = (millis() / 100) % 101;
  int filled   = map(progress, 0, 100, 0, 16);

  lcd.setCursor(0, 0);
  lcd.print(F("Progress: "));
  if (progress < 10)  lcd.print(F("  "));
  else if (progress < 100) lcd.print(F(" "));
  lcd.print(progress);
  lcd.print(F("%"));

  lcd.setCursor(0, 1);
  lcd.print(F("["));
  for (int i = 0; i < 14; i++) {
    lcd.print(i < filled - 1 ? F("#") : F("-"));
  }
  lcd.print(F("]"));
}

// ───────────────────────────────────────────────────────────
void screenScrollMessage() {
  static int scrollPos = 0;
  static unsigned long lastScroll = 0;
  const String msg = F("   Hello from Arduino LCD I2C Display!   ");

  if (millis() - lastScroll > 300) {
    lastScroll = millis();
    lcd.setCursor(0, 0);
    lcd.print(F("  Scroll Demo   "));
    lcd.setCursor(0, 1);
    String visible = msg.substring(scrollPos, scrollPos + 16);
    lcd.print(visible);
    scrollPos = (scrollPos + 1) % (msg.length() - 15);
  }
}

// ───────────────────────────────────────────────────────────
void loop() {
  // Cycle through demo screens every 3 seconds
  if (millis() - lastSwitch > SCREEN_DURATION_MS) {
    lastSwitch = millis();
    demoScreen = (demoScreen + 1) % 4;
    lcd.clear();
  }

  switch (demoScreen) {
    case 0: screenClock();       break;
    case 1: screenSensorData();  break;
    case 2: screenProgressBar(); break;
    case 3: screenScrollMessage(); break;
  }

  // --- Serial override: type text to show on LCD ----------
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() > 0) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(input.substring(0, 16));
      if (input.length() > 16) {
        lcd.setCursor(0, 1);
        lcd.print(input.substring(16, 32));
      }
      delay(3000);
    }
  }

  delay(50);
}
