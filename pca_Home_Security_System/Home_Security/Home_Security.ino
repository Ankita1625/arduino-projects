#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_PWMServoDriver.h>

// Default I2C for LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Second I2C for PCA9685
TwoWire I2C_2 = TwoWire(1);
Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40, I2C_2);

// Servo settings
#define SERVO_MIN 150
#define SERVO_MAX 600

int servoChannel = 0;

int angleToPulse(int angle) {
  return map(angle, 0, 180, SERVO_MIN, SERVO_MAX);
}

void setup() {
  Serial.begin(115200);

  // I2C Bus 0 (LCD)
  Wire.begin(21, 22);

  // I2C Bus 1 (PCA9685)
  I2C_2.begin(18, 19);

  // LCD init
  lcd.init();
  lcd.backlight();

  // PCA9685 init
  pca.begin();
  pca.setPWMFreq(50);

  // Initial locked position
  pca.setPWM(servoChannel, 0, angleToPulse(90));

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

    if (data == '1') {
      lcd.clear();
      lcd.print("Access Granted");

      pca.setPWM(servoChannel, 0, angleToPulse(20));
      delay(5000);

      pca.setPWM(servoChannel, 0, angleToPulse(90));

      lcd.clear();
      lcd.print("Door Locked");
      delay(1000);
    }

    else if (data == '0') {
      lcd.clear();
      lcd.print("Access Denied");

      pca.setPWM(servoChannel, 0, angleToPulse(90));
      delay(2000);
    }
  }
}
