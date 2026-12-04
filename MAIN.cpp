#include <Arduino.h>
#include "IR.h"
#include "MOTORS.h"

//IR PIN DEFINITIONS
int IR_0 = 2, IR_1 = 3, IR_2 = 4, IR_3 = 5, IR_4 = 6;

//MOTORS pin definitions
int  M_PWM_A = 9 ,M_IN1 = 10, M_IN2 = 11, M_PWM_B = 12,M_IN3 = 13, M_IN4 = 14 ;



char currentMode = 's'; 
unsigned long lastCmdMs = 0;

void setup() {
  Serial1.begin(9600);
  setupIR();
  setupMotors();

}
void loop() {
  while (Serial1.available()) 
  {
    char c = Serial1.read();
    if (c == 'f' || c == 'm' || c == 's') 
    {
      currentMode = c;
      setMotors(0, 0);
      if (c == 'f') resetLineState();
    } 
    else if (currentMode == 'm') 
    {
      handleManual(c);          
      lastCmdMs = millis();
    }
  }

  if (currentMode == 'f')      followLine();
  else if (currentMode == 'm') { if (millis() - lastCmdMs > 400) setMotors(0, 0); }
  else                         setMotors(0, 0);
}

