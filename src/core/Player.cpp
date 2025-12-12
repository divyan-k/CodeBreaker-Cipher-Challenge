#include "Player.h"
#include "../characters/Character.h"

Player::Player() 
    : name(""), character(nullptr), lives(5), maxLives(5), 
      score(0), currentLevelIndex(0), hintsUsedThisLevel(0) {}

Player::Player(const std::string& playerName, std::unique_ptr<Character> character)
    : name(playerName), character(std::move(character)), lives(5), maxLives(5),
      score(0), currentLevelIndex(0), hintsUsedThisLevel(0) {
    
    // Apply character ability at creation
    if (this->character) {
        this->character->applyAbility(*this);
    }
}

std::string Player::getName() const {
    return name;
}

Character* Player::getCharacter() const {
    return character.get();
}

int Player::getLives() const {
    return lives;
}

int Player::getMaxLives() const {
    return maxLives;
}

int Player::getScore() const {
    return score;
}

int Player::getCurrentLevelIndex() const {
    return currentLevelIndex;
}

int Player::getHintsUsedThisLevel() const {
    return hintsUsedThisLevel;
}

Timer& Player::getTimer() {
    return levelTimer;
}

void Player::setName(const std::string& playerName) {
    name = playerName;
}

void Player::setCharacter(std::unique_ptr<Character> character) {
    this->character = std::move(character);
    if (this->character) {
        this->character->applyAbility(*this);
    }
}

void Player::loseLife() {
    if (lives > 0) {
        lives--;
    }
}

void Player::addLife() {
    lives++;
    maxLives++;
}

void Player::addScore(int points) {
    score += points;
}

void Player::nextLevel() {
    currentLevelIndex++;
    resetHintsForLevel();
}

void Player::resetHintsForLevel() {
    hintsUsedThisLevel = 0;
}

void Player::incrementHintsUsed() {
    hintsUsedThisLevel++;
}

bool Player::isAlive() const {
    return lives > 0;
}

bool Player::canUseHint() const {
    return lives > 0; // Need at least 1 life to use hint (will cost 1 life)
}
