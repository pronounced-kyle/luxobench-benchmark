LUNA firmware — flash notes
===========================

Board: Seeed XIAO ESP32-S3 Sense
IDE:   Arduino IDE 2.x
Core:  esp32 by Espressif, 3.x

1. Arduino → Preferences → Additional boards manager URLs:
   https://espressif.github.io/arduino-esp32/package_esp32_index.json

2. Boards Manager: install "esp32" (Espressif).

3. Tools menu:
   Board: XIAO_ESP32S3
   PSRAM: OPI PSRAM
   USB CDC On Boot: Enabled
   Upload Speed: 921600
   Port: the new USB serial device

Pins (XIAO ESP32-S3 Sense)
   OLED SDA  D4
   OLED SCL  D5
   Yaw servo D1
   Lean servo D3
   LED ring  D8
   5V rail   PSU (not XIAO 5V)
   GND       common

4. Library Manager: U8g2, ESP32Servo, Adafruit NeoPixel.

5. Open LUNA.ino. Plug in the XIAO.
   Hold BOOT, tap RESET, release BOOT. Click Upload.

6. Serial Monitor 115200. You should see:
   LUNA boot
   camera ok
   AP LUNA-Lamp  http://192.168.4.1

If the OLED is blank, try the other SSD1309 constructor in the sketch
(NONAME0 instead of NONAME2), or swap D4/D5.

If servos twitch: power them from the 5V 3A supply, not the XIAO 5V pin,
and keep the 470 µF capacitor across the servo rail.

Wi-Fi AP password: lumenlumen
