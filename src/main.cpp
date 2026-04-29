#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================= OLED CONFIG =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ================= INCLUDE FRAME =================
// PASTE SEMUA FRAME KAMU DI SINI (file all_frames.h)
// ATAU langsung include jika sudah terpisah
#include "all_frames.h"

// ================= VAR =================
int frame = 0;
unsigned long lastFrame = 0;
int frameDelay = 100; // kecepatan animasi (ms)

// ================= SETUP =================
void setup() {
  Wire.begin(21, 22); // ESP32 (SDA, SCL)

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.begin(115200);
    Serial.println("OLED gagal!");
    while (true);
  }

  display.clearDisplay();
  display.display();
}

// ================= LOOP =================
void loop() {

  // Update frame berdasarkan waktu
  if (millis() - lastFrame > frameDelay) {
    frame++;
    if (frame >= epd_bitmap_allArray_LEN) {
      frame = 0; // loop ulang
    }
    lastFrame = millis();
  }

  display.clearDisplay();

  // Karena bitmap kamu FULL 128x64 → langsung tampil
  display.drawBitmap(
    0, 
    0,
    epd_bitmap_allArray[frame],
    128,
    64,
    WHITE
  );

  display.display();
}