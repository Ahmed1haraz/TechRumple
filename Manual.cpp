#include "MOTORS.h"

void handleManual(char command) {
  if (command == 'F')      setMotors(200, 200);
  else if (command == 'B') setMotors(-200, -200);
  else if (command == 'l') setMotors(0, 150);
  else if (command == 'L') setMotors(-150, 150);
  else if (command == 'r') setMotors(150, 0);
  else if (command == 'R') setMotors(150, -150);
  else if (command == 'S') setMotors(0, 0);
}