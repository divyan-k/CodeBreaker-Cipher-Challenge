#pragma once
#include "Screen.h"
#include "../ui/Button.h"
#include <memory>
#include <vector>

class Game; // Forward declaration

class MainMenuScreen : public Screen {
private:
    Game* game;
    sf::Font font;
    sf::Text titleText;
    std::vector<std::unique_ptr<Button>> buttons;
    
    // Gradient background effect
    std::vector<sf::Vertex> backgroundGradient;

public:
    MainMenuScreen(Game* gamePtr, const sf::Font& gameFont);
    
    void handleEvent(const sf::Event& event, sf::RenderWindow& window) override;
    void update(float deltaTime) override;
    void render(sf::RenderWindow& window) override;
    ScreenType getType() const override;

private:
    void setupButtons();
    void createGradientBackground(const sf::Vector2u& windowSize);
};
