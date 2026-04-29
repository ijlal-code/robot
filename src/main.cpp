#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================= OLED =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ================= MODE =================
int mode = 0;
unsigned long lastModeChange = 0;

// ================= EYES =================
int leftEyeX = 35;
int rightEyeX = 75;
int targetLeftX = 35;
int targetRightX = 75;
bool blink = false;
unsigned long lastBlink = 0;
unsigned long lastMove = 0;

// ================= SETUP =================
void setup() {
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);

  randomSeed(analogRead(0));
}

// ================= EYES =================
void updateEyes() {
  unsigned long now = millis();

  if (now - lastBlink > random(2000, 4000)) {
    blink = true;
    lastBlink = now;
  }
  if (blink && now - lastBlink > 150) {
    blink = false;
  }

  if (now - lastMove > 2000) {
    targetLeftX = random(20, 50);
    targetRightX = targetLeftX + 40;
    lastMove = now;
  }

  leftEyeX += (targetLeftX - leftEyeX) / 5;
  rightEyeX += (targetRightX - rightEyeX) / 5;
}

void drawEyes() {
  if (!blink) {
    display.fillRoundRect(leftEyeX, 20, 20, 25, 6, WHITE);
    display.fillRoundRect(rightEyeX, 20, 20, 25, 6, WHITE);
  } else {
    display.fillRect(leftEyeX, 30, 20, 3, WHITE);
    display.fillRect(rightEyeX, 30, 20, 3, WHITE);
  }
}

// ================= STICKMAN =================
void drawStickman() {
  int t = millis() / 200;

  int armOffset = (t % 2 == 0) ? -10 : 10;
  int legOffset = (t % 2 == 0) ? -5 : 5;

  // kepala
  display.drawCircle(64, 20, 6, WHITE);

  // badan
  display.drawLine(64, 26, 64, 45, WHITE);

  // tangan
  display.drawLine(64, 30, 64 + armOffset, 35, WHITE);
  display.drawLine(64, 30, 64 - armOffset, 35, WHITE);

  // kaki
  display.drawLine(64, 45, 64 + legOffset, 55, WHITE);
  display.drawLine(64, 45, 64 - legOffset, 55, WHITE);
}

// ================= ROBOT =================
void drawRobot() {
  int y = 30 + sin(millis() / 200.0) * 5;

  // kepala
  display.drawRect(54, y - 15, 20, 15, WHITE);

  // mata
  display.fillRect(58, y - 10, 3, 3, WHITE);
  display.fillRect(67, y - 10, 3, 3, WHITE);

  // badan
  display.drawRect(54, y, 20, 15, WHITE);

  // tangan
  display.drawLine(54, y + 5, 45, y + 10, WHITE);
  display.drawLine(74, y + 5, 83, y + 10, WHITE);
}

// ================= CHARACTER =================
void drawCharacter() {
  int offset = sin(millis() / 300.0) * 10;

  // kepala
  display.fillCircle(64 + offset, 25, 8, WHITE);

  // badan
  display.drawLine(64 + offset, 33, 64 + offset, 50, WHITE);

  // tangan goyang
  display.drawLine(64 + offset, 35, 64 + offset + 10, 45, WHITE);
  display.drawLine(64 + offset, 35, 64 + offset - 10, 45, WHITE);
}

// ================= DISPLAY =================
void updateDisplay() {
  display.clearDisplay();

  if (mode == 0) {
    updateEyes();
    drawEyes();
  }
  else if (mode == 1) {
    drawStickman();
  }
  else if (mode == 2) {
    drawRobot();
  }
  else if (mode == 3) {
    drawCharacter();
  }

  display.display();
}

// ================= LOOP =================
void loop() {
  // Ganti mode tiap 5 detik
  if (millis() - lastModeChange > 5000) {
    mode = (mode + 1) % 4;
    lastModeChange = millis();
  }

  updateDisplay();
  delay(30);
}