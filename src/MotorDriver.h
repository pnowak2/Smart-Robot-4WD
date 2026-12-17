#pragma once
#include <stdint.h>

class MotorDriver {
  public:
    MotorDriver(uint8_t standByPin, uint8_t input1Pin, uint8_t input2Pin):
      standByPin_(standByPin), input1Pin_(input1Pin), input2Pin_(input2Pin) {}

    void begin();
    void driveForward(uint8_t pwm);
    void coast();
    void brake();

  private:
  const uint8_t standByPin_;
  const uint8_t input1Pin_;
  const uint8_t input2Pin_;
};