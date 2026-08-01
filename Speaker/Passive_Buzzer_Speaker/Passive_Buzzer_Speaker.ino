/*
 * =========================================================
 *  SPEAKER – Passive Buzzer (Melody & Tones)
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring (passive buzzer):
 *    "+" -> D9 (PWM pin)
 *    "-" -> GND
 *
 *  Passive buzzer requires a frequency signal (tone()).
 *  Active buzzer just needs HIGH/LOW — see Active_Buzzer.ino
 * ---------------------------------------------------------
 *  The built-in tone() function generates a square wave
 *  on any digital pin. Use noTone() to stop.
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
#define BUZZER_PIN 9

// ── Note Frequencies (Hz) ──────────────────────────────────
#define NOTE_C4  262
#define NOTE_D4  294
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_D5  587
#define NOTE_E5  659
#define NOTE_G5  784
#define REST       0

// ── Melody: Mario Theme (opening) ─────────────────────────
const int melody[] = {
  NOTE_E5, NOTE_E5, REST,   NOTE_E5, REST,
  NOTE_C5, NOTE_E5, REST,   NOTE_G5, REST,
  REST,    NOTE_G4, REST
};

const int durations[] = {
  150, 150, 150, 150, 150,
  150, 150, 150, 150, 150,
  300, 150, 300
};

const int MELODY_LEN = sizeof(melody) / sizeof(melody[0]);

// ── Bark / Alert Sounds ────────────────────────────────────
void beepShort()  { tone(BUZZER_PIN, 1000, 100); delay(150); }
void beepLong()   { tone(BUZZER_PIN, 1000, 500); delay(600); }
void beepError()  {
  for (int i = 0; i < 3; i++) {
    tone(BUZZER_PIN, 300, 200); delay(250);
  }
}
void beepSuccess() {
  tone(BUZZER_PIN, 523, 100); delay(150);
  tone(BUZZER_PIN, 659, 100); delay(150);
  tone(BUZZER_PIN, 784, 300); delay(400);
}
void siren() {
  for (int f = 500; f <= 1500; f += 50) { tone(BUZZER_PIN, f); delay(10); }
  for (int f = 1500; f >= 500; f -= 50) { tone(BUZZER_PIN, f); delay(10); }
  noTone(BUZZER_PIN);
}

// ───────────────────────────────────────────────────────────
void playMelody() {
  Serial.println(F("Playing: Mario Theme"));
  for (int i = 0; i < MELODY_LEN; i++) {
    if (melody[i] == REST) {
      noTone(BUZZER_PIN);
    } else {
      tone(BUZZER_PIN, melody[i], durations[i]);
    }
    delay(durations[i] + 20); // Small gap between notes
  }
  noTone(BUZZER_PIN);
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println(F("=== Passive Buzzer / Speaker Control ==="));
  Serial.println(F("Commands:"));
  Serial.println(F("  '1' → Short beep"));
  Serial.println(F("  '2' → Long beep"));
  Serial.println(F("  '3' → Error sound"));
  Serial.println(F("  '4' → Success jingle"));
  Serial.println(F("  '5' → Siren"));
  Serial.println(F("  'm' → Play Mario theme"));

  beepSuccess(); // Startup sound
}

// ───────────────────────────────────────────────────────────
void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();
    switch (cmd) {
      case '1': beepShort();   break;
      case '2': beepLong();    break;
      case '3': beepError();   break;
      case '4': beepSuccess(); break;
      case '5': siren();       break;
      case 'm': playMelody();  break;
      default: break;
    }
  }
}
