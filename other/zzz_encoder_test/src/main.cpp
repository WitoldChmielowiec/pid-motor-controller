#include <Arduino.h>

constexpr uint8_t ENCODER_A_PIN = 2;
constexpr uint8_t ENA_PIN = 10;
constexpr uint8_t IN1_PIN = 8;
constexpr uint8_t IN2_PIN = 9;


constexpr uint8_t TEST_PWM = 60;
constexpr double PULSES_PER_REV = 13.0 * 42.0;
constexpr unsigned long PRINT_PERIOD_MS = 100;

volatile unsigned long pulse_count = 0;

unsigned long previous_ms = 0;
unsigned long previous_count = 0;

void count_pulse();

void setup()
{
    Serial.begin(115200);

    pinMode(ENCODER_A_PIN, INPUT_PULLUP);
    pinMode(IN1_PIN, OUTPUT);
    pinMode(IN2_PIN, OUTPUT);

    // Direction: forward
    digitalWrite(IN1_PIN, HIGH);
    digitalWrite(IN2_PIN, LOW);

    attachInterrupt(digitalPinToInterrupt(ENCODER_A_PIN), count_pulse, RISING);

    analogWrite(ENA_PIN, TEST_PWM);
    previous_ms = millis();
}

void loop()
{
    unsigned long now = millis();

    if (now - previous_ms >= PRINT_PERIOD_MS)
    {

        noInterrupts();
        unsigned long count = pulse_count;
        interrupts();

        double dt_sec = static_cast<double>(now - previous_ms) / 1000.0;
        previous_ms = now;

        unsigned long new_pulses = count - previous_count;
        previous_count = count;

        double rpm = (new_pulses / PULSES_PER_REV) / dt_sec * 60.0;


        Serial.print(count);
        Serial.print(",");
        Serial.print(new_pulses);
        Serial.print(",");
        Serial.println(rpm);
    }
}

void count_pulse()
{
    pulse_count++;
}