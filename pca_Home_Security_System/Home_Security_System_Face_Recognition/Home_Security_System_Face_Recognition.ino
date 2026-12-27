#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_PWMServoDriver.h>

// LCD (I2C 0)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// PCA9685 (I2C 1)
TwoWire I2C_2 = TwoWire(1);
Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40, I2C_2);

// Servo config
#define SERVO_MIN 150
#define SERVO_MAX 600
int servoChannel = 0;

int angleToPulse(int angle) {
  return map(angle, 0, 180, SERVO_MIN, SERVO_MAX);
}

void setup() {
  Serial.begin(115200);

  // LCD I2C
  Wire.begin(21, 22);

  // PCA I2C
  I2C_2.begin(18, 19);

  // LCD
  lcd.init();
  lcd.backlight();
  lcd.print("System Ready");

  // PCA9685
  pca.begin();
  pca.setPWMFreq(50);

  // Lock position
  pca.setPWM(servoChannel, 0, angleToPulse(90));

  delay(2000);
  lcd.clear();
}

void loop() {

  if (Serial.available()) {
    char data = Serial.read();

    // FACE MATCH
    if (data == '1') {
      lcd.clear();
      lcd.print("Access Granted");

      // Unlock
      pca.setPWM(servoChannel, 0, angleToPulse(20));
      delay(5000);

      // Lock again
      pca.setPWM(servoChannel, 0, angleToPulse(90));
      lcd.clear();
      lcd.print("Door Locked");
      delay(1000);
    }

    // NO MATCH
    else if (data == '0') {
      lcd.clear();
      lcd.print("Access Denied");

      pca.setPWM(servoChannel, 0, angleToPulse(90));
      delay(2000);
    }
  }
}