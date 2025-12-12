#pragma once
#include "Screen.h"
#include "../ui/Button.h"
#include <vector>
#include <memory>

class Game;

class GameOverScreen : public Screen {
private:
    Game* game;
    sf::Font font;
    
    sf::Text titleText;
    sf::Text playerNameText;
    sf::Text characterText;
    sf::Text scoreText;
    sf::Text levelsText;
    
    std::unique_ptr<Button> restartButton;
    std::unique_ptr<Button> leaderboardButton;
    std::unique_ptr<Button> mainMenuButton;
    
    std::vector<sf::Vertex> backgroundGradient;
    bool victory; // true if all levels completed, false if out of lives

public:
    GameOverScreen(Game* gamePtr, const sf::Font& gameFont);
    
    void handleEvent(const sf::Event& event, sf::RenderWindow& window) override;
    void update(float deltaTime) override;
    void render(sf::RenderWindow& window) override;
    ScreenType getType() const override;
    
    void setVictory(bool isVictory);
    void refreshData();
};
