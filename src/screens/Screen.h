#pragma once
#include <SFML/Graphics.hpp>

enum class ScreenType {
    MAIN_MENU,
    CHARACTER_SELECT,
    LEVEL,
    LEVEL_COMPLETE,
    GAME_OVER,
    LEADERBOARD
};

class Screen {
public:
    virtual ~Screen() = default;
    
    virtual void handleEvent(const sf::Event& event, sf::RenderWindow& window) = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render(sf::RenderWindow& window) = 0;
    
    virtual ScreenType getType() const = 0;
};
