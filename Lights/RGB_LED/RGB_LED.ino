/*
 * =========================================================
 *  LIGHTS – RGB LED (Common Cathode / Common Anode)
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring (Common Cathode – most common):
 *    R pin -> D9  (via 220Ω)
 *    G pin -> D10 (via 220Ω)
 *    B pin -> D11 (via 220Ω)
 *    Common (longest pin) -> GND
 *
 *  Common Anode: invert values (255 = off, 0 = on)
 *  Set IS_COMMON_ANODE true below if using that type.
 * =========================================================
 */

// ── Config ─────────────────────────────────────────────────
#define IS_COMMON_ANODE false  // Change to true for common anode

// ── Pin Definitions ────────────────────────────────────────
const int RED_PIN   = 9;
const int GREEN_PIN = 10;
const int BLUE_PIN  = 11;

// ───────────────────────────────────────────────────────────
void setRGB(uint8_t r, uint8_t g, uint8_t b) {
  if (IS_COMMON_ANODE) { r = 255 - r; g = 255 - g; b = 255 - b; }
  analogWrite(RED_PIN,   r);
  analogWrite(GREEN_PIN, g);
  analogWrite(BLUE_PIN,  b);
}

// ── HSV to RGB conversion ──────────────────────────────────
void setHSV(float h, float s, float v) {
  // h: 0–360, s: 0–1, v: 0–1
  float c = v * s;
  float x = c * (1 - abs(fmod(h / 60.0, 2) - 1));
  float m = v - c;
  float r_, g_, b_;

  if      (h < 60)  { r_ = c; g_ = x; b_ = 0; }
  else if (h < 120) { r_ = x; g_ = c; b_ = 0; }
  else if (h < 180) { r_ = 0; g_ = c; b_ = x; }
  else if (h < 240) { r_ = 0; g_ = x; b_ = c; }
  else if (h < 300) { r_ = x; g_ = 0; b_ = c; }
  else              { r_ = c; g_ = 0; b_ = x; }

  setRGB((uint8_t)((r_ + m) * 255),
         (uint8_t)((g_ + m) * 255),
         (uint8_t)((b_ + m) * 255));
}

// ── Colour presets ─────────────────────────────────────────
void colorRed()     { setRGB(255,   0,   0); }
void colorGreen()   { setRGB(  0, 255,   0); }
void colorBlue()    { setRGB(  0,   0, 255); }
void colorYellow()  { setRGB(255, 255,   0); }
void colorCyan()    { setRGB(  0, 255, 255); }
void colorMagenta() { setRGB(255,   0, 255); }
void colorWhite()   { setRGB(255, 255, 255); }
void colorOff()     { setRGB(  0,   0,   0); }
void colorOrange()  { setRGB(255, 100,   0); }

// ── Rainbow cycle ──────────────────────────────────────────
void rainbowCycle(int steps = 360, int stepDelay = 10) {
  Serial.println(F("Rainbow cycle..."));
  for (int h = 0; h < steps; h++) {
    setHSV((float)h, 1.0, 1.0);
    delay(stepDelay);
  }
}

// ── Candle flicker simulation ───────────────────────────────
void candleFlicker(unsigned long durationMs = 5000) {
  Serial.println(F("Candle flicker..."));
  unsigned long end = millis() + durationMs;
  while (millis() < end) {
    int flicker = random(150, 255);
    setRGB(flicker, flicker / 4, 0);
    delay(random(20, 80));
  }
  colorOff();
}

// ── Colour crossfade ───────────────────────────────────────
void crossfade(uint8_t r1, uint8_t g1, uint8_t b1,
               uint8_t r2, uint8_t g2, uint8_t b2,
               int steps = 50, int stepDelay = 10) {
  for (int i = 0; i <= steps; i++) {
    uint8_t r = map(i, 0, steps, r1, r2);
    uint8_t g = map(i, 0, steps, g1, g2);
    uint8_t b = map(i, 0, steps, b1, b2);
    setRGB(r, g, b);
    delay(stepDelay);
  }
}

// ── Alarm flash ────────────────────────────────────────────
void alarmFlash(int times = 10) {
  for (int i = 0; i < times; i++) {
    colorRed();   delay(100);
    colorOff();   delay(100);
  }
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(RED_PIN,   OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN,  OUTPUT);
  colorOff();

  Serial.println(F("=== RGB LED Control ==="));
  Serial.println(F("Commands:"));
  Serial.println(F("  'r'=Red  'g'=Green  'b'=Blue  'w'=White  'o'=Off"));
  Serial.println(F("  'y'=Yellow  'c'=Cyan  'm'=Magenta  'n'=Orange"));
  Serial.println(F("  'R'=Rainbow  'C'=Candle  'A'=Alarm"));
  Serial.println(F("  'RGB r,g,b' → e.g. RGB 255,128,0"));
  Serial.println(F("  'HSV h,s,v' → e.g. HSV 120,100,100"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.startsWith("RGB") || input.startsWith("rgb")) {
      int r, g, b;
      sscanf(input.c_str() + 3, " %d,%d,%d", &r, &g, &b);
      setRGB(r, g, b);
      Serial.printf("RGB(%d,%d,%d)\n", r, g, b);
    } else if (input.startsWith("HSV") || input.startsWith("hsv")) {
      float h, s, v;
      sscanf(input.c_str() + 3, " %f,%f,%f", &h, &s, &v);
      setHSV(h, s / 100.0, v / 100.0);
      Serial.printf("HSV(%.0f,%.0f%%,%.0f%%)\n", h, s, v);
    } else if (input.length() == 1) {
      switch (input[0]) {
        case 'r': colorRed();           break;
        case 'g': colorGreen();         break;
        case 'b': colorBlue();          break;
        case 'w': colorWhite();         break;
        case 'o': colorOff();           break;
        case 'y': colorYellow();        break;
        case 'c': colorCyan();          break;
        case 'm': colorMagenta();       break;
        case 'n': colorOrange();        break;
        case 'R': rainbowCycle();       break;
        case 'C': candleFlicker();      break;
        case 'A': alarmFlash();         break;
        default: break;
      }
    }
  }
}
