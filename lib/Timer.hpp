#ifndef TIMER_TIMER_HPP
#define TIMER_TIMER_HPP

class Timer {
public:
    explicit Timer(unsigned long interval, bool recurring = true) : recurring_(recurring), interval_(interval) {}

    void start(unsigned long now);
    void stop();

    bool expired(unsigned long now);

    void setInterval(unsigned long interval) {interval_ = interval;}

    bool isRunning() const {return isOn_;}
    unsigned long getInterval() const {return interval_;}
    unsigned long elapsed(unsigned long now) const {return isOn_ ? now - previousMillis_ : 0;}




private:
    bool recurring_;
    bool isOn_{false};
    unsigned long interval_;
    unsigned long previousMillis_{0};
};

#endif //TIMER_TIMER_HPP