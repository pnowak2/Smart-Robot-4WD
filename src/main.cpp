#include <Arduino.h>

constexpr uint8_t ENCODER_FL_PIN = 2;

volatile uint32_t pulseCount {0};
uint32_t previousPulseCount {0};

void onEncoderPulse() {
  pulseCount += 1;
}

void setup() {
  Serial.begin(115200);

  pinMode(ENCODER_FL_PIN, INPUT);

  attachInterrupt(
    digitalPinToInterrupt(ENCODER_FL_PIN),
    onEncoderPulse, 
    RISING
  );
}

void loop() {
  noInterrupts();
  uint32_t snapshot = pulseCount;
  interrupts();

  if(previousPulseCount != snapshot) {
    Serial.println(snapshot);
    previousPulseCount = snapshot;
  }
}