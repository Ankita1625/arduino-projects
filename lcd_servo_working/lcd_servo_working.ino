#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

// LCD (change to 0x3F if needed)
LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo myServo;
int servoPin = 12;

// 🔧 Simulated LCD status
bool lcdWorking = true;  // set false to simulate failure

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);
  myServo.attach(servoPin);
  myServo.write(90); // default position

  if (lcdWorking) {
    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("LCD Working");
    lcd.setCursor(0, 1);
    lcd.print("System OK");

    delay(2000);

    // Servo moves only if LCD works
    myServo.write(20);  // move servo
    delay(3000);
    myServo.write(90);  // return
  }
  else {
    // LCD not working → no servo action
    Serial.println("LCD Failed - Servo Disabled");
  }
}

void loop() {
  // nothing here
}