/*
 * =========================================================
 *  COMBINATION – Weather Station
 *  DHT22 Temp/Humidity + Rain + LDR + OLED Display
 * =========================================================
 *  Board   : Arduino Uno / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    DHT22 DATA      -> D4 (+ 10kΩ pull-up to 5V)
 *    Rain AO         -> A0
 *    Rain DO         -> D2
 *    LDR AO          -> A1
 *    OLED SDA        -> A4 (I2C), SCL -> A5
 * =========================================================
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// ── Pins ───────────────────────────────────────────────────
#define DHT_PIN      4
#define DHT_TYPE     DHT22
#define RAIN_ANALOG  A0
#define RAIN_DIGITAL  2
#define LDR_PIN      A1

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

// ── Variables ──────────────────────────────────────────────
float temperature = 0, humidity = 0, heatIndex = 0;
int   rainRaw = 0, ldrRaw = 0;
bool  isRaining = false;
int   screen = 0;
unsigned long lastDHTRead = 0;
unsigned long lastScreenSwitch = 0;

// ── History for mini trend chart ───────────────────────────
const int HISTORY_SIZE = 16;
float tempHistory[HISTORY_SIZE] = {0};
int   historyIdx = 0;

// ───────────────────────────────────────────────────────────
void readSensors() {
  if (millis() - lastDHTRead > 2500) {
    lastDHTRead = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) {
      temperature = t;
      humidity    = h;
      heatIndex   = dht.computeHeatIndex(t, h, false);
      // Store in history
      tempHistory[historyIdx % HISTORY_SIZE] = temperature;
      historyIdx++;
    }
  }
  rainRaw   = analogRead(RAIN_ANALOG);
  ldrRaw    = analogRead(LDR_PIN);
  isRaining = (digitalRead(RAIN_DIGITAL) == LOW);
}

// ───────────────────────────────────────────────────────────
void screenMain() {
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);

  // Title bar
  oled.setTextSize(1);
  oled.setCursor(25, 0);
  oled.print(F("WEATHER STATION"));
  oled.drawLine(0, 9, 127, 9, SSD1306_WHITE);

  // Temperature
  oled.setTextSize(2);
  oled.setCursor(0, 13);
  oled.print(temperature, 1);
  oled.print(F("\xF7""C"));

  // Humidity
  oled.setTextSize(1);
  oled.setCursor(0, 38);
  oled.print(F("Humidity: "));
  oled.print(humidity, 1);
  oled.print(F("%"));

  // Heat index
  oled.setCursor(0, 48);
  oled.print(F("Feels: "));
  oled.print(heatIndex, 1);
  oled.print(F("\xF7""C"));

  // Rain & light icons
  oled.setCursor(0, 58);
  oled.print(isRaining ? F("RAIN ") : F("DRY  "));
  oled.print(ldrRaw > 600 ? F("BRIGHT") : ldrRaw > 300 ? F("CLOUDY") : F("DARK  "));

  oled.display();
}

// ───────────────────────────────────────────────────────────
void screenTrendChart() {
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(20, 0);
  oled.print(F("Temp Trend"));
  oled.drawLine(0, 9, 127, 9, SSD1306_WHITE);

  // Find min/max for scaling
  float minT = 99, maxT = -99;
  for (int i = 0; i < HISTORY_SIZE; i++) {
    if (tempHistory[i] != 0) {
      if (tempHistory[i] < minT) minT = tempHistory[i];
      if (tempHistory[i] > maxT) maxT = tempHistory[i];
    }
  }
  if (maxT - minT < 2) { maxT = minT + 2; }

  // Draw trend bars
  for (int i = 0; i < HISTORY_SIZE; i++) {
    int idx = (historyIdx - HISTORY_SIZE + i + HISTORY_SIZE) % HISTORY_SIZE;
    if (tempHistory[idx] == 0) continue;
    int h = (int)map((int)(tempHistory[idx] * 10), (int)(minT * 10), (int)(maxT * 10), 2, 50);
    int x = i * 8;
    oled.fillRect(x, 63 - h, 7, h, SSD1306_WHITE);
  }

  // Y-axis labels
  oled.setCursor(130 - 40, 12); oled.print(maxT, 0); oled.print(F("C"));
  oled.setCursor(130 - 40, 56); oled.print(minT, 0); oled.print(F("C"));

  oled.display();
}

// ───────────────────────────────────────────────────────────
void screenDetails() {
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(30, 0);
  oled.print(F("Details"));
  oled.drawLine(0, 9, 127, 9, SSD1306_WHITE);

  oled.setCursor(0, 12);
  oled.print(F("Temp : ")); oled.print(temperature, 2); oled.print(F(" C"));
  oled.setCursor(0, 22);
  oled.print(F("Hum  : ")); oled.print(humidity,    1); oled.print(F(" %"));
  oled.setCursor(0, 32);
  oled.print(F("HeatI: ")); oled.print(heatIndex,  1); oled.print(F(" C"));
  oled.setCursor(0, 42);
  oled.print(F("Rain : ")); oled.print(rainRaw); oled.print(isRaining ? F(" WET") : F(" DRY"));
  oled.setCursor(0, 52);
  oled.print(F("Light: ")); oled.print(ldrRaw);
  if      (ldrRaw > 600) oled.print(F(" BRIGHT"));
  else if (ldrRaw > 300) oled.print(F(" CLOUDY"));
  else                   oled.print(F(" DARK"));

  oled.display();
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(RAIN_DIGITAL, INPUT);

  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED failed!")); while (true);
  }

  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(15, 25);
  oled.print(F("Weather Station"));
  oled.display();
  delay(2000);

  Serial.println(F("=== Weather Station ==="));
}

// ───────────────────────────────────────────────────────────
void loop() {
  readSensors();

  // Switch screens every 4 seconds
  if (millis() - lastScreenSwitch > 4000) {
    lastScreenSwitch = millis();
    screen = (screen + 1) % 3;
  }

  switch (screen) {
    case 0: screenMain();        break;
    case 1: screenTrendChart();  break;
    case 2: screenDetails();     break;
  }

  // Serial output
  static unsigned long lastSerial = 0;
  if (millis() - lastSerial > 3000) {
    lastSerial = millis();
    Serial.print(F("T:")); Serial.print(temperature, 1);
    Serial.print(F("C H:")); Serial.print(humidity, 1);
    Serial.print(F("% Rain:")); Serial.print(isRaining ? "YES" : "NO");
    Serial.print(F(" Light:")); Serial.println(ldrRaw);
  }

  delay(50);
}
