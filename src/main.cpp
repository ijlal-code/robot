#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================= OLED =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ================= EYE CONFIG =================
int leftEyeX = 35;
int rightEyeX = 75;
int eyeY = 20;
int eyeW = 20;
int eyeH = 25;

// Target posisi (biar smooth)
int targetLeftX = leftEyeX;
int targetRightX = rightEyeX;

// Blink
bool blink = false;
unsigned long lastBlink = 0;

// Timing gerakan
unsigned long lastMove = 0;

// ================= SETUP =================
void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED gagal");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);

  randomSeed(analogRead(0)); // biar random beda tiap nyala
}

// ================= UPDATE MATA =================
void updateEyes() {
  unsigned long now = millis();

  // ===== BLINK =====
  if (now - lastBlink > random(2000, 4000)) {
    blink = true;
    lastBlink = now;
  }

  if (blink && now - lastBlink > 150) {
    blink = false;
  }

  // ===== GERAK RANDOM =====
  if (now - lastMove > random(1500, 3000)) {
    int mode = random(0, 4);

    if (mode == 0) { // tengah
      targetLeftX = 35;
      targetRightX = 75;
    }
    else if (mode == 1) { // kiri
      targetLeftX = 20;
      targetRightX = 60;
    }
    else if (mode == 2) { // kanan
      targetLeftX = 50;
      targetRightX = 90;
    }
    else { // random bebas
      targetLeftX = random(20, 50);
      targetRightX = targetLeftX + 40;
    }

    lastMove = now;
  }

  // ===== SMOOTH MOVEMENT =====
  leftEyeX += (targetLeftX - leftEyeX) / 5;
  rightEyeX += (targetRightX - rightEyeX) / 5;
}

// ================= DRAW =================
void drawEyes() {
  display.clearDisplay();

  if (!blink) {
    // Mata terbuka
    display.fillRoundRect(leftEyeX, eyeY, eyeW, eyeH, 6, WHITE);
    display.fillRoundRect(rightEyeX, eyeY, eyeW, eyeH, 6, WHITE);

    // Pupil (biar lebih hidup)
    display.fillCircle(leftEyeX + eyeW/2, eyeY + eyeH/2, 4, BLACK);
    display.fillCircle(rightEyeX + eyeW/2, eyeY + eyeH/2, 4, BLACK);

  } else {
    // Mata kedip
    display.fillRect(leftEyeX, eyeY + eyeH/2, eyeW, 3, WHITE);
    display.fillRect(rightEyeX, eyeY + eyeH/2, eyeW, 3, WHITE);
  }

  display.display();
}

// ================= LOOP =================
void loop() {
  updateEyes();
  drawEyes();

  delay(30); // smooth animation
}