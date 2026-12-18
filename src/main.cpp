#include <Arduino.h>

constexpr uint8_t ENCODER_PPR {20};
constexpr uint8_t ENCODER_FL_PIN = {2};
constexpr uint32_t SAMPLE_INTERVAL_MS {1000};

volatile uint32_t pulseCount {0};
uint32_t previousTime {0};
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
  uint32_t currentTime = millis();
  uint32_t elapsedTime = currentTime - previousTime;

  if(elapsedTime >= SAMPLE_INTERVAL_MS) {
    noInterrupts();
    uint32_t currentPulseCount = pulseCount;
    interrupts();

    uint32_t pulseDelta = currentPulseCount - previousPulseCount;
    float revolutions = static_cast<float>(pulseDelta) / ENCODER_PPR;

    // Serial.println(pulseDelta);
    Serial.println(revolutions);

    previousTime = currentTime;
    previousPulseCount = currentPulseCount;
  }
}