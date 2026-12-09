#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Servo armServo;

const int servoPin       = 9;
const int buzzerOkPin    = 12;
const int buzzerErrorPin = 11;
const int angleOK    = 180;
const int angleError = 90;

void playOkTone() {
  tone(buzzerOkPin, 1000, 120);
  delay(140);
  tone(buzzerOkPin, 1500, 180);
  delay(200);
  noTone(buzzerOkPin);
}

void playErrorTone() {
  for (int i = 0; i < 3; i++) {
    tone(buzzerErrorPin, 400, 160);
    delay(220);
  }
  noTone(buzzerErrorPin);
}

void showStatus(const char* title, const char* msg, int angle) {
  // 1. حدث الشاشة الأول
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(10, 5);
  display.println(title);
  display.setTextSize(1);
  display.setCursor(10, 35);
  display.println(msg);
  display.display();
  delay(50);

  // 2. بعدين حرك السيرفو وافصله عشان ميسحبش كهربا
  armServo.attach(servoPin);
  armServo.write(angle);
  delay(500); // استنى السيرفو يوصل
  armServo.detach(); // FIX: افصله عشان الشاشة متقطعش
}

void setup() {
  Serial.begin(9600);
  pinMode(buzzerOkPin, OUTPUT);
  pinMode(buzzerErrorPin, OUTPUT);
  digitalWrite(buzzerOkPin, LOW);
  digitalWrite(buzzerErrorPin, LOW);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    for (;;);
  }
  display.setRotation(2);
  display.clearDisplay();
  display.display();
  delay(100);
  showStatus("VIVAN", "Waiting C++...", angleError);
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'O' || cmd == 'o') {
      showStatus("OK", "Build Succeeded", angleOK);
      playOkTone();
    } else if (cmd == 'E' || cmd == 'e') {
      showStatus("ERROR", "Build Failed", angleError);
      playErrorTone();
    }
  }
}
