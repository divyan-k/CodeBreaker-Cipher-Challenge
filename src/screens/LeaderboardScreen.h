#pragma once
#include "Screen.h"
#include "../ui/Button.h"
#include "../leaderboard/ScoreEntry.h"
#include <vector>
#include <memory>

class Game;

class LeaderboardScreen : public Screen {
private:
    Game* game;
    sf::Font font;
    
    sf::Text titleText;
    std::vector<sf::Text> entryTexts;
    std::unique_ptr<Button> backButton;
    
    std::vector<sf::Vertex> backgroundGradient;

public:
    LeaderboardScreen(Game* gamePtr, const sf::Font& gameFont);
    
    void handleEvent(const sf::Event& event, sf::RenderWindow& window) override;
    void update(float deltaTime) override;
    void render(sf::RenderWindow& window) override;
    ScreenType getType() const override;
    
    void refreshLeaderboard();
};
