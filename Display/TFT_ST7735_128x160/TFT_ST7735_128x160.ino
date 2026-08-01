/*
 * =========================================================
 *  DISPLAY – TFT LCD ST7735 / ST7789 (SPI, 1.8" / 2.0")
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring (ST7735 1.8" 128×160):
 *    VCC  -> 5V (or 3.3V – check module)
 *    GND  -> GND
 *    SCK  -> D13 (SPI Clock)
 *    SDA  -> D11 (SPI MOSI)
 *    RES  -> D8  (Reset)
 *    DC   -> D9  (Data/Command)
 *    CS   -> D10 (Chip Select)
 *    BL   -> 3.3V (backlight, or D7 for PWM control)
 * ---------------------------------------------------------
 *  Libraries (install both):
 *    1. "Adafruit ST7735 and ST7789 Library"
 *    2. "Adafruit GFX Library"
 *  Install: Library Manager
 * =========================================================
 */

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

// ── Pin Definitions ────────────────────────────────────────
#define TFT_CS   10
#define TFT_RST   8
#define TFT_DC    9
#define TFT_BL    7   // Backlight (optional PWM)

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// ── Screen Dimensions ──────────────────────────────────────
#define TFT_WIDTH  128
#define TFT_HEIGHT 160

// ── Demo Control ───────────────────────────────────────────
int  currentDemo   = 0;
unsigned long demoStart = 0;
const unsigned long DEMO_MS = 5000;

// ── Particle System ────────────────────────────────────────
struct Particle {
  float x, y;
  float vx, vy;
  uint16_t color;
  uint8_t life;
};
const int PARTICLE_COUNT = 20;
Particle particles[PARTICLE_COUNT];

// ───────────────────────────────────────────────────────────
uint16_t rgbToColor(uint8_t r, uint8_t g, uint8_t b) {
  return tft.color565(r, g, b);
}

// ───────────────────────────────────────────────────────────
void demoColorBars() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(20, 2);
  tft.print(F("Color Bars Demo"));

  const uint16_t colors[] = {
    ST77XX_RED, ST77XX_GREEN, ST77XX_BLUE,
    ST77XX_YELLOW, ST77XX_CYAN, ST77XX_MAGENTA,
    ST77XX_WHITE, ST77XX_ORANGE
  };
  const char* names[] = {"RED","GRN","BLU","YEL","CYN","MAG","WHT","ORG"};
  int barH = (TFT_HEIGHT - 20) / 8;

  for (int i = 0; i < 8; i++) {
    tft.fillRect(0, 20 + i * barH, TFT_WIDTH, barH, colors[i]);
    tft.setTextColor(ST77XX_BLACK);
    tft.setCursor(5, 24 + i * barH);
    tft.print(names[i]);
  }
}

// ───────────────────────────────────────────────────────────
void demoSensorDashboard() {
  float temp = 23.4 + sin(millis() / 2000.0) * 3;
  int   hum  = 58   + (int)(cos(millis() / 3000.0) * 10);
  int   gas  = 320  + (int)(sin(millis() / 1500.0) * 80);
  bool  rain = (millis() / 4000) % 2;

  tft.fillScreen(ST77XX_BLACK);

  // Title bar
  tft.fillRect(0, 0, TFT_WIDTH, 20, tft.color565(30, 100, 200));
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(15, 6);
  tft.print(F("SENSOR DASHBOARD"));

  // Temperature card
  tft.fillRoundRect(2, 25, 60, 45, 5, tft.color565(200, 60, 60));
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(10, 30);
  tft.print(F("TEMP"));
  tft.setTextSize(2);
  tft.setCursor(6, 44);
  tft.print(temp, 1);

  // Humidity card
  tft.fillRoundRect(66, 25, 60, 45, 5, tft.color565(60, 150, 200));
  tft.setTextSize(1);
  tft.setCursor(74, 30);
  tft.print(F("HUM%"));
  tft.setTextSize(2);
  tft.setCursor(72, 44);
  tft.print(hum);

  // Gas bar
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_YELLOW);
  tft.setCursor(4, 76);
  tft.print(F("GAS: "));
  tft.print(gas);
  int gasBar = map(gas, 0, 1023, 0, TFT_WIDTH - 4);
  tft.drawRect(2, 86, TFT_WIDTH - 4, 10, ST77XX_YELLOW);
  tft.fillRect(2, 86, gasBar, 10, tft.color565(255, 200, 0));

  // Rain status
  tft.setTextColor(rain ? ST77XX_CYAN : ST77XX_DARKGREY);
  tft.setCursor(4, 104);
  tft.print(rain ? F("RAIN DETECTED") : F("No Rain"));

  // Uptime
  tft.setTextColor(tft.color565(150, 150, 150));
  tft.setCursor(4, 148);
  tft.print(F("Up: "));
  tft.print(millis() / 1000);
  tft.print(F("s"));
}

// ───────────────────────────────────────────────────────────
void initParticles() {
  for (int i = 0; i < PARTICLE_COUNT; i++) {
    particles[i] = { (float)TFT_WIDTH/2, (float)TFT_HEIGHT/2,
                     ((float)random(-100, 100)) / 30.0f,
                     ((float)random(-100, 100)) / 30.0f,
                     tft.color565(random(100,255), random(100,255), random(100,255)),
                     (uint8_t)random(20, 80) };
  }
}

// ───────────────────────────────────────────────────────────
void demoParticles() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(20, 2);
  tft.print(F("Particles!"));

  initParticles();
  unsigned long end = millis() + DEMO_MS;
  while (millis() < end) {
    for (int i = 0; i < PARTICLE_COUNT; i++) {
      // Erase old position
      tft.drawPixel((int)particles[i].x, (int)particles[i].y, ST77XX_BLACK);
      // Update
      particles[i].x  += particles[i].vx;
      particles[i].y  += particles[i].vy;
      particles[i].vy += 0.1f; // gravity
      particles[i].life--;
      // Draw
      if (particles[i].life > 0) {
        tft.drawPixel((int)particles[i].x, (int)particles[i].y, particles[i].color);
      }
      // Respawn
      if (particles[i].life == 0 || particles[i].y > TFT_HEIGHT || particles[i].x < 0 || particles[i].x > TFT_WIDTH) {
        particles[i] = { (float)TFT_WIDTH/2, (float)TFT_HEIGHT - 10,
                         ((float)random(-80, 80)) / 25.0f,
                         ((float)random(-80, -20)) / 25.0f,
                         tft.color565(random(150,255), random(50,200), random(0,100)),
                         (uint8_t)random(30, 100) };
      }
    }
  }
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(TFT_BL, OUTPUT);
  analogWrite(TFT_BL, 200); // 80% brightness

  tft.initR(INITR_BLACKTAB); // ST7735S chip init
  // For ST7789: use tft.init(TFT_WIDTH, TFT_HEIGHT) instead
  tft.setRotation(0); // Portrait
  tft.fillScreen(ST77XX_BLACK);

  // Boot splash
  tft.setTextColor(tft.color565(50, 200, 255));
  tft.setTextSize(2);
  tft.setCursor(10, 50);
  tft.print(F("TFT ST7735"));
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(30, 75);
  tft.print(F("128 x 160 px"));
  delay(2000);

  demoStart = millis();
  Serial.println(F("=== ST7735 TFT Display Demo ==="));
}

// ───────────────────────────────────────────────────────────
void loop() {
  bool advance = (millis() - demoStart > DEMO_MS);

  switch (currentDemo) {
    case 0:
      if (advance) { currentDemo = 1; demoStart = millis(); demoColorBars(); }
      break;
    case 1:
      demoSensorDashboard();
      if (advance) { currentDemo = 2; demoStart = millis(); }
      break;
    case 2:
      demoParticles(); // Blocks for DEMO_MS internally
      currentDemo = 0; demoStart = millis();
      break;
  }

  if (currentDemo == 0 && millis() - demoStart < 100) demoColorBars();
}
