
#include "thingProperties.h"
#include <ESP32Servo.h>

// --------------------------------
// IoT BASED ANTENNA POSITIONING
// --------------------------------

// Servo motor objects
Servo horizontalServo;
Servo verticalServo;

// ESP32 GPIO pin configuration
const int HORIZONTAL_SERVO_PIN = 18;
const int VERTICAL_SERVO_PIN = 19;

// Initial servo positions
int horizontalPosition = 90;
int verticalPosition = 90;

// --------------------------------
// SETUP
// --------------------------------

void setup() {

  Serial.begin(115200);
  delay(1500);

  // Initialize Arduino IoT Cloud
  initProperties();

  ArduinoCloud.begin(ArduinoIoTPreferredConnection);

  // Configure servo frequency
  horizontalServo.setPeriodHertz(50);
  verticalServo.setPeriodHertz(50);

  // Attach servo motors
  horizontalServo.attach(
    HORIZONTAL_SERVO_PIN, 500, 2400
  );

  verticalServo.attach(
    VERTICAL_SERVO_PIN, 500, 2400
  );

  // Set initial position
  horizontalServo.write(horizontalPosition);
  verticalServo.write(verticalPosition);

  Serial.println("================================");
  Serial.println("IoT ANTENNA POSITIONING SYSTEM");
  Serial.println("System Initialized Successfully");
  Serial.println("================================");

}

// --------------------------------
// MAIN LOOP
// --------------------------------

void loop() {

  ArduinoCloud.update();

}

// --------------------------------
// HORIZONTAL SERVO CALLBACK
// --------------------------------

void onHorizontalAngleChange() {

  horizontalPosition = constrain(
    horizontalAngle, 0, 180
  );

  horizontalServo.write(horizontalPosition);

  Serial.print("Horizontal Position: ");
  Serial.println(horizontalPosition);

}

// --------------------------------
// VERTICAL SERVO CALLBACK
// --------------------------------

void onVerticalAngleChange() {

  verticalPosition = constrain(
    verticalAngle, 0, 180
  );

  verticalServo.write(verticalPosition);

  Serial.print("Vertical Position: ");
  Serial.println(verticalPosition);

}
