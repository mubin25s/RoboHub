/*
 * =========================================================
 *  COMBINATION – Motion-Activated Security Light
 *  PIR Motion + LDR Light + NeoPixel Strip + Buzzer + OLED
 * =========================================================
 *  Board   : Arduino Uno / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    PIR OUT         -> D2   (interrupt)
 *    LDR AO          -> A0
 *    NeoPixel DIN    -> D6   (via 300Ω)
 *    Buzzer          -> D8
 *    OLED SDA        -> A4 (I2C), SCL -> A5
 * =========================================================
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>

// ── Hardware Config ────────────────────────────────────────
#define PIR_PIN      2
#define LDR_PIN      A0
#define NEO_PIN      6
#define NEO_COUNT    8
#define BUZZER_PIN   8
#define OLED_ADDR    0x3C

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
Adafruit_NeoPixel strip(NEO_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);

// ── Thresholds ─────────────────────────────────────────────
const int  DARK_THRESHOLD  = 400;       // LDR below this = dark
const unsigned long LIGHT_ON_MS = 10000; // Keep light on 10s after motion

// ── State ──────────────────────────────────────────────────
volatile bool motionFlag = false;
unsigned long lastMotionMs  = 0;
unsigned long motionCount   = 0;
bool lightsOn = false;

// ───────────────────────────────────────────────────────────
void IRAM_ATTR onMotion() {
  motionFlag = true;
}

// ───────────────────────────────────────────────────────────
void setNeoPixels(uint8_t r, uint8_t g, uint8_t b, uint8_t brightness = 100) {
  strip.setBrightness(brightness);
  strip.fill(strip.Color(r, g, b));
  strip.show();
}

// ───────────────────────────────────────────────────────────
void alertBeep() {
  tone(BUZZER_PIN, 1200, 80);
  delay(100);
  noTone(BUZZER_PIN);
}

// ───────────────────────────────────────────────────────────
void updateOLED(bool motion, int ldr, bool dark, bool lights) {
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);

  // Title
  oled.setCursor(15, 0);
  oled.print(F("Security Light"));
  oled.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  // Motion status
  oled.setTextSize(2);
  oled.setCursor(0, 14);
  oled.setTextColor(motion ? SSD1306_WHITE : SSD1306_WHITE);
  oled.print(motion ? F("MOTION!") : F("Quiet  "));

  // Light & LDR
  oled.setTextSize(1);
  oled.setCursor(0, 35);
  oled.print(F("LDR: "));
  oled.print(ldr);
  oled.print(dark ? F(" DARK") : F(" BRIGHT"));

  oled.setCursor(0, 47);
  oled.print(F("Light: "));
  oled.print(lights ? F("ON  ") : F("OFF "));
  oled.print(F("| Count: "));
  oled.print(motionCount);

  // Uptime
  oled.setCursor(0, 57);
  oled.print(F("Up: "));
  oled.print(millis() / 1000);
  oled.print(F("s"));

  oled.display();
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);

  pinMode(PIR_PIN,    INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(PIR_PIN), onMotion, RISING);

  strip.begin();
  strip.clear();
  strip.show();

  if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("OLED init failed!"));
    while (true);
  }
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(20, 25);
  oled.print(F("Security Light"));
  oled.display();
  delay(2000);

  Serial.println(F("=== Motion Security Light ==="));
  Serial.println(F("Monitoring motion and ambient light..."));
}

// ───────────────────────────────────────────────────────────
void loop() {
  int  ldrValue = analogRead(LDR_PIN);
  bool isDark   = (ldrValue < DARK_THRESHOLD);

  // --- Handle motion interrupt ----------------------------
  if (motionFlag) {
    motionFlag   = false;
    lastMotionMs = millis();
    motionCount++;

    Serial.print(F("[MOTION #"));
    Serial.print(motionCount);
    Serial.print(F("] LDR: "));
    Serial.print(ldrValue);
    Serial.println(isDark ? F(" (dark – light activated)") : F(" (bright – no light needed)"));

    alertBeep();
  }

  // --- Light control logic --------------------------------
  bool shouldLight = isDark && (millis() - lastMotionMs < LIGHT_ON_MS);

  if (shouldLight && !lightsOn) {
    lightsOn = true;
    setNeoPixels(255, 230, 180, 180); // Warm white
    Serial.println(F("Lights ON"));
  } else if (!shouldLight && lightsOn) {
    lightsOn = false;
    setNeoPixels(0, 0, 0, 0);
    Serial.println(F("Lights OFF"));
  }

  // Countdown bar: show remaining on-time
  if (lightsOn) {
    unsigned long elapsed   = millis() - lastMotionMs;
    unsigned long remaining = LIGHT_ON_MS - elapsed;
    int brightnessPct = map(remaining, 0, LIGHT_ON_MS, 40, 180);
    strip.setBrightness(brightnessPct);
    strip.show();
  }

  // --- Update OLED ----------------------------------------
  static unsigned long lastOLED = 0;
  if (millis() - lastOLED > 250) {
    lastOLED = millis();
    updateOLED(digitalRead(PIR_PIN) == HIGH, ldrValue, isDark, lightsOn);
  }

  delay(50);
}
