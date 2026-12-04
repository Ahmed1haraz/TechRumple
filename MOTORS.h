#pragma once
#include <Arduino.h>

extern int M_IN1, M_IN2, M_IN3, M_IN4, M_PWM_A, M_PWM_B;

void setupMotors();
void setMotors(int leftSpeed, int rightSpeed);
void handleManual(char command);