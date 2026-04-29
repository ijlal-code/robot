#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <RTClib.h>
#include <GyverINA.h>
#include <WiFi.h>
#include <WebServer.h>

// ==================== PIN ====================
#define OLED_SDA 21
#define OLED_SCL 22
#define TTP223_PIN 10
#define BUZZER_PIN 3

// ==================== WIFI ====================
const char* ssid = "Smart_dash";
const char* password = "12345678";

// ==================== MODULE ====================
Adafruit_SSD1306 display(128, 64, &Wire, -1);
RTC_DS1307 rtc;
INA226 ina;
WebServer server(80);

// ==================== GLOBAL ====================
int currentMode = 0;
const int TOTAL_MODES = 5;

// Voltage
float currentVoltage = 0;
float maxVoltage = 0;
float minVoltage = 100;

// Settings
int blinkSpeed = 2000;
int moveSpeed = 2;
int buzzerVolume = 50;

// Timing
unsigned long lastDisplayUpdate = 0;
unsigned long lastSensorUpdate = 0;

// ==================== HELPER ====================
void centerText(String text, int y, int size = 1) {
  display.setTextSize(size);
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((128 - w) / 2, y);
  display.print(text);
}

// ==================== BUZZER ====================
void beep(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(50);
    digitalWrite(BUZZER_PIN, LOW);
    delay(100);
  }
}

// ==================== EYES ====================
int leftEyeX = 40, rightEyeX = 80;
int eyeY = 18;
int eyeWidth = 25, eyeHeight = 30;

void displayEyes() {
  display.fillRoundRect(leftEyeX, eyeY, eyeWidth, eyeHeight, 5, SSD1306_WHITE);
  display.fillRoundRect(rightEyeX, eyeY, eyeWidth, eyeHeight, 5, SSD1306_WHITE);
}

// ==================== DISPLAY ====================
void displayVoltage() {
  centerText("VOLTAGE", 5);

  display.setTextSize(4);
  String v = String(currentVoltage, 1);

  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(v, 0, 0, &x1, &y1, &w, &h);

  display.setCursor((128 - w) / 2, 20);
  display.print(v);

  centerText("VOLTS", 52);
}

void displayVoltageStats() {
  centerText("VOLT STATS", 5);

  if (currentVoltage > maxVoltage) maxVoltage = currentVoltage;
  if (currentVoltage < minVoltage && currentVoltage > 0) minVoltage = currentVoltage;

  centerText("NOW: " + String(currentVoltage,1), 18);
  centerText("MAX: " + String(maxVoltage,1), 30);
  centerText("MIN: " + String(minVoltage,1), 42);
}

void displayClock() {
  DateTime now = rtc.now();

  centerText("CLOCK", 5);

  display.setTextSize(3);
  String timeText =
    (now.hour()<10?"0":"") + String(now.hour()) + ":" +
    (now.minute()<10?"0":"") + String(now.minute());

  int16_t x1,y1;
  uint16_t w,h;
  display.getTextBounds(timeText,0,0,&x1,&y1,&w,&h);

  display.setCursor((128-w)/2,22);
  display.print(timeText);

  centerText(String(now.day()) + "/" + String(now.month()) + "/" + String(now.year()), 52);
}

void displayAll() {
  centerText("SYSTEM INFO", 5);

  centerText("Volt: " + String(currentVoltage,1) + "V", 20);

  DateTime now = rtc.now();
  centerText("Time: " + String(now.hour()) + ":" + String(now.minute()), 35);
}

// ==================== UPDATE DISPLAY ====================
void updateDisplay() {
  display.clearDisplay();

  switch(currentMode) {
    case 0: displayEyes(); break;
    case 1: displayVoltage(); break;
    case 2: displayVoltageStats(); break;
    case 3: displayClock(); break;
    case 4: displayAll(); break;
  }

  display.display();
}

// ==================== SENSOR ====================
void updateSensor() {
  currentVoltage = ina.getVoltage();
}

// ==================== BUTTON ====================
void handleButton() {
  static bool last = HIGH;
  bool now = digitalRead(TTP223_PIN);

  if (last == LOW && now == HIGH) {
    currentMode = (currentMode + 1) % TOTAL_MODES;
    beep(1);
  }
  last = now;
}

// ==================== WEB ====================
void handleData() {
  String data = "";
  data += "Voltage:" + String(currentVoltage,1);
  server.send(200, "text/plain", data);
}

// ==================== SETUP ====================
void setup() {
  Serial.begin(115200);

  Wire.begin(OLED_SDA, OLED_SCL);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();

  rtc.begin();
  ina.begin(0.1);

  pinMode(TTP223_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  WiFi.softAP(ssid, password);

  server.on("/data", handleData);
  server.begin();

  beep(2);
}

// ==================== LOOP ====================
void loop() {
  server.handleClient();

  handleButton();

  if (millis() - lastSensorUpdate > 1000) {
    updateSensor();
    lastSensorUpdate = millis();
  }

  if (millis() - lastDisplayUpdate > 200) {
    updateDisplay();
    lastDisplayUpdate = millis();
  }

  delay(10);
}