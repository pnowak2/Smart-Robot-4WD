#include <Arduino.h>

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