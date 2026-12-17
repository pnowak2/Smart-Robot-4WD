#include <Arduino.h>

constexpr uint8_t ENCODER_FL_PIN = 2;

int  previousEncoderValue {LOW};
uint32_t pulseCount {0};

void setup() {
  Serial.begin(115200);

  pinMode(ENCODER_FL_PIN, INPUT);
  previousEncoderValue = digitalRead(ENCODER_FL_PIN);
}

void loop() {
  int currentEncoderValue = digitalRead(ENCODER_FL_PIN);

  if(previousEncoderValue == LOW && currentEncoderValue == HIGH) {
    pulseCount += 1;

    Serial.println(pulseCount);
  }

  previousEncoderValue = currentEncoderValue;
}