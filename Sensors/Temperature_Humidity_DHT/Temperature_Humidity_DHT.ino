/*
 * =========================================================
 *  TEMPERATURE & HUMIDITY SENSOR – DHT11 / DHT22
 * =========================================================
 *  Library : DHT sensor library by Adafruit
 *            Install: Sketch → Include Library → Manage Libraries
 *            Search: "DHT sensor library" → Install
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring (DHT11 / DHT22):
 *    Pin 1 (VCC)  -> 5V
 *    Pin 2 (DATA) -> D4  + 10kΩ pull-up resistor to 5V
 *    Pin 3        -> NC
 *    Pin 4 (GND)  -> GND
 *  OR use a 3-pin module (VCC / DATA / GND) – no resistor needed
 * =========================================================
 */

#include <DHT.h>

// ── Sensor Configuration ───────────────────────────────────
#define DHTPIN  4      // Data pin
#define DHTTYPE DHT11  // Change to DHT22 for higher accuracy

DHT dht(DHTPIN, DHTTYPE);

// ── Thresholds ─────────────────────────────────────────────
const float TEMP_HIGH = 35.0;  // °C
const float TEMP_LOW  = 10.0;  // °C
const float HUMIDITY_HIGH = 80.0; // %

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  dht.begin();
  delay(2000); // Sensor stabilization time

  Serial.println(F("=== DHT11/22 Temperature & Humidity Monitor ==="));
  Serial.println(F("Temp(°C) | Humidity(%) | Heat Index | Status"));
  Serial.println(F("---------+-------------+------------+--------"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  // Reading takes ~250ms for DHT11, ~2s for DHT22
  float humidity    = dht.readHumidity();
  float temperature = dht.readTemperature();      // Celsius
  float tempF       = dht.readTemperature(true);  // Fahrenheit

  // Check if reading failed
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println(F("ERROR: Failed to read from DHT sensor!"));
    delay(2000);
    return;
  }

  // Compute heat index
  float heatIndex = dht.computeHeatIndex(temperature, humidity, false);

  // --- Classify -------------------------------------------
  String status = "NORMAL  ";
  if (temperature > TEMP_HIGH)    status = "HOT!    ";
  else if (temperature < TEMP_LOW) status = "COLD!   ";
  if (humidity > HUMIDITY_HIGH)   status = "HUMID!  ";

  // --- Serial Output --------------------------------------
  Serial.print(temperature, 1);
  Serial.print(F(" °C   | "));
  Serial.print(humidity, 1);
  Serial.print(F("%         | "));
  Serial.print(heatIndex, 1);
  Serial.print(F(" °C   | "));
  Serial.println(status);

  delay(2000); // DHT minimum read interval
}
