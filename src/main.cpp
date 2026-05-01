#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <Firebase_ESP_Client.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================= FIREBASE =================
#define API_KEY "AIzaSyDHd2NmDoLwNMm266zcPMIHeWT05Au7K_E"
#define DATABASE_URL "https://sentinel-oled-default-rtdb.asia-southeast1.firebasedatabase.app"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// ================= OLED =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ================= INCLUDE FILE FRAME =================
#include "Desain_tanpa_judul.h"
#include "peak2_dance.h"

// ================= DAFTAR ANIMASI =================
const AnimatedGIF* animations[] = {
    &Desain_tanpa_judul_gif,
    &peak2_dance_gif   // ← SESUAI FILE KAMU
};

const char* animationNames[] = {
    "kicau",
    "robot"
};

const int TOTAL_ANIM = sizeof(animations) / sizeof(animations[0]);

// ================= VAR =================
int currentAnimIndex = 0;
const AnimatedGIF* currentAnim = animations[0];

int frame = 0;
unsigned long lastFrame = 0;

String mode = "auto";
String selectedAnim = "kicau";

// ================= SET ANIMASI =================
void setAnimationByIndex(int index) {
    currentAnimIndex = index;
    currentAnim = animations[index];
    frame = 0;
}

void setAnimationByName(String name) {
    for (int i = 0; i < TOTAL_ANIM; i++) {
        if (name == animationNames[i]) {
            setAnimationByIndex(i);
            break;
        }
    }
}

// ================= NEXT ANIMASI =================
void nextAnimation() {
    currentAnimIndex++;
    if (currentAnimIndex >= TOTAL_ANIM) {
        currentAnimIndex = 0;
    }
    setAnimationByIndex(currentAnimIndex);
}

// ================= SETUP =================
void setup() {
    Serial.begin(115200);
    Wire.begin(21, 22);

    if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        Serial.println("OLED gagal!");
        while (true);
    }

    display.clearDisplay();
    display.display();

    // WiFi auto
    WiFiManager wm;
    wm.autoConnect("OLED_Setup");

    // Firebase
    config.api_key = API_KEY;
    config.database_url = DATABASE_URL;

    Firebase.begin(&config, &auth);
    Firebase.reconnectWiFi(true);

    // default animasi
    setAnimationByIndex(0);
}

// ================= LOOP =================
void loop() {

    // ===== AMBIL DATA FIREBASE =====
    if (Firebase.RTDB.getString(&fbdo, "oled_control/mode")) {
        mode = fbdo.stringData();
    }

    if (Firebase.RTDB.getString(&fbdo, "oled_control/animation")) {
        selectedAnim = fbdo.stringData();
    }

    // ===== VALIDASI MODE =====
    if (mode != "auto" && mode != "manual") {
        mode = "auto";
    }

    // ===== MODE MANUAL =====
    if (mode == "manual") {
        setAnimationByName(selectedAnim);
    }

    unsigned long currentMillis = millis();

    // ===== LOOP FRAME =====
    if (currentMillis - lastFrame >= currentAnim->delays[frame]) {
        lastFrame = currentMillis;

        frame++;

        if (frame >= currentAnim->frame_count) {
            frame = 0;

            // AUTO → pindah animasi
            if (mode == "auto") {
                nextAnimation();
            }
        }
    }

    // ===== DISPLAY =================
    display.clearDisplay();

    display.drawBitmap(
        0,
        0,
        currentAnim->frames[frame],   // ← PENTING: pakai indexing, bukan pointer offset
        currentAnim->width,
        currentAnim->height,
        SSD1306_WHITE
    );

    display.display();
}