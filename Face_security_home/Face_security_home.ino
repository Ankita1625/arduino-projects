#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo myServo;

int servoPin = 12;

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  myServo.attach(servoPin);
  myServo.write(90); // locked position

  lcd.setCursor(0, 0);
  lcd.print("Face Security");
  lcd.setCursor(0, 1);
  lcd.print("System Ready");

  delay(2000);
  lcd.clear();
}

void loop() {

  if (Serial.available()) {
    char data = Serial.read();

    // ✅ MATCH FOUND
    if (data == '1') {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Access Granted");

      myServo.write(20);   // unlock door
      delay(5000);

      myServo.write(90);   // lock again
      lcd.clear();
      lcd.print("Door Locked");
      delay(1000);
    }

    // ❌ NO MATCH
    else if (data == '0') {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Access Denied");

      myServo.write(90);   // stay locked
      delay(2000);
    }
  }
}
