/*
 * =========================================================
 *  MICROPHONE – KY-037 / KY-038 Sound Sensor
 *               + FFT-style frequency detection
 * =========================================================
 *  Board   : Arduino Uno / Nano
 * ---------------------------------------------------------
 *  Wiring:
 *    VCC  -> 5V
 *    GND  -> GND
 *    AO   -> A0   (analog audio)
 *    DO   -> D2   (digital threshold – interrupt)
 * ---------------------------------------------------------
 *  Library: ArduinoFFT (optional, for frequency analysis)
 *  Install: Library Manager → search "arduinoFFT"
 * =========================================================
 */

// ── Comment out the next line if arduinoFFT is not installed ──
#define USE_FFT

#ifdef USE_FFT
  #include <arduinoFFT.h>
#endif

// ── Pin Definitions ────────────────────────────────────────
#define MIC_ANALOG  A0
#define MIC_DIGITAL 2

// ── FFT Configuration ──────────────────────────────────────
#define SAMPLES       128     // Must be power of 2
#define SAMPLING_FREQ 8000    // Hz — max ~10 kHz for ADC

#ifdef USE_FFT
  double vReal[SAMPLES];
  double vImag[SAMPLES];
  ArduinoFFT<double> FFT = ArduinoFFT<double>(vReal, vImag, SAMPLES, SAMPLING_FREQ);
#endif

// ── Variables ──────────────────────────────────────────────
volatile bool loudEvent = false;
unsigned long samplingPeriodUs;

// ── Interrupt handler ──────────────────────────────────────
void IRAM_ATTR onLoudSound() {
  loudEvent = true;
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  pinMode(MIC_DIGITAL, INPUT);
  attachInterrupt(digitalPinToInterrupt(MIC_DIGITAL), onLoudSound, RISING);

  samplingPeriodUs = round(1000000.0 / SAMPLING_FREQ);

  Serial.println(F("=== KY-038 Microphone + FFT Analysis ==="));
  Serial.println(F("Send any key to trigger FFT analysis"));
}

// ───────────────────────────────────────────────────────────
#ifdef USE_FFT
void runFFT() {
  Serial.println(F("--- Sampling audio ---"));
  // Collect samples
  for (int i = 0; i < SAMPLES; i++) {
    unsigned long t = micros();
    vReal[i] = analogRead(MIC_ANALOG);
    vImag[i] = 0.0;
    while (micros() - t < samplingPeriodUs);
  }

  // Apply Hamming window
  FFT.windowing(FFTWindow::Hamming, FFTDirection::Forward);
  // Compute FFT
  FFT.compute(FFTDirection::Forward);
  // Get magnitudes
  FFT.complexToMagnitude();
  // Find peak frequency
  double peakFreq = FFT.majorPeak();

  Serial.print(F("Peak Frequency: "));
  Serial.print(peakFreq, 1);
  Serial.println(F(" Hz"));

  // Print spectrum (first 20 bins)
  Serial.println(F("Spectrum (bin → magnitude):"));
  for (int i = 1; i < 20; i++) {
    double freq = (i * SAMPLING_FREQ) / SAMPLES;
    Serial.print(freq, 0);
    Serial.print(F(" Hz: "));
    int bars = (int)(vReal[i] / 50);
    for (int j = 0; j < bars && j < 30; j++) Serial.print(F("█"));
    Serial.println();
  }
}
#endif

// ───────────────────────────────────────────────────────────
void loop() {
  // --- Interrupt-based loud sound alert ------------------
  if (loudEvent) {
    loudEvent = false;
    Serial.print(F("["));
    Serial.print(millis());
    Serial.println(F(" ms] LOUD SOUND via interrupt!"));
  }

  // --- Trigger FFT on any Serial input -------------------
  if (Serial.available()) {
    Serial.read();
    #ifdef USE_FFT
      runFFT();
    #else
      Serial.println(F("FFT not enabled. Install arduinoFFT library."));
    #endif
  }

  // Continuous amplitude reading
  int val = analogRead(MIC_ANALOG);
  int pct = map(val, 300, 1023, 0, 100);
  pct = constrain(pct, 0, 100);
  // Simple level meter every 100ms
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 100) {
    lastPrint = millis();
    Serial.print(pct); Serial.println(F("%"));
  }
}
