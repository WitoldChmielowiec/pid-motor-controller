#include "Timer.hpp"

void Timer::start(unsigned long now) {
    isOn_ = true;
    previousMillis_ = now;
}

void Timer::stop() {
    isOn_ = false;
}

bool Timer::expired(unsigned long now) {
    if (!isOn_) {return false;}

    if (now - previousMillis_ >= interval_) {
        previousMillis_ += interval_;
        if (!recurring_) {isOn_ = false;}

        return true;
    }
    return false;
}
