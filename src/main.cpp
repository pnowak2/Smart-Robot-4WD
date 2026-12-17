#include <Arduino.h>

const int STBY_PIN = 4;
const int AIN1_PIN = 5;
const int AIN2_PIN= 6;

unsigned long motorStartedAt;
bool coastCommandSent = false;

void setup() {
  Serial.begin(115200);

  pinMode(STBY_PIN, OUTPUT);
  pinMode(AIN1_PIN, OUTPUT);
  pinMode(AIN2_PIN, OUTPUT);

  digitalWrite(AIN1_PIN, HIGH);
  digitalWrite(AIN2_PIN, LOW);

  digitalWrite(STBY_PIN, HIGH);

  motorStartedAt = millis();

  Serial.println("Nano ready");

}

void loop() {
  if(millis() - motorStartedAt >= 1000 && !coastCommandSent) {
    digitalWrite(AIN1_PIN, HIGH);
    digitalWrite(AIN2_PIN, HIGH);
    coastCommandSent = true;

    Serial.println("Brake");
  }
}