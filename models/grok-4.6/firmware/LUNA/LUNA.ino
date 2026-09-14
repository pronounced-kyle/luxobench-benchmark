/*
  LUNA — interactive desktop lamp
  Board: Seeed XIAO ESP32-S3 Sense (PSRAM on, USB CDC on boot)
  Libraries: U8g2, ESP32Servo, Adafruit NeoPixel
*/

#include <Wire.h>
#include <U8g2lib.h>
#include <ESP32Servo.h>
#include <Adafruit_NeoPixel.h>
#include <WiFi.h>
#include <WebServer.h>
#include "esp_camera.h"

#define PIN_SDA        D4
#define PIN_SCL        D5
#define PIN_SERVO_YAW  D1
#define PIN_SERVO_LEAN D3
#define PIN_NEOPIXEL   D8
#define N_LEDS         8

#define YAW_MIN        45
#define YAW_MAX        135
#define YAW_CENTER     90
#define LEAN_MIN       60
#define LEAN_MAX       120
#define LEAN_CENTER    90

#define TRACK_THRESHOLD  28
#define TRACK_MIN_MASS   90
#define SLEEP_MS         45000UL

#define PWDN_GPIO_NUM     -1
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM     10
#define SIOD_GPIO_NUM     40
#define SIOC_GPIO_NUM     39
#define Y9_GPIO_NUM       48
#define Y8_GPIO_NUM       11
#define Y7_GPIO_NUM       12
#define Y6_GPIO_NUM       14
#define Y5_GPIO_NUM       16
#define Y4_GPIO_NUM       18
#define Y3_GPIO_NUM       17
#define Y2_GPIO_NUM       15
#define VSYNC_GPIO_NUM    38
#define HREF_GPIO_NUM     47
#define PCLK_GPIO_NUM     13

U8G2_SSD1309_128X64_NONAME2_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
Servo servoYaw;
Servo servoLean;
Adafruit_NeoPixel ring(N_LEDS, PIN_NEOPIXEL, NEO_GRB + NEO_KHZ800);
WebServer server(80);

enum Face { FACE_IDLE, FACE_HAPPY, FACE_SURPRISE, FACE_SLEEPY, FACE_TRACK };
Face face = FACE_IDLE;

bool cameraOk = false;
bool trackingEnabled = true;
uint8_t *prevGray = nullptr;
int camW = 160;
int camH = 120;

float yawCmd = YAW_CENTER;
float leanCmd = LEAN_CENTER;
float yawFilt = YAW_CENTER;
float leanFilt = LEAN_CENTER;
float lightLevel = 0.6f;

unsigned long lastPresence = 0;
unsigned long lastBlink = 0;
bool blinkOn = false;
bool asleep = false;

static uint32_t warm(float v) {
  uint8_t r = (uint8_t)(255 * v);
  uint8_t g = (uint8_t)(170 * v);
  uint8_t b = (uint8_t)(70 * v);
  return ring.Color(r, g, b);
}

void setLight(float v) {
  lightLevel = constrain(v, 0.0f, 1.0f);
  for (int i = 0; i < N_LEDS; i++) ring.setPixelColor(i, warm(lightLevel));
  ring.show();
}

void drawFace(Face f, bool blink) {
  u8g2.clearBuffer();
  if (blink || f == FACE_SLEEPY) {
    u8g2.drawCircle(40, 26, 8, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT);
    u8g2.drawCircle(88, 26, 8, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT);
    if (f == FACE_SLEEPY) u8g2.drawCircle(64, 46, 8, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT);
    u8g2.sendBuffer();
    return;
  }
  if (f == FACE_HAPPY || f == FACE_TRACK) {
    u8g2.drawCircle(40, 30, 10, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT);
    u8g2.drawCircle(88, 30, 10, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT);
    u8g2.drawCircle(64, 36, 22, U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
    u8g2.sendBuffer();
    return;
  }
  if (f == FACE_SURPRISE) {
    u8g2.drawEllipse(40, 26, 6, 10, U8G2_DRAW_ALL);
    u8g2.drawEllipse(88, 26, 6, 10, U8G2_DRAW_ALL);
    u8g2.drawCircle(64, 48, 6, U8G2_DRAW_ALL);
    u8g2.sendBuffer();
    return;
  }
  u8g2.drawEllipse(40, 26, 7, 9, U8G2_DRAW_ALL);
  u8g2.drawEllipse(88, 26, 7, 9, U8G2_DRAW_ALL);
  u8g2.drawCircle(64, 40, 14, U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
  u8g2.sendBuffer();
}

bool initCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.frame_size = FRAMESIZE_QQVGA;
  config.pixel_format = PIXFORMAT_GRAYSCALE;
  config.grab_mode = CAMERA_GRAB_LATEST;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.jpeg_quality = 12;
  config.fb_count = 2;
  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("camera init failed — motion tracking disabled");
    return false;
  }
  sensor_t *s = esp_camera_sensor_get();
  if (s) {
    s->set_vflip(s, 1);
    s->set_hmirror(s, 1);
  }
  prevGray = (uint8_t *)heap_caps_malloc(camW * camH, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!prevGray) prevGray = (uint8_t *)malloc(camW * camH);
  return prevGray != nullptr;
}

void trackFrame() {
  if (!cameraOk || !trackingEnabled || asleep) return;
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) return;
  const int w = fb->width;
  const int h = fb->height;
  const int n = w * h;
  long sx = 0, sy = 0, mass = 0;
  if (prevGray) {
    for (int i = 0; i < n; i++) {
      int d = (int)fb->buf[i] - (int)prevGray[i];
      if (d < 0) d = -d;
      if (d > TRACK_THRESHOLD) {
        sx += (i % w);
        sy += (i / w);
        mass++;
      }
    }
    memcpy(prevGray, fb->buf, n);
  }
  esp_camera_fb_return(fb);

  if (mass > TRACK_MIN_MASS) {
    float nx = (float)sx / mass / w;
    float ny = (float)sy / mass / h;
    yawCmd = YAW_MIN + (1.0f - nx) * (YAW_MAX - YAW_MIN);
    leanCmd = LEAN_MIN + ny * (LEAN_MAX - LEAN_MIN);
    lastPresence = millis();
    asleep = false;
    face = mass > TRACK_MIN_MASS * 3 ? FACE_SURPRISE : FACE_HAPPY;
    lightLevel += (1.0f - lightLevel) * 0.15f;
  }
}

void restServos() {
  yawFilt += (YAW_CENTER - yawFilt) * 0.04f;
  leanFilt += (LEAN_CENTER - leanFilt) * 0.04f;
}

void handleRoot() {
  String html = F("<!doctype html><meta name=viewport content='width=device-width,initial-scale=1'>"
                  "<body style='font-family:sans-serif;background:#f3eee6;color:#1c1a17;padding:24px'>"
                  "<h1>LUNA</h1><form method=post action='/set'>"
                  "<p><button name=face value=idle>Idle</button> "
                  "<button name=face value=happy>Happy</button> "
                  "<button name=face value=surprise>Surprise</button> "
                  "<button name=face value=sleepy>Sleepy</button></p>"
                  "<p><button name=track value=on>Track on</button> "
                  "<button name=track value=off>Track off</button></p>"
                  "<p>Light <input type=range name=light min=0 max=100 value=60> "
                  "<button>Set</button></p></form></body>");
  server.send(200, "text/html", html);
}

void handleSet() {
  if (server.hasArg("face")) {
    String f = server.arg("face");
    if (f == "happy") face = FACE_HAPPY;
    else if (f == "surprise") face = FACE_SURPRISE;
    else if (f == "sleepy") face = FACE_SLEEPY;
    else face = FACE_IDLE;
    asleep = false;
  }
  if (server.hasArg("track")) trackingEnabled = server.arg("track") != "off";
  if (server.hasArg("light")) setLight(server.arg("light").toInt() / 100.0f);
  server.sendHeader("Location", "/");
  server.send(302, "text/plain", "");
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("LUNA boot");

  Wire.begin(PIN_SDA, PIN_SCL);
  u8g2.begin();
  u8g2.setContrast(180);
  drawFace(FACE_IDLE, false);

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  servoYaw.setPeriodHertz(50);
  servoLean.setPeriodHertz(50);
  servoYaw.attach(PIN_SERVO_YAW, 500, 2500);
  servoLean.attach(PIN_SERVO_LEAN, 500, 2500);
  servoYaw.write(YAW_CENTER);
  servoLean.write(LEAN_CENTER);

  ring.begin();
  ring.setBrightness(180);
  setLight(0.55f);

  cameraOk = initCamera();
  Serial.printf("camera %s\n", cameraOk ? "ok" : "missing");

  WiFi.mode(WIFI_AP);
  WiFi.softAP("LUNA-Lamp", "lumenlumen");
  server.on("/", handleRoot);
  server.on("/set", HTTP_POST, handleSet);
  server.begin();
  Serial.println("AP LUNA-Lamp  http://192.168.4.1");

  lastPresence = millis();
  lastBlink = millis();
}

void loop() {
  server.handleClient();

  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'c') { yawCmd = YAW_CENTER; leanCmd = LEAN_CENTER; }
    if (c == 's') { asleep = true; face = FACE_SLEEPY; }
    if (c == 'w') { asleep = false; lastPresence = millis(); }
    if (c == '1') face = FACE_IDLE;
    if (c == '2') face = FACE_HAPPY;
    if (c == '3') face = FACE_SURPRISE;
    if (c == '4') face = FACE_SLEEPY;
  }

  trackFrame();

  unsigned long now = millis();
  if (!asleep && now - lastPresence > SLEEP_MS) {
    asleep = true;
    face = FACE_SLEEPY;
  }

  if (asleep) {
    restServos();
    lightLevel += (0.08f - lightLevel) * 0.02f;
  } else {
    yawFilt += (yawCmd - yawFilt) * 0.12f;
    leanFilt += (leanCmd - leanFilt) * 0.12f;
    if (now - lastPresence > 800 && face == FACE_HAPPY) face = FACE_IDLE;
  }

  servoYaw.write((int)constrain(yawFilt, YAW_MIN, YAW_MAX));
  servoLean.write((int)constrain(leanFilt, LEAN_MIN, LEAN_MAX));
  setLight(lightLevel);

  if (now - lastBlink > 2400UL + (now % 900)) {
    blinkOn = true;
    lastBlink = now;
  }
  if (blinkOn && now - lastBlink > 140) blinkOn = false;

  drawFace(face, blinkOn && face != FACE_SLEEPY);
  delay(20);
}
