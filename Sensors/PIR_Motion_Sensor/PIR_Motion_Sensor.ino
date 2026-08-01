/*
 * =========================================================
 *  PIR MOTION SENSOR – HC-SR501
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    VCC  -> 5V (or external 5–20V)
 *    GND  -> GND
 *    OUT  -> D3   (HIGH = motion detected)
 * ---------------------------------------------------------
 *  Module Potentiometers:
 *    Sx (Sensitivity) – rotate clockwise to increase range
 *    Tx (Time Delay)  – sets how long OUT stays HIGH
 *  Jumper:
 *    H → Repeat trigger (re-triggers while motion present)
 *    L → Single trigger (stays HIGH for Tx then LOW)
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
const int PIR_PIN = 3;
const int LED_PIN = 13;  // Built-in LED as indicator

// ── State ──────────────────────────────────────────────────
bool motionDetected = false;
bool lastState      = false;
unsigned long motionTime = 0;

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // HC-SR501 needs ~30-60s calibration after power-on
  Serial.println(F("=== PIR Motion Sensor Monitor ==="));
  Serial.println(F("Calibrating... please wait 30 seconds"));
  for (int i = 30; i > 0; i--) {
    Serial.print(i);
    Serial.print(F("  "));
    delay(1000);
  }
  Serial.println();
  Serial.println(F("Ready! Monitoring for motion..."));
  Serial.println(F("---------------------------------"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  motionDetected = (digitalRead(PIR_PIN) == HIGH);

  // --- Edge detection: only print on state change ---------
  if (motionDetected != lastState) {
    lastState = motionDetected;
    if (motionDetected) {
      motionTime = millis();
      Serial.print(F("["));
      Serial.print(millis() / 1000UL);
      Serial.println(F("s] MOTION DETECTED!"));
      digitalWrite(LED_PIN, HIGH);
    } else {
      unsigned long duration = (millis() - motionTime) / 1000UL;
      Serial.print(F("["));
      Serial.print(millis() / 1000UL);
      Serial.print(F("s] Motion ended. Duration: "));
      Serial.print(duration);
      Serial.println(F(" s"));
      digitalWrite(LED_PIN, LOW);
    }
  }

  delay(50); // Poll every 50 ms
}
