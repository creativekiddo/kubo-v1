#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// Boot Logo File - GitHub boot/ folder la irundhu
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

unsigned long lastTapTime = 0;
int tapCount = 0;

void beep(int f) { tone(BUZZER, f, 100); }

// ===== FACES =====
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
    display.setTextSize(1); display.setTextColor(SSD1306_WHITE);
    display.setCursor(100,5); display.print("Z");
  } else if(type=="sad") {
    display.drawBitmap(0,0, jellyfish_open, 128, 64, SSD1306_WHITE);
    display.fillRect(50,35,28,10, SSD1306_BLACK);
    display.drawArc(64,48,10,10,30,150, SSD1306_WHITE);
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

// ===== SETTINGS MENU =====
void showMenu() {
  display.clearDisplay();
  display.setTextSize(1); display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0); display.print("== SETTINGS ==");
  display.setCursor(0,15); display.print("1. WiFi Configure");
  display.setCursor(0,25); display.print("2. Theme: " + theme);
  display.setCursor(0,35); display.print("3. Voice: " + voice);
  display.setCursor(0,45); display.print("4. Update / Factory Reset");
  display.setCursor(0,55); display.print("5. Server IP: " + serverIP);
  display.display();
}

void showPreview() {
  display.clearDisplay();
  display.setTextSize(1); display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,10); display.print("KUBO Preview");
  display.setCursor(0,25); display.print("AI Mode: " + String(aiMode?"ON":"OFF"));
  display.setCursor(0,35); display.print("Voice: " + voice);
  display.setCursor(0,45); display.print("Theme: " + theme);
  display.display(); delay(2000);
  showFace("happy");
}

// ===== TOUCH HANDLING - 1,2,3,4 TAP =====
void handleTouch() {
  if(digitalRead(TOUCH_PIN)==HIGH) {
    unsigned long now = millis();
    if(now - lastTapTime > 800) { // New tap group
      tapCount = 0;
    }
    tapCount++;
    lastTapTime = now;
    beep(1000);
    delay(200); // Debounce
    while(digitalRead(TOUCH_PIN)==HIGH) { delay(10); }
  }

  // 800ms la tap mudinjiduchu na action
  if(tapCount>0 && (millis()-lastTapTime > 800)) {
    if(tapCount==1) { // WAKE UP
      isAwake = !isAwake;
      if(isAwake) { showFace("happy"); beep(1200); }
      else { showFace("sleep"); }
    }
    else if(tapCount==2) { // MENU
      showMenu(); beep(1000); delay(2000); showFace("happy");
    }
    else if(tapCount==3) { // OK
      display.clearDisplay();
      display.setTextSize(1); display.setCursor(0,20);
      display.print("OK Selected!");
      display.display(); beep(1200); delay(1000); showFace("happy");
    }
    else if(tapCount==4) { // PREVIEW
      showPreview();
    }
    tapCount = 0;
  }
}

void setup() {
  pinMode(TOUCH_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  bootAnimation();
}

void loop() {
  handleTouch();
  // Time / Reminder / AI Mode - Next Step la add pannuvom
}