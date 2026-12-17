#include "MotorDriver.h"
#include <Arduino.h>

void MotorDriver::begin() {
  pinMode(standByPin_, OUTPUT);
  pinMode(input1Pin_, OUTPUT);
  pinMode(input2Pin_, OUTPUT);

  digitalWrite(standByPin_, LOW);
  digitalWrite(input1Pin_, LOW);
  digitalWrite(input2Pin_, LOW);
}

void MotorDriver::driveForward(uint8_t pwm) {
  digitalWrite(input2Pin_, LOW);
  analogWrite(input1Pin_, pwm);
  digitalWrite(standByPin_, HIGH);
}

void MotorDriver::coast() {
  digitalWrite(input1Pin_, LOW);
  digitalWrite(input2Pin_, LOW);
}

void MotorDriver::brake() {
  digitalWrite(input1Pin_, HIGH);
  digitalWrite(input2Pin_, HIGH);
}