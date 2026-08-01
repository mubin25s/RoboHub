/*
 * =========================================================
 *  DISPLAY – OLED 0.96" SSD1306 (I2C, 128×64)
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega / ESP8266 / ESP32
 * ---------------------------------------------------------
 *  Wiring:
 *    VCC -> 3.3V or 5V
 *    GND -> GND
 *    SDA -> A4 (Uno/Nano)  or  SDA
 *    SCL -> A5 (Uno/Nano)  or  SCL
 * ---------------------------------------------------------
 *  Libraries (install both):
 *    1. "Adafruit SSD1306" by Adafruit
 *    2. "Adafruit GFX Library" by Adafruit
 *  Install: Library Manager
 * =========================================================
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ── Display Config ─────────────────────────────────────────
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT  64
#define OLED_RESET     -1   // Share Arduino reset
#define OLED_ADDRESS 0x3C   // Usually 0x3C or 0x3D

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ── Animation Variables ────────────────────────────────────
int  ballX = 64, ballY = 32;
int  ballDX = 2, ballDY = 1;
const int BALL_RADIUS = 5;

unsigned long lastFrame = 0;
int currentDemo = 0;
unsigned long demoStart = 0;
const unsigned long DEMO_DURATION = 4000;

// ───────────────────────────────────────────────────────────
void drawBootScreen() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 10);
  display.print(F("Arduino"));
  display.setCursor(10, 35);
  display.print(F("OLED Demo"));
  display.display();
  delay(2000);
}

// ───────────────────────────────────────────────────────────
void demoBouncing() {
  if (millis() - lastFrame < 16) return; // ~60 FPS
  lastFrame = millis();

  // Move ball
  ballX += ballDX;
  ballY += ballDY;

  // Bounce off walls
  if (ballX - BALL_RADIUS <= 0 || ballX + BALL_RADIUS >= SCREEN_WIDTH)  ballDX = -ballDX;
  if (ballY - BALL_RADIUS <= 0 || ballY + BALL_RADIUS >= SCREEN_HEIGHT) ballDY = -ballDY;

  display.clearDisplay();
  display.drawCircle(ballX, ballY, BALL_RADIUS, SSD1306_WHITE);
  display.fillCircle(ballX, ballY, BALL_RADIUS - 2, SSD1306_WHITE);
  display.setCursor(2, 2);
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.print(F("Bounce Demo"));
  display.display();
}

// ───────────────────────────────────────────────────────────
void demoBarChart() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(F("Bar Chart Demo"));

  // Draw 5 animated bars
  for (int i = 0; i < 5; i++) {
    int h = (int)(sin((millis() / 500.0) + i * 1.2) * 20 + 24);
    int x = 10 + i * 23;
    display.fillRect(x, 56 - h, 18, h, SSD1306_WHITE);
    display.setCursor(x + 5, 58);
    display.print(i + 1);
  }
  display.display();
}

// ───────────────────────────────────────────────────────────
void demoSineWave() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(F("Sine Wave"));

  float offset = millis() / 200.0;
  int prevY = 32;
  for (int x = 0; x < SCREEN_WIDTH; x++) {
    int y = 32 + (int)(20 * sin((float)x / 15.0 + offset));
    if (x > 0) display.drawLine(x - 1, prevY, x, y, SSD1306_WHITE);
    prevY = y;
  }
  display.display();
}

// ───────────────────────────────────────────────────────────
void demoSensorReadout() {
  float temp = 24.5 + sin(millis() / 3000.0) * 2;
  int   hum  = 62   + (int)(cos(millis() / 4000.0) * 8);
  int   gas  = 300  + (int)(sin(millis() / 2000.0) * 100);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Title
  display.setTextSize(1);
  display.setCursor(20, 0);
  display.print(F("SENSOR DASHBOARD"));
  display.drawLine(0, 9, 127, 9, SSD1306_WHITE);

  // Temp
  display.setTextSize(2);
  display.setCursor(0, 13);
  display.print(temp, 1);
  display.print(F("\xF7""C"));

  // Humidity
  display.setTextSize(1);
  display.setCursor(0, 40);
  display.print(F("Humidity: "));
  display.print(hum);
  display.print(F(" %"));

  // Gas
  display.setCursor(0, 52);
  display.print(F("Gas ADC : "));
  display.print(gas);

  display.display();
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("ERROR: SSD1306 not found! Check I2C address & wiring."));
    while (true);
  }

  display.clearDisplay();
  drawBootScreen();
  display.clearDisplay();

  demoStart = millis();
  Serial.println(F("=== SSD1306 OLED Display Demo ==="));
  Serial.println(F("Cycling through 4 demos (4s each)..."));
}

// ───────────────────────────────────────────────────────────
void loop() {
  if (millis() - demoStart > DEMO_DURATION) {
    demoStart   = millis();
    currentDemo = (currentDemo + 1) % 4;
    display.clearDisplay();
  }

  switch (currentDemo) {
    case 0: demoBouncing();     break;
    case 1: demoBarChart();     break;
    case 2: demoSineWave();     break;
    case 3: demoSensorReadout(); break;
  }
}
