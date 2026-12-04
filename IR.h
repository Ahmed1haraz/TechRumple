#pragma once
#include <Arduino.h>

// Tells IR.cpp that these pins exist in main.cpp
extern int IR_0, IR_1, IR_2, IR_3, IR_4;

// Tells main.cpp that these speeds and functions exist in IR.cpp
extern int NORM, GENTLE, SHARPS;

void setupIR();
void followLine();
void resetLineState();