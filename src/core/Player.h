#pragma once
#include <string>
#include <memory>
#include "Timer.h"

class Character;

class Player {
private:
    std::string name;
    std::unique_ptr<Character> character;
    int lives;
    int maxLives;
    int score;
    int currentLevelIndex;
    int hintsUsedThisLevel;
    Timer levelTimer;

public:
    Player();
    Player(const std::string& playerName, std::unique_ptr<Character> character);
    
    // Getters
    std::string getName() const;
    Character* getCharacter() const;
    int getLives() const;
    int getMaxLives() const;
    int getScore() const;
    int getCurrentLevelIndex() const;
    int getHintsUsedThisLevel() const;
    Timer& getTimer();
    
    // Setters
    void setName(const std::string& playerName);
    void setCharacter(std::unique_ptr<Character> character);
    
    // Game actions
    void loseLife();
    void addLife();
    void addScore(int points);
    void nextLevel();
    void resetHintsForLevel();
    void incrementHintsUsed();
    
    // Query
    bool isAlive() const;
    bool canUseHint() const;
};
