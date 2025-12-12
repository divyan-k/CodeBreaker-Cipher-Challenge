#pragma once
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>

class Timer {
private:
    sf::Clock clock;
    float elapsedTime;
    bool running;

public:
    Timer();
    
    void start();
    void stop();
    void reset();
    
    float getElapsedSeconds() const;
    bool isRunning() const;
};
