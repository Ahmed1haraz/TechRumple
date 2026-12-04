#include "IR.h"
#include "MOTORS.h"

// IR sensor speed variables
int NORM   = 150; // Normal speed
int GENTLE = 95;  // Inner wheel speed for soft curves
int SHARPS = 120; // Spin speed for sharp 90° and 45° corners
static bool onBar = false;
static int barCount = 0;

void resetLineState() 
{ onBar = false; barCount = 0; }

void setupIR() {
  pinMode(IR_0, INPUT);
  pinMode(IR_1, INPUT);
  pinMode(IR_2, INPUT);
  pinMode(IR_3, INPUT);
  pinMode(IR_4, INPUT);
}

void followLine() {
  bool s0 = digitalRead(IR_0); // Far Left
  bool s1 = digitalRead(IR_1); // Left
  bool s2 = digitalRead(IR_2); // Center
  bool s3 = digitalRead(IR_3); // Right
  bool s4 = digitalRead(IR_4); // Far Right

  //End Bar
  if (s0 && s1 && s2 && s3 && s4) {
    if (!onBar) { onBar = true; barCount++; }
    if (barCount >= 2) setMotors(0, 0);       // end bar reached
    else               setMotors(NORM, NORM); // roll over the start bar
    return;
  }
  onBar = false;
  //Sharp Left 90° corner or 45°
  if (s0) {
    setMotors(-SHARPS, SHARPS);
  }
  //Sharp Right 90° corner or 45°
  else if (s4) {
    setMotors(SHARPS, -SHARPS);
  }
  //Gentle Left Curve
  else if (s1 && !s2) {
    setMotors(GENTLE, NORM);
  }
  //Gentle Right Curve
  else if (s3 && !s2) {
    setMotors(NORM, GENTLE);
  }
  //Centered on Line
  else if (s2) {
    setMotors(NORM, NORM);
  }
  else if (!s0 && !s1 && !s2 && !s3 && !s4) 
  {
    setMotors(NORM, NORM); // No line detected
  }
}