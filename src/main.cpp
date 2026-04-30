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
#include "all_frames.h"

// ================= VAR =================
int frame = 0;
unsigned long lastFrame = 0;

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  // I2C ESP32
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("OLED gagal!");
    while (true);
  }

  display.clearDisplay();
  display.display();
}

// ================= LOOP =================
void loop() {

  unsigned long currentMillis = millis();

  // delay per frame dari array kamu
  if (currentMillis - lastFrame >= peak2_dance_delays[frame]) {
    lastFrame = currentMillis;

    frame++;
    if (frame >= PEAK2_DANCE_FRAME_COUNT) {
      frame = 0;
    }
  }

  display.clearDisplay();

  // ================= DRAW FRAME =================
  display.drawBitmap(
    0,
    0,
    peak2_dance[frame],   // <-- ini yang benar (2D array)
    PEAK2_DANCE_WIDTH,
    PEAK2_DANCE_HEIGHT,
    SSD1306_WHITE
  );

  display.display();
}