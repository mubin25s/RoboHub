/*
 * =========================================================
 *  MICROPHONE – MAX9814 Auto-Gain Amplifier
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    VDD  -> 3.3V or 5V
 *    GND  -> GND
 *    OUT  -> A0   (analog audio signal)
 *    GAIN -> Leave floating = 60dB gain
 *            Connect to GND  = 50dB gain
 *            Connect to VDD  = 40dB gain
 *    AR   -> Leave floating (default attack/release)
 * ---------------------------------------------------------
 *  The MAX9814 outputs a centered audio signal around VCC/2.
 *  We measure amplitude by finding the peak-to-peak deviation.
 * =========================================================
 */

// ── Pin Definitions ────────────────────────────────────────
#define MIC_PIN A0

// ── Sampling ───────────────────────────────────────────────
#define SAMPLE_WINDOW_MS  50    // Measurement window in ms
#define SAMPLE_RATE_HZ   9000  // ~9 kHz sample rate via ADC

// ── Volume Bar Chart width ─────────────────────────────────
#define BAR_WIDTH 40

// ── Clap Detection ─────────────────────────────────────────
#define CLAP_THRESHOLD    400   // Peak-to-peak amplitude threshold
#define CLAP_DEBOUNCE_MS  300

unsigned long lastClapMs = 0;
int clapCount = 0;

// ───────────────────────────────────────────────────────────
int measureAmplitude() {
  unsigned long startMs  = millis();
  int signalMax = 0;
  int signalMin = 1023;

  while (millis() - startMs < SAMPLE_WINDOW_MS) {
    int sample = analogRead(MIC_PIN);
    if (sample > signalMax) signalMax = sample;
    if (sample < signalMin) signalMin = sample;
  }

  return (signalMax - signalMin); // Peak-to-peak amplitude
}

// ───────────────────────────────────────────────────────────
void printVolumeBar(int amplitude) {
  int barLen = map(amplitude, 0, 1023, 0, BAR_WIDTH);
  barLen = constrain(barLen, 0, BAR_WIDTH);

  Serial.print(F("|"));
  for (int i = 0; i < BAR_WIDTH; i++) {
    if (i < barLen) {
      if (i < BAR_WIDTH / 3)       Serial.print(F("="));
      else if (i < 2*BAR_WIDTH/3)  Serial.print(F("="));
      else                         Serial.print(F("!"));
    } else {
      Serial.print(F(" "));
    }
  }
  Serial.print(F("| "));
  Serial.print(amplitude);
  Serial.print(F(" "));
}

// ───────────────────────────────────────────────────────────
// Convert peak-to-peak to approximate dB SPL (rough estimate)
float amplitudeToDecibels(int peakPeak) {
  if (peakPeak < 1) return 0.0;
  return 20.0 * log10((float)peakPeak / 1023.0 * 3.3);
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200); // High baud for fast audio output
  Serial.println(F("=== MAX9814 Microphone Monitor ==="));
  Serial.println(F("Volume Bar (40 chars) | Amplitude | dB Approx | Notes"));
  Serial.println(F("------------------------------------------------------"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  int  amplitude = measureAmplitude();
  float db       = amplitudeToDecibels(amplitude);

  // --- Print volume bar -----------------------------------
  printVolumeBar(amplitude);

  // --- Print dB -------------------------------------------
  Serial.print(F("| "));
  if (db < -20)       Serial.print(F("QUIET  "));
  else if (db < -10)  Serial.print(F("NORMAL "));
  else if (db < -5)   Serial.print(F("LOUD   "));
  else                Serial.print(F("VERY LOUD"));
  Serial.println();

  // --- Clap detection -------------------------------------
  if (amplitude > CLAP_THRESHOLD) {
    unsigned long now = millis();
    if (now - lastClapMs > CLAP_DEBOUNCE_MS) {
      lastClapMs = now;
      clapCount++;
      Serial.print(F("*** CLAP #"));
      Serial.print(clapCount);
      Serial.println(F(" detected! ***"));
    }
  }
}
