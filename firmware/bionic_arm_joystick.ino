// Recovered verbatim from the Appendix of docs/reports/BIONIC_ARM-REPORT.docx (Project Exhibition I).
// Note: This sketch uses PCA9685 channels 4-7; verify against your wiring before powering servos.

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// PCA9685 Servo Driver Setup
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();
#define SERVO_FREQ 50  // 50 Hz for servos

// Servo channel definitions (using pins 4, 5, 6, and 7)
#define SERVO1 4  // Servo 1 - Controlled by Joystick 1 Y-axis
#define SERVO2 5  // Servo 2 - Controlled by Joystick 1 X-axis
#define SERVO3 6  // Servo 3 - Controlled by Joystick 2 X-axis
#define SERVO4 7  // Servo 4 - Controlled by Joystick 2 Y-axis

// Servo min and max pulse lengths
#define SERVO_MIN 150  // Minimum pulse length
#define SERVO_MAX 600  // Maximum pulse length
#define JOYSTICK_DEADZONE 20  // Deadzone to stop minor movements

// Joystick Pins
#define JOYSTICK1_X A0  // Joystick 1 X-axis
#define JOYSTICK1_Y A1  // Joystick 1 Y-axis
#define JOYSTICK2_X A2  // Joystick 2 X-axis
#define JOYSTICK2_Y A3  // Joystick 2 Y-axis

void setup() {
  Wire.begin();
  pwm.begin();
  pwm.setPWMFreq(SERVO_FREQ);  // Set frequency to 50Hz for servos

  pinMode(JOYSTICK1_X, INPUT);
  pinMode(JOYSTICK1_Y, INPUT);
  pinMode(JOYSTICK2_X, INPUT);
  pinMode(JOYSTICK2_Y, INPUT);

  Serial.begin(9600);
}

void loop() {
  // Read each joystick value independently
  int joy1X = analogRead(JOYSTICK1_X) - 512;  // Joystick 1 X-axis (Servo 2)
  int joy1Y = analogRead(JOYSTICK1_Y) - 512;  // Joystick 1 Y-axis (Servo 1)
  int joy2X = analogRead(JOYSTICK2_X) - 512;  // Joystick 2 X-axis (Servo 3)
  int joy2Y = analogRead(JOYSTICK2_Y) - 512;  // Joystick 2 Y-axis (Servo 4)

  // Calculate servo positions independently
  int servo1Pos = calculateServoPosition(joy1Y, false);  // Servo 1 -> Joystick 1 Y-axis
  int servo2Pos = calculateServoPosition(joy1X, true);   // Servo 2 -> Joystick 1 X-axis
  int servo3Pos = calculateServoPosition(joy2X, false);  // Servo 3 -> Joystick 2 X-axis
  int servo4Pos = calculateServoPosition(joy2Y, false);  // Servo 4 -> Joystick 2 Y-axis

  // Write servo positions independently
  pwm.setPWM(SERVO1, 0, servo1Pos);
  pwm.setPWM(SERVO2, 0, servo2Pos);
  pwm.setPWM(SERVO3, 0, servo3Pos);
  pwm.setPWM(SERVO4, 0, servo4Pos);

  delay(20);  // Smooth movement
}

// Function to calculate servo position with reverse control and deadzone
int calculateServoPosition(int joystickValue, bool increaseReversePower) {
  if (abs(joystickValue) < JOYSTICK_DEADZONE) {
    return (SERVO_MIN + SERVO_MAX) / 2;  // Neutral position
  }

  if (joystickValue > 0) {
    // Forward mapping
    return map(joystickValue, 0, 512, (SERVO_MIN + SERVO_MAX) / 2, SERVO_MAX);
  } else {
    // Reverse mapping
    if (increaseReversePower) {
      // Increased reverse power for Servo 2
      return map(joystickValue, -512, 0, SERVO_MIN - 50, (SERVO_MIN + SERVO_MAX) / 2);
    } else {
      // Standard reverse power
      return map(joystickValue, -512, 0, SERVO_MIN, (SERVO_MIN + SERVO_MAX) / 2);
    }
  }
}
