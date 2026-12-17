#include <Arduino.h>
#include "MotorDriver.h"

constexpr uint8_t STBY_PIN = 4;
constexpr uint8_t AIN1_PIN = 5;
constexpr uint8_t AIN2_PIN = 6;

constexpr uint8_t START_PWM = 120;
constexpr uint8_t REDUCED_PWM = 64;
constexpr unsigned long PWM_REDUCTION_MS = 500UL;
constexpr unsigned long TEST_DURATION_MS = 5500UL;

enum class StopMode { Coast, Brake };

StopMode selectedStopMode = StopMode::Coast;
unsigned long motorStartedAt = 0;
bool testRunning = false;
bool pwmReduced = false;

MotorDriver motor(STBY_PIN, AIN1_PIN, AIN2_PIN);

void setup() {
  motor.begin();

  Serial.begin(115200);
  Serial.println("Nano ready: c = coast, b = brake");
}

void startMotorTest(StopMode stopMode) {
  selectedStopMode = stopMode;
  pwmReduced = false;

  motor.driveForward(START_PWM);

  motorStartedAt = millis();
  testRunning = true;

  Serial.print("Test started at PWM ");
  Serial.println(START_PWM);
}

void finishMotorTest() {
  if (selectedStopMode == StopMode::Brake) {
    motor.brake();
    Serial.println("Brake");
  } else {
    motor.coast();
    Serial.println("Coast");
  }

  testRunning = false;
}

void loop() {
  if (testRunning) {
    const unsigned long elapsedMs = millis() - motorStartedAt;

    if (elapsedMs >= TEST_DURATION_MS) {
      finishMotorTest();
    } else if (!pwmReduced && elapsedMs >= PWM_REDUCTION_MS) {
      motor.driveForward(REDUCED_PWM);
      pwmReduced = true;

      Serial.print("PWM reduced to ");
      Serial.println(REDUCED_PWM);
    }
  }

  if (Serial.available() > 0) {
    const int command = Serial.read();

    if (testRunning) {
      return;
    }

    if (command == 'c') {
      startMotorTest(StopMode::Coast);
    } else if (command == 'b') {
      startMotorTest(StopMode::Brake);
    }
  }
}