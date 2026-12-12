#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <time.h>
#include "jellyfish_bitmap.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define TOUCH_PIN 32
#define BUZZER 26

String kuboName = "KUBO";
String theme = "jellyfish";
String voice = "robo";
String serverIP = "192.168.1.100";
bool aiMode = false;
bool isAwake = false;

const char* ssid = "UN_WIFI_NAME";
const char* password = "UN_WIFI_PASSWORD";

unsigned long lastTapTime = 0;
int tapCount = 0;

void beep(int f) { tone(BUZZER, f, 100); }

void showFace(String type) {
  display.clearDisplay();
  if(type=="happy") {
    display.drawBitmap(0,0, jellyfish_smiling, 128, 64, SSD1306_WHITE);
  } else if(type=="normal") {
    display.drawBitmap(0,0, jellyfish_open, 128, 64, SSD1306_WHITE);
  } else if(type=="sleep") {
    display.drawBitmap(0,0, jellyfish_open, 128, 64, SSD1306_WHITE);
    display.fillRect(35,24,18,10, SSD1306_BLACK);
    display.fillRect(72,24,18,10, SSD1306_BLACK);
    display.drawLine(35,30,53,30, SSD1306_WHITE);
    display.drawLine(72,30,90,30, SSD1306_WHITE);
  }
  display.display();
}

void bootAnimation() {
  showFace("normal"); beep(800); delay(800);
  showFace("happy"); beep(1000); delay(800);
  display.clearDisplay();
  display.setTextSize(3); display.setTextColor(SSD1306_WHITE);
  display.setCursor(10,15); display.print("KUBO");
  display.setTextSize(1); display.setCursor(18,50);
  display.print("Jellyfish OS v1.0");
  display.display(); beep(1200); delay(2000);
  showFace("happy");
}

void showTime() {
  struct tm timeinfo;
  if(!getLocalTime(&timeinfo)) return;
  display.clearDisplay();
  display.setTextSize(2); display.setTextColor(SSD1306_WHITE);
  display.setCursor(15,10);
  display.printf("%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
  display.setTextSize(1); display.setCursor(20,40);
  display.printf("%02d / %02d / %d", timeinfo.tm_mday, timeinfo.tm_mon+1, timeinfo.tm_year+1900);
  display.display();
}

void checkReminder() {
  struct tm timeinfo;
  getLocalTime(&timeinfo);
  if(timeinfo.tm_hour == 18 && timeinfo.tm_min == 0 && timeinfo.tm_sec == 0) {
    showFace("happy");
    display.setCursor(0,50); display.print("Time to Study!");
    display.display();
    beep(1500); delay(500); beep(1500);
    delay(5000);
  }
}

void showMenu() {
  display.clearDisplay();
  display.setTextSize(1); display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0); display.print("== SETTINGS ==");
  display.setCursor(0,15); display.print("1. WiFi Configure");
  display.setCursor(0,25); display.print("2. Theme: " + theme);
  display.setCursor(0,35); display.print("3. Voice: " + voice);
  display.setCursor(0,45); display.print("4. Update / Reset");
  display.setCursor(0,55); display.print("5. Server IP: " + serverIP);
  display.display();
}

void handleTouch() {
  if(digitalRead(TOUCH_PIN)==HIGH) {
    unsigned long now = millis();
    if(now - lastTapTime > 800) tapCount = 0;
    tapCount++;
    lastTapTime = now;
    beep(1000); delay(200);
    while(digitalRead(TOUCH_PIN)==HIGH) delay(10);
  }
  if(tapCount>0 && (millis()-lastTapTime > 800)) {
    if(tapCount==1) { isAwake=!isAwake; if(isAwake) showFace("happy"); else showFace("sleep"); }
    else if(tapCount==2) { showMenu(); delay(2000); showFace("happy"); }
    else if(tapCount==3) { showTime(); delay(2000); showFace("happy"); }
    else if(tapCount==4) { showFace("happy"); }
    tapCount = 0;
  }
}

void setup() {
  pinMode(TOUCH_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  WiFi.begin(ssid, password);
  configTime(19800, 0, "pool.ntp.org");
  bootAnimation();
}
// SD Card - Mela add pannu
#include <SD.h>
#include <SPI.h>
#define SD_CS 5

void setupSD() {
  if(!SD.begin(SD_CS)) {
    display.clearDisplay();
    display.setCursor(0,20); display.print("SD Card Failed!");
    display.display(); delay(1000);
    return;
  }
  display.clearDisplay();
  display.setCursor(0,20); display.print("SD Card OK!");
  display.display(); delay(1000);
}

void loop() {
  handleTouch();
  checkReminder();
}
