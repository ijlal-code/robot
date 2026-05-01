#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================= OLED =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ================= INCLUDE ANIMASI =================
#include "peak2_dance.h"
#include "monster_pacman.h"
#include "anjing_lompat.h"
#include "kerangka_terbakar.h"
#include "venom.h"
#include "meja_bundar.h"
#include "boneka_jempol.h"
#include "hiu_sepatu.h"
#include "pacman.h"
#include "kucing_pelangi.h"
#include "kucing_jalan.h"
#include "boneka_payung.h"
#include "kucing_ekorgoyang.h"
#include "tengkorak.h"
#include "buka_mata.h"
#include "api.h"
#include "giphy.h"
#include "all_frames.h"

// ================= STRUCT POINTER =================
typedef struct {
    uint16_t frame_count;
    uint16_t width;
    uint16_t height;
    const uint16_t* delays;
    const unsigned char** frames;
} AnimatedGIF_Pointer;

// ================= DELAY DEFAULT =================
uint16_t all_frames_delay[TOTAL_FRAMES];

void initAllFramesDelay() {
    for (int i = 0; i < TOTAL_FRAMES; i++) {
        all_frames_delay[i] = 50; // delay default
    }
}

// ================= OBJECT ALL FRAMES =================
const AnimatedGIF_Pointer all_frames_gif = {
    TOTAL_FRAMES,
    FRAME_WIDTH,
    FRAME_HEIGHT,
    all_frames_delay,
    frames
};

// ================= ENUM =================
enum AnimType {
    NORMAL,
    POINTER
};

// ================= WRAPPER =================
typedef struct {
    AnimType type;
    const void* anim;   // 🔥 FIX ERROR DI SINI
} AnimWrapper;

// ================= DAFTAR ANIMASI =================
AnimWrapper animations[] = {

    {NORMAL, &peak2_dance_gif},
    {NORMAL, &monster_pacman_gif},
    {NORMAL, &anjing_lompat_gif},
    {NORMAL, &kerangka_terbakar_gif},
    {NORMAL, &venom_gif},
    {NORMAL, &meja_bundar_gif},
    {NORMAL, &boneka_jempol_gif},
    {NORMAL, &hiu_sepatu_gif},
    {NORMAL, &pacman_gif},
    {NORMAL, &kucing_pelangi_gif},
    {NORMAL, &kucing_jalan_gif},
    {NORMAL, &boneka_payung_gif},
    {NORMAL, &kucing_ekorgoyang_gif},
    {NORMAL, &tengkorak_gif},
    {NORMAL, &buka_mata_gif},
    {NORMAL, &api_gif},
    {NORMAL, &giphy_gif},

    // 🔥 animasi dari all_frames.h
    {POINTER, &all_frames_gif}
};

const int TOTAL_ANIM = sizeof(animations) / sizeof(animations[0]);

// ================= VAR =================
int currentAnimIndex = 0;
int frame = 0;
unsigned long lastFrame = 0;

int repeatCount = 0;
int maxRepeat = 1;

// ================= SET ANIMASI =================
void setAnimation(int index) {
    currentAnimIndex = index;
    frame = 0;
    repeatCount = 0;

    if (animations[index].type == NORMAL) {
        const AnimatedGIF* a = (const AnimatedGIF*)animations[index].anim;
        maxRepeat = (a->frame_count < 20) ? 10 : 1;
    } else {
        const AnimatedGIF_Pointer* a = (const AnimatedGIF_Pointer*)animations[index].anim;
        maxRepeat = (a->frame_count < 20) ? 10 : 1;
    }
}

// ================= NEXT =================
void nextAnimation() {
    currentAnimIndex++;
    if (currentAnimIndex >= TOTAL_ANIM) {
        currentAnimIndex = 0;
    }
    setAnimation(currentAnimIndex);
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

    initAllFramesDelay(); // 🔥 penting

    setAnimation(0);
}

// ================= LOOP =================
void loop() {

    unsigned long currentMillis = millis();

    if (animations[currentAnimIndex].type == NORMAL) {

        const AnimatedGIF* a = (const AnimatedGIF*)animations[currentAnimIndex].anim;

        if (currentMillis - lastFrame >= a->delays[frame]) {
            lastFrame = currentMillis;
            frame++;

            if (frame >= a->frame_count) {
                frame = 0;
                repeatCount++;

                if (repeatCount >= maxRepeat) {
                    nextAnimation();
                }
            }
        }

        display.clearDisplay();
        display.drawBitmap(0, 0, a->frames[frame], a->width, a->height, SSD1306_WHITE);

    } else {

        const AnimatedGIF_Pointer* a = (const AnimatedGIF_Pointer*)animations[currentAnimIndex].anim;

        if (currentMillis - lastFrame >= 50) {
            lastFrame = currentMillis;
            frame++;

            if (frame >= a->frame_count) {
                frame = 0;
                repeatCount++;

                if (repeatCount >= maxRepeat) {
                    nextAnimation();
                }
            }
        }

        display.clearDisplay();
        display.drawBitmap(0, 0, a->frames[frame], a->width, a->height, SSD1306_WHITE);
    }

    display.display();
}