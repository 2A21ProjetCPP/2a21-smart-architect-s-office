#include <Servo.h>

Servo myServo;

void setup() {
  myServo.attach(11);
  myServo.write(90);
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {
    String id = Serial.readStringUntil('\n');

    id.trim();

    if (id.length() > 0) {
      myServo.write(180);
      delay(2000);
      myServo.write(90);
    }
  }
}
