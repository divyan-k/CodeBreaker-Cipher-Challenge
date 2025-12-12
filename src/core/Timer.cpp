#include "Timer.h"

Timer::Timer() : elapsedTime(0.0f), running(false) {}

void Timer::start() {
    if (!running) {
        clock.restart();
        running = true;
    }
}

void Timer::stop() {
    if (running) {
        elapsedTime += clock.getElapsedTime().asSeconds();
        running = false;
    }
}

void Timer::reset() {
    elapsedTime = 0.0f;
    running = false;
    clock.restart();
}

float Timer::getElapsedSeconds() const {
    if (running) {
        return elapsedTime + clock.getElapsedTime().asSeconds();
    }
    return elapsedTime;
}

bool Timer::isRunning() const {
    return running;
}
