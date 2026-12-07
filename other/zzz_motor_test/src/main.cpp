#include <Arduino.h>

constexpr uint8_t IN1 = 8;
constexpr uint8_t IN2 = 9;
constexpr uint8_t ENA = 10;

constexpr uint8_t TEST_SPEED = 150;

void setup() {
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(ENA, OUTPUT);
    Serial.begin(9600);
}

void motorForward() {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, TEST_SPEED);
}

void motorReverse() {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    analogWrite(ENA, TEST_SPEED);
}

void motorStop() {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, 0);
}

void loop() {
    Serial.println("W przód");
    motorForward();
    delay(2000);

    Serial.println("Stop");
    motorStop();
    delay(1000);

    Serial.println("W tył");
    motorReverse();
    delay(2000);

    Serial.println("stop");
    motorStop();
    delay(1000);
}