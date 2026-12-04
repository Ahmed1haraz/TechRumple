#include "MOTORS.h"

void setupMotors() {
  pinMode(M_IN1, OUTPUT);
  pinMode(M_IN2, OUTPUT);
  pinMode(M_PWM_A, OUTPUT);

  pinMode(M_IN3, OUTPUT);
  pinMode(M_IN4, OUTPUT);
  pinMode(M_PWM_B, OUTPUT);

  setMotors(0, 0);
}

void setMotors(int leftSpeed, int rightSpeed) {
  leftSpeed  = constrain(leftSpeed, -255, 255);
  rightSpeed = constrain(rightSpeed, -255, 255);

  // Left Motors
  digitalWrite(M_IN1, leftSpeed >= 0 ? HIGH : LOW);
  digitalWrite(M_IN2, leftSpeed >= 0 ? LOW  : HIGH);
  analogWrite(M_PWM_A, abs(leftSpeed));

  // Right Motors
  digitalWrite(M_IN3, rightSpeed >= 0 ? HIGH : LOW);
  digitalWrite(M_IN4, rightSpeed >= 0 ? LOW  : HIGH);
  analogWrite(M_PWM_B, abs(rightSpeed));
}