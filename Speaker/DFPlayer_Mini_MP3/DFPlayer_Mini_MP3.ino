/*
 * =========================================================
 *  SPEAKER – DFPlayer Mini (MP3 Player Module)
 * =========================================================
 *  Board   : Arduino Uno / Nano / Mega
 * ---------------------------------------------------------
 *  Wiring:
 *    DFPlayer VCC   -> 5V
 *    DFPlayer GND   -> GND
 *    DFPlayer TX    -> D10 (Arduino RX via SoftwareSerial)
 *    DFPlayer RX    -> D11 (through 1kΩ resistor!)
 *    DFPlayer SPK_1 -> Speaker +
 *    DFPlayer SPK_2 -> Speaker –
 *    DFPlayer BUSY  -> D12 (LOW when playing)
 * ---------------------------------------------------------
 *  Library: "DFRobotDFPlayerMini"
 *  Install: Library Manager → search "DFRobot DFPlayer"
 * ---------------------------------------------------------
 *  SD Card: FAT32, files named 0001.mp3, 0002.mp3, etc.
 *           Place in root folder (or /MP3 subfolder)
 * =========================================================
 */

#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// ── Pins ───────────────────────────────────────────────────
#define DF_RX 10   // Arduino listens on this pin (DFPlayer TX)
#define DF_TX 11   // Arduino sends on this pin   (DFPlayer RX)
#define BUSY_PIN 12

SoftwareSerial dfSerial(DF_RX, DF_TX);
DFRobotDFPlayerMini dfPlayer;

// ── Playback State ─────────────────────────────────────────
int  currentTrack = 1;
int  totalTracks  = 0;
int  volume       = 20; // 0–30

// ───────────────────────────────────────────────────────────
void printPlayerDetail(uint8_t type, int value) {
  switch (type) {
    case TimeOut:         Serial.println(F("DFPlayer: Time Out!"));         break;
    case WrongStack:      Serial.println(F("DFPlayer: Stack Wrong!"));      break;
    case DFPlayerCardInserted:  Serial.println(F("SD Card inserted!"));     break;
    case DFPlayerCardRemoved:   Serial.println(F("SD Card removed!"));      break;
    case DFPlayerCardOnline:    Serial.println(F("SD Card online!"));       break;
    case DFPlayerPlayFinished:
      Serial.print(F("Track "));
      Serial.print(value);
      Serial.println(F(" finished."));
      break;
    case DFPlayerError:
      Serial.print(F("DFPlayer Error: "));
      switch (value) {
        case Busy:           Serial.println(F("Card not found")); break;
        case Sleeping:       Serial.println(F("Sleeping"));       break;
        case FileMismatch:   Serial.println(F("File mismatch"));  break;
        default:             Serial.println(value);               break;
      }
      break;
    default: break;
  }
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  dfSerial.begin(9600);
  pinMode(BUSY_PIN, INPUT);

  Serial.println(F("=== DFPlayer Mini MP3 Speaker ==="));
  Serial.println(F("Initializing..."));

  if (!dfPlayer.begin(dfSerial)) {
    Serial.println(F("ERROR: DFPlayer not found!"));
    Serial.println(F("Check: 1kΩ on RX, SD card inserted, wiring"));
    while (true);
  }

  dfPlayer.setTimeOut(500);
  dfPlayer.volume(volume);     // Set volume
  dfPlayer.EQ(DFPLAYER_EQ_NORMAL); // Normal EQ

  totalTracks = dfPlayer.readFileCounts();
  Serial.print(F("Files on SD: "));
  Serial.println(totalTracks);
  Serial.println(F("Commands: p=play/pause, n=next, b=back, +=vol up, -=vol down, s=stop, 1-9=track"));

  dfPlayer.play(1); // Auto-play track 1
  Serial.println(F("Playing track 1..."));
}

// ───────────────────────────────────────────────────────────
void loop() {
  // --- Handle DFPlayer events ----------------------------
  if (dfPlayer.available()) {
    printPlayerDetail(dfPlayer.readType(), dfPlayer.read());
  }

  // --- Serial commands ------------------------------------
  if (Serial.available()) {
    char cmd = Serial.read();
    switch (cmd) {
      case 'p':
        if (digitalRead(BUSY_PIN) == LOW) { dfPlayer.pause();  Serial.println(F("Paused")); }
        else                              { dfPlayer.start();  Serial.println(F("Playing")); }
        break;
      case 'n':
        dfPlayer.next();
        Serial.println(F("Next track"));
        break;
      case 'b':
        dfPlayer.previous();
        Serial.println(F("Previous track"));
        break;
      case '+':
        if (volume < 30) { volume++; dfPlayer.volume(volume); }
        Serial.print(F("Volume: ")); Serial.println(volume);
        break;
      case '-':
        if (volume > 0)  { volume--; dfPlayer.volume(volume); }
        Serial.print(F("Volume: ")); Serial.println(volume);
        break;
      case 's':
        dfPlayer.stop();
        Serial.println(F("Stopped"));
        break;
      default:
        if (cmd >= '1' && cmd <= '9') {
          int track = cmd - '0';
          dfPlayer.play(track);
          Serial.print(F("Playing track ")); Serial.println(track);
        }
        break;
    }
  }
}
