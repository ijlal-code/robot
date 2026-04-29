#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Frame index
int frame = 0;
unsigned long lastFrame = 0;

// ================= SETUP =================
void setup() {
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
}

// ================= FRAME 1 =================
void drawFrame1() {
  // Kepala
  display.drawCircle(64, 20, 6, WHITE);

  // Badan
  display.drawLine(64, 26, 64, 45, WHITE);

  // Tangan naik
  display.drawLine(64, 30, 80, 20, WHITE);
  display.drawLine(64, 30, 48, 20, WHITE);

  // Kaki
  display.drawLine(64, 45, 75, 55, WHITE);
  display.drawLine(64, 45, 53, 55, WHITE);
}

// ================= FRAME 2 =================
void drawFrame2() {
  display.drawCircle(64, 20, 6, WHITE);
  display.drawLine(64, 26, 64, 45, WHITE);

  // tangan turun
  display.drawLine(64, 30, 80, 40, WHITE);
  display.drawLine(64, 30, 48, 40, WHITE);

  // kaki silang
  display.drawLine(64, 45, 70, 55, WHITE);
  display.drawLine(64, 45, 58, 55, WHITE);
}

// ================= FRAME 3 =================
void drawFrame3() {
  display.drawCircle(64, 20, 6, WHITE);
  display.drawLine(64, 26, 64, 45, WHITE);

  // tangan satu naik satu turun
  display.drawLine(64, 30, 80, 20, WHITE);
  display.drawLine(64, 30, 48, 40, WHITE);

  // kaki beda arah
  display.drawLine(64, 45, 75, 55, WHITE);
  display.drawLine(64, 45, 58, 55, WHITE);
}

// ================= FRAME 4 =================
void drawFrame4() {
  display.drawCircle(64, 20, 6, WHITE);
  display.drawLine(64, 26, 64, 45, WHITE);

  display.drawLine(64, 30, 80, 40, WHITE);
  display.drawLine(64, 30, 48, 20, WHITE);

  display.drawLine(64, 45, 70, 55, WHITE);
  display.drawLine(64, 45, 53, 55, WHITE);
}

// ================= LOOP =================
void loop() {
  if (millis() - lastFrame > 200) { // speed animasi
    frame++;
    if (frame > 3) frame = 0;
    lastFrame = millis();
  }

  display.clearDisplay();

  switch (frame) {
    case 0: drawFrame1(); break;
    case 1: drawFrame2(); break;
    case 2: drawFrame3(); break;
    case 3: drawFrame4(); break;
  }

  display.display();
}