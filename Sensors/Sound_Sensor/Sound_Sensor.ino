/*
 * =========================================================
 *  SOUND / MICROPHONE SENSOR – KY-038 / LM393
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    VCC  -> 5V
 *    GND  -> GND
 *    AO   -> A0   (analog sound level)
 *    DO   -> D2   (digital threshold – clap detect)
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
const int ANALOG_PIN  = A0;
const int DIGITAL_PIN = 2;
const int LED_PIN     = 13; // Lights up on clap

// ── Variables ──────────────────────────────────────────────
int  soundLevel = 0;
int  peakLevel  = 0;
bool clap       = false;

// ── Clap toggle state ──────────────────────────────────────
bool toggleState = false;
unsigned long lastClapTime = 0;
const unsigned long DEBOUNCE_MS = 300;

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(DIGITAL_PIN, INPUT);
  pinMode(LED_PIN,     OUTPUT);
  Serial.println(F("=== Sound / Microphone Sensor Monitor ==="));
  Serial.println(F("Analog | Digital | dB Approx | Peak"));
  Serial.println(F("-------+---------+-----------+-----"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  soundLevel = analogRead(ANALOG_PIN);
  clap       = (digitalRead(DIGITAL_PIN) == HIGH); // HIGH = loud sound

  // Track peak
  if (soundLevel > peakLevel) peakLevel = soundLevel;

  // Approximate dB (rough linear estimate)
  float dbApprox = map(soundLevel, 0, 1023, 30, 100);

  // --- Clap-toggle LED with debounce ----------------------
  if (clap && (millis() - lastClapTime > DEBOUNCE_MS)) {
    lastClapTime = millis();
    toggleState  = !toggleState;
    digitalWrite(LED_PIN, toggleState ? HIGH : LOW);
    Serial.println(F("  *** CLAP DETECTED! ***"));
  }

  // --- Serial Output --------------------------------------
  Serial.print(soundLevel);
  Serial.print(F("\t| "));
  Serial.print(clap ? "LOUD" : "QUIET");
  Serial.print(F("    | "));
  Serial.print(dbApprox, 0);
  Serial.print(F(" dB      | "));
  Serial.println(peakLevel);

  // Reset peak every 5 seconds
  static unsigned long peakReset = 0;
  if (millis() - peakReset > 5000) { peakLevel = 0; peakReset = millis(); }

  delay(100);
}
