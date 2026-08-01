/*
 * =========================================================
 *  ESP32-CAM – Streaming Camera (WiFi MJPEG Stream)
 * =========================================================
 *  Board   : ESP32-CAM (AI-Thinker module)
 *  Select in IDE: Tools → Board → "AI Thinker ESP32-CAM"
 * ---------------------------------------------------------
 *  Wiring (programming via USB-UART):
 *    ESP32-CAM GND  -> FTDI GND
 *    ESP32-CAM 5V   -> FTDI VCC (5V)
 *    ESP32-CAM U0R  -> FTDI TX
 *    ESP32-CAM U0T  -> FTDI RX
 *    GPIO0          -> GND  (flash mode – remove for normal run)
 * ---------------------------------------------------------
 *  Library: ESP32 board package (includes camera library)
 *  Install: Preferences → Additional URLs:
 *    https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
 * ---------------------------------------------------------
 *  After upload: remove GPIO0-GND jumper, press RESET
 *  Open Serial Monitor → copy IP → open in browser
 *  Navigate to: http://<IP>/stream  for live MJPEG stream
 * =========================================================
 */

#include "esp_camera.h"
#include <WiFi.h>
#include "esp_http_server.h"

// ── WiFi Credentials ───────────────────────────────────────
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

// ── Camera Pin Config (AI-Thinker ESP32-CAM) ──────────────
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// ── MJPEG Boundary ────────────────────────────────────────
#define MJPEG_BOUNDARY     "gc0p4Jq0M2Yt08jU534c0p"
#define MJPEG_CONTENT_TYPE "multipart/x-mixed-replace; boundary=" MJPEG_BOUNDARY

httpd_handle_t cameraServer = NULL;

// ───────────────────────────────────────────────────────────
static esp_err_t streamHandler(httpd_req_t *req) {
  camera_fb_t *fb     = NULL;
  esp_err_t    res    = ESP_OK;
  char         partBuf[64];

  httpd_resp_set_type(req, MJPEG_CONTENT_TYPE);
  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");

  while (true) {
    fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println(F("Camera capture failed"));
      res = ESP_FAIL;
      break;
    }

    // Send MJPEG boundary
    size_t hdrLen = snprintf(partBuf, sizeof(partBuf),
      "--" MJPEG_BOUNDARY "\r\n"
      "Content-Type: image/jpeg\r\n"
      "Content-Length: %u\r\n\r\n", fb->len);

    res = httpd_resp_send_chunk(req, partBuf, hdrLen);
    if (res == ESP_OK)
      res = httpd_resp_send_chunk(req, (const char*)fb->buf, fb->len);
    if (res == ESP_OK)
      res = httpd_resp_send_chunk(req, "\r\n", 2);

    esp_camera_fb_return(fb);
    if (res != ESP_OK) break;
  }
  return res;
}

// ───────────────────────────────────────────────────────────
static esp_err_t captureHandler(httpd_req_t *req) {
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) {
    httpd_resp_send_500(req);
    return ESP_FAIL;
  }
  httpd_resp_set_type(req, "image/jpeg");
  httpd_resp_set_hdr(req, "Content-Disposition", "inline; filename=capture.jpg");
  httpd_resp_send(req, (const char*)fb->buf, fb->len);
  esp_camera_fb_return(fb);
  return ESP_OK;
}

// ───────────────────────────────────────────────────────────
void startCameraServer() {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.server_port = 80;

  if (httpd_start(&cameraServer, &config) == ESP_OK) {
    httpd_uri_t streamUri = { "/stream", HTTP_GET, streamHandler, NULL };
    httpd_uri_t captureUri = { "/capture", HTTP_GET, captureHandler, NULL };
    httpd_register_uri_handler(cameraServer, &streamUri);
    httpd_register_uri_handler(cameraServer, &captureUri);
    Serial.println(F("Camera server started"));
  }
}

// ───────────────────────────────────────────────────────────
bool initCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer   = LEDC_TIMER_0;
  config.pin_d0       = Y2_GPIO_NUM;
  config.pin_d1       = Y3_GPIO_NUM;
  config.pin_d2       = Y4_GPIO_NUM;
  config.pin_d3       = Y5_GPIO_NUM;
  config.pin_d4       = Y6_GPIO_NUM;
  config.pin_d5       = Y7_GPIO_NUM;
  config.pin_d6       = Y8_GPIO_NUM;
  config.pin_d7       = Y9_GPIO_NUM;
  config.pin_xclk     = XCLK_GPIO_NUM;
  config.pin_pclk     = PCLK_GPIO_NUM;
  config.pin_vsync    = VSYNC_GPIO_NUM;
  config.pin_href     = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn     = PWDN_GPIO_NUM;
  config.pin_reset    = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size   = FRAMESIZE_VGA;  // 640×480
  config.jpeg_quality = 12;             // 0-63, lower = better quality
  config.fb_count     = 2;

  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed: 0x%x\n", err);
    return false;
  }
  return true;
}

// ───────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  Serial.println(F("\n=== ESP32-CAM WiFi Stream ==="));

  if (!initCamera()) {
    Serial.println(F("Camera init failed! Restarting..."));
    delay(3000);
    ESP.restart();
  }

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print(F("Connecting to WiFi"));
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(F("."));
  }
  Serial.println();
  Serial.print(F("Connected! IP: "));
  Serial.println(WiFi.localIP());

  startCameraServer();

  Serial.print(F("Stream → http://"));
  Serial.print(WiFi.localIP());
  Serial.println(F("/stream"));
  Serial.print(F("Snapshot → http://"));
  Serial.print(WiFi.localIP());
  Serial.println(F("/capture"));
}

// ───────────────────────────────────────────────────────────
void loop() {
  delay(10000); // Nothing to do – server handles requests
}
