/*
 * =========================================================
 *  LIGHTS – LED (Single, Blink, Fade, Morse Code)
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    LED Anode (+)  -> D9 (via 220Ω–470Ω resistor)
 *    LED Cathode (-) -> GND
 *
 *  Built-in LED: D13 (no resistor needed)
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
const int LED_PIN = 9;  // PWM pin for fading

// ── Morse Code ─────────────────────────────────────────────
#define DOT_MS   100
#define DASH_MS  300
#define SYMBOL_GAP_MS 100
#define LETTER_GAP_MS 300
#define WORD_GAP_MS   700

// Morse table for A-Z
const char* MORSE[] = {
  ".-","-...","-.-.","-..",".","..-.","--.","....","..",
  ".---","-.-",".-..","--","-.","---",".--.","--.-",
  ".-.","--..","-","..-","...-",".--","-..-","-.--","--.."
};

void dot()  { digitalWrite(LED_PIN, HIGH); delay(DOT_MS);  digitalWrite(LED_PIN, LOW); delay(SYMBOL_GAP_MS); }
void dash() { digitalWrite(LED_PIN, HIGH); delay(DASH_MS); digitalWrite(LED_PIN, LOW); delay(SYMBOL_GAP_MS); }

void morseChar(char c) {
  if (c == ' ') { delay(WORD_GAP_MS); return; }
  c = toupper(c);
  if (c < 'A' || c > 'Z') return;
  const char* code = MORSE[c - 'A'];
  for (int i = 0; code[i]; i++) {
    if (code[i] == '.') dot();
    else                 dash();
  }
  delay(LETTER_GAP_MS);
}

void morseString(const String& msg) {
  Serial.print(F("Morse: ")); Serial.println(msg);
  for (int i = 0; i < (int)msg.length(); i++) morseChar(msg[i]);
}

// ── Fade effect ────────────────────────────────────────────
void fadeInOut(int cycles = 2, int stepDelay = 5) {
  for (int c = 0; c < cycles; c++) {
    for (int b = 0; b <= 255; b++) { analogWrite(LED_PIN, b); delay(stepDelay); }
    for (int b = 255; b >= 0; b--) { analogWrite(LED_PIN, b); delay(stepDelay); }
  }
}

// ── Heartbeat pulse ────────────────────────────────────────
void heartbeat(int times = 3) {
  for (int i = 0; i < times; i++) {
    analogWrite(LED_PIN, 200); delay(80);
    analogWrite(LED_PIN, 0);   delay(80);
    analogWrite(LED_PIN, 255); delay(150);
    analogWrite(LED_PIN, 0);   delay(400);
  }
}

// ── Police strobe ──────────────────────────────────────────
void strobe(int times = 20, int delayMs = 50) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, HIGH); delay(delayMs);
    digitalWrite(LED_PIN, LOW);  delay(delayMs);
  }
}

// ── Breathing (sine fade) ──────────────────────────────────
void breathe(unsigned long durationMs = 5000) {
  unsigned long start = millis();
  while (millis() - start < durationMs) {
    float rad = (millis() - start) / 1000.0 * TWO_PI / 3.0; // 3s period
    int b = (int)((sin(rad) + 1.0) / 2.0 * 255);
    analogWrite(LED_PIN, b);
    delay(10);
  }
  analogWrite(LED_PIN, 0);
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);

  Serial.println(F("=== LED Light Control ==="));
  Serial.println(F("Commands:"));
  Serial.println(F("  '1' = blink 5x       '2' = fade in/out"));
  Serial.println(F("  '3' = heartbeat      '4' = strobe"));
  Serial.println(F("  '5' = breathe 5s     '6' = Morse 'SOS'"));
  Serial.println(F("  'h' = HIGH (on)      'l' = LOW (off)"));
  Serial.println(F("  'M<text>' = Morse any text (e.g. MHELLO)"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.startsWith("M") || input.startsWith("m")) {
      morseString(input.substring(1));
    } else if (input.length() == 1) {
      char cmd = input[0];
      switch (cmd) {
        case '1': for (int i = 0; i < 5; i++) { digitalWrite(LED_PIN, HIGH); delay(200); digitalWrite(LED_PIN, LOW); delay(200); } break;
        case '2': fadeInOut(3); break;
        case '3': heartbeat();  break;
        case '4': strobe();     break;
        case '5': breathe();    break;
        case '6': morseString("SOS"); break;
        case 'h': digitalWrite(LED_PIN, HIGH); Serial.println(F("ON"));  break;
        case 'l': digitalWrite(LED_PIN, LOW);  Serial.println(F("OFF")); break;
        default: break;
      }
    }
  }
}
