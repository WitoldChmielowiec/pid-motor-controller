#include <Arduino.h>

#include "Timer.hpp"

constexpr uint8_t ENCODER_A_PIN = 2;
constexpr uint8_t ENA_PIN = 10;
constexpr uint8_t IN1_PIN = 8;
constexpr uint8_t IN2_PIN = 9;

constexpr bool RANDOM_SETPOINT = false;
constexpr double FIXED_SETPOINT = 130;

constexpr double RPM_MIN = 50;
constexpr double RPM_MAX = 170;

constexpr double kp = 3;
constexpr double ki = 8;
constexpr double kd = 0.1;

constexpr unsigned long LOOP_PERIOD_MS = 50;
Timer loop_timer(LOOP_PERIOD_MS);
Timer setpoint_change_timer(1000);

constexpr double PULSES_PER_REV = 13.0 * 42.0 * 2;
volatile unsigned long pulse_count = 0;
unsigned long previous_count = 0;

double integral = 0;
double previous_err = 0;
double dt_sec = 0;
double output = 0;
unsigned long previous_ms = 0;

double setpoint;

double pid(double error);
double change_setpoint();
void count_pulse();

void setup()
{
    Serial.begin(115200);

    pinMode(ENCODER_A_PIN, INPUT_PULLUP);
    pinMode(IN1_PIN, OUTPUT);
    pinMode(IN2_PIN, OUTPUT);
    digitalWrite(IN1_PIN, HIGH);
    digitalWrite(IN2_PIN, LOW);

    attachInterrupt(digitalPinToInterrupt(ENCODER_A_PIN), count_pulse, CHANGE);

    analogWrite(ENA_PIN, 0);
    randomSeed(analogRead(A1));

    if (!RANDOM_SETPOINT)
    {
        setpoint = FIXED_SETPOINT;
    }
    else
    {
        setpoint = 100;
    }

    for (int i = 0; i < 50; i++)
    {
        Serial.print(setpoint);
        Serial.print(",");
        Serial.print(0);
        Serial.print(",");
        Serial.println(0);
        delay(10);
    }

    unsigned long now = millis();
    previous_ms = now;
    noInterrupts();
    previous_count = pulse_count;
    interrupts();
    loop_timer.start(now);
    setpoint_change_timer.start(now);
}

void loop()
{
    unsigned long now = millis();

    if (loop_timer.expired(now))
    {
        dt_sec = static_cast<double>(now - previous_ms) / 1000.00;
        previous_ms = now;

        noInterrupts();
        unsigned long count = pulse_count;
        interrupts();

        unsigned long new_pulses = count - previous_count;
        previous_count = count;
        double actual = (new_pulses / PULSES_PER_REV) / dt_sec * 60.0;

        double error = setpoint - actual;
        output = pid(error);

        int pwm = constrain((int)output, 0, 255);
        analogWrite(ENA_PIN, pwm);

        Serial.print(setpoint);
        Serial.print(",");
        Serial.print(actual);
        Serial.print(",");
        Serial.println(pwm);
    }

    if (RANDOM_SETPOINT && setpoint_change_timer.expired(now))
    {
        setpoint = change_setpoint();
        setpoint_change_timer.setInterval(random(3000, 7000));
    }
}

void count_pulse()
{
    pulse_count++;
}

double pid(double error)
{
    double derivative = (error - previous_err) / dt_sec;

    double unsat = kp * error + ki * (integral + error * dt_sec) + kd * derivative;
    bool saturated_high = unsat > 255 && error > 0;
    bool saturated_low = unsat < 0 && error < 0;

    if (!saturated_high && !saturated_low)
    {
        integral += error * dt_sec;
    }

    previous_err = error;

    return (kp * error) + (ki * integral) + (kd * derivative);
}

double change_setpoint()
{
    if (setpoint > (RPM_MAX + RPM_MIN) / 2)
    {
        return static_cast<double>(random(RPM_MIN, static_cast<long>(setpoint) - 20));
    }
    return static_cast<double>(random(static_cast<long>(setpoint) + 20, RPM_MAX));
}
