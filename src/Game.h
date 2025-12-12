#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <map>
#include "core/Player.h"
#include "characters/Character.h"
#include "levels/LevelManager.h"
#include "leaderboard/Leaderboard.h"
#include "screens/Screen.h"

class Game {
private:
    sf::RenderWindow window;
    sf::Font font;
    sf::Clock deltaClock;
    
    std::unique_ptr<Player> player;
    LevelManager levelManager;
    Leaderboard leaderboard;
    
    std::map<ScreenType, std::unique_ptr<Screen>> screens;
    Screen* currentScreen;
    bool running;

public:
    Game();
    ~Game();
    
    void run();
    void quit();
    
    // Screen management
    void switchScreen(ScreenType type);
    Screen* getCurrentScreen() const;
    
    // Game state
    void startNewGame(const std::string& playerName, std::unique_ptr<Character> character);
    void onLevelComplete();
    void onGameOver();
    int calculateLevelScore();
    
    // Accessors
    sf::RenderWindow& getWindow();
    Player* getPlayer() const;
    CipherLevel* getCurrentLevel() const;
    Leaderboard& getLeaderboard();

private:
    void initializeScreens();
    void handleEvents();
    void update(float deltaTime);
    void render();
};
