/*
 * =========================================================
 *  LIGHTS – WS2812B NeoPixel LED Strip
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    5V  -> External 5V power supply (NOT Arduino 5V!)
 *    GND -> GND (shared with Arduino GND)
 *    DIN -> D6 (via 300–500Ω resistor inline on data line)
 *
 *  Power: WS2812B draws ~60mA per LED at full white.
 *         60 LEDs = 3.6A! Use an adequate external supply.
 * ---------------------------------------------------------
 *  Library: "Adafruit NeoPixel"
 *  Install: Library Manager → search "Adafruit NeoPixel"
 * =========================================================
 */

#include <Adafruit_NeoPixel.h>

// ── Strip Configuration ────────────────────────────────────
#define DATA_PIN    6
#define NUM_LEDS   16    // Change to your strip length
#define BRIGHTNESS 80    // 0–255 (keep low to limit current)

Adafruit_NeoPixel strip(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

// ── Colour helpers ─────────────────────────────────────────
uint32_t RED     = strip.Color(255,   0,   0);
uint32_t GREEN   = strip.Color(  0, 255,   0);
uint32_t BLUE    = strip.Color(  0,   0, 255);
uint32_t WHITE   = strip.Color(255, 255, 255);
uint32_t OFF     = strip.Color(  0,   0,   0);
uint32_t YELLOW  = strip.Color(255, 200,   0);
uint32_t CYAN    = strip.Color(  0, 255, 255);
uint32_t MAGENTA = strip.Color(255,   0, 255);
uint32_t ORANGE  = strip.Color(255,  80,   0);

// ───────────────────────────────────────────────────────────
void fillAll(uint32_t color) {
  strip.fill(color);
  strip.show();
}

// ── Theater Chase ──────────────────────────────────────────
void theaterChase(uint32_t color, int wait = 50) {
  for (int a = 0; a < 10; a++) {
    for (int b = 0; b < 3; b++) {
      strip.clear();
      for (int c = b; c < strip.numPixels(); c += 3) {
        strip.setPixelColor(c, color);
      }
      strip.show();
      delay(wait);
    }
  }
}

// ── Rainbow cycle ──────────────────────────────────────────
void rainbowCycle(int wait = 5) {
  for (long firstPixelHue = 0; firstPixelHue < 5 * 65536; firstPixelHue += 256) {
    for (int i = 0; i < strip.numPixels(); i++) {
      int pixelHue = firstPixelHue + (i * 65536L / strip.numPixels());
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
    }
    strip.show();
    delay(wait);
  }
}

// ── Color wipe ─────────────────────────────────────────────
void colorWipe(uint32_t color, int wait = 30) {
  for (int i = 0; i < strip.numPixels(); i++) {
    strip.setPixelColor(i, color);
    strip.show();
    delay(wait);
  }
}

// ── Larson Scanner (KITT) ──────────────────────────────────
void larsonScanner(uint32_t color, int wait = 50) {
  for (int i = 0; i < strip.numPixels(); i++) {
    strip.clear();
    strip.setPixelColor(i, color);
    if (i > 0) strip.setPixelColor(i - 1, strip.Color(50, 0, 0));
    strip.show(); delay(wait);
  }
  for (int i = strip.numPixels() - 1; i >= 0; i--) {
    strip.clear();
    strip.setPixelColor(i, color);
    if (i < strip.numPixels()-1) strip.setPixelColor(i + 1, strip.Color(50, 0, 0));
    strip.show(); delay(wait);
  }
}

// ── Breathing (whole strip) ────────────────────────────────
void breathe(uint32_t color, unsigned long durationMs = 5000) {
  unsigned long end = millis() + durationMs;
  while (millis() < end) {
    for (int b = 0; b <= 255; b += 5) {
      strip.setBrightness(b);
      fillAll(color);
      delay(10);
    }
    for (int b = 255; b >= 0; b -= 5) {
      strip.setBrightness(b);
      fillAll(color);
      delay(10);
    }
  }
  strip.setBrightness(BRIGHTNESS);
}

// ── Fire effect ────────────────────────────────────────────
void fireEffect(unsigned long durationMs = 5000) {
  unsigned long end = millis() + durationMs;
  while (millis() < end) {
    for (int i = 0; i < strip.numPixels(); i++) {
      int flicker = random(120, 255);
      int r = flicker;
      int g = flicker / random(4, 8);
      strip.setPixelColor(i, strip.Color(r, g, 0));
    }
    strip.show();
    delay(random(30, 80));
  }
}

// ── Sparkle / Twinkle ──────────────────────────────────────
void sparkle(uint32_t color, int count = 5, int wait = 50) {
  for (int iter = 0; iter < 50; iter++) {
    strip.clear();
    for (int s = 0; s < count; s++) {
      strip.setPixelColor(random(strip.numPixels()), color);
    }
    strip.show();
    delay(wait);
  }
}

// ── Police lights ──────────────────────────────────────────
void policeLights(int cycles = 10) {
  int half = strip.numPixels() / 2;
  for (int c = 0; c < cycles; c++) {
    // Red side
    for (int i = 0;    i < half; i++) strip.setPixelColor(i, RED);
    for (int i = half; i < strip.numPixels(); i++) strip.setPixelColor(i, OFF);
    strip.show(); delay(120);
    // Blue side
    for (int i = 0;    i < half; i++) strip.setPixelColor(i, OFF);
    for (int i = half; i < strip.numPixels(); i++) strip.setPixelColor(i, BLUE);
    strip.show(); delay(120);
  }
  fillAll(OFF);
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  strip.clear();
  strip.show();

  Serial.println(F("=== NeoPixel WS2812B Strip ==="));
  Serial.println(F("Commands:"));
  Serial.println(F("  'r'=Red  'g'=Green  'b'=Blue  'w'=White  'o'=Off"));
  Serial.println(F("  'R'=Rainbow  'T'=Theater chase  'W'=Wipe red"));
  Serial.println(F("  'K'=Larson (KITT)  'B'=Breathe  'F'=Fire"));
  Serial.println(F("  'S'=Sparkle  'P'=Police lights"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();
    switch (cmd) {
      case 'r': fillAll(RED);           break;
      case 'g': fillAll(GREEN);         break;
      case 'b': fillAll(BLUE);          break;
      case 'w': fillAll(WHITE);         break;
      case 'o': fillAll(OFF);           break;
      case 'R': rainbowCycle();         break;
      case 'T': theaterChase(CYAN);     break;
      case 'W': colorWipe(RED);         break;
      case 'K': larsonScanner(RED);     break;
      case 'B': breathe(BLUE);          break;
      case 'F': fireEffect();           break;
      case 'S': sparkle(WHITE);         break;
      case 'P': policeLights();         break;
      default: break;
    }
  }
}
