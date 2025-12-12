#include "Game.h"
#include "ui/UITheme.h"
#include "screens/MainMenuScreen.h"
#include "screens/CharacterSelectScreen.h"
#include "screens/LevelScreen.h"
#include "screens/GameOverScreen.h"
#include "screens/LeaderboardScreen.h"
#include "leaderboard/ScoreEntry.h"
#include <optional>
#include <algorithm>

Game::Game() 
    : window(sf::VideoMode({1280u, 720u}), "CodeBreaker"),
      leaderboard("data/leaderboard.txt"),
      currentScreen(nullptr),
      running(true) {
    
    window.setFramerateLimit(60);
    
    // Load font (using default system font for now - you can load a custom one)
    if (!font.openFromFile("C:/Windows/Fonts/consola.ttf")) {
        // Fallback to arial if consolas not found
        font.openFromFile("C:/Windows/Fonts/arial.ttf");
    }
    
    initializeScreens();
    switchScreen(ScreenType::MAIN_MENU);
}

Game::~Game() = default;

void Game::run() {
    deltaClock.restart();
    
    while (running && window.isOpen()) {
        float deltaTime = deltaClock.restart().asSeconds();
        
        handleEvents();
        update(deltaTime);
        render();
    }
}

void Game::quit() {
    running = false;
    window.close();
}

void Game::switchScreen(ScreenType type) {
    auto it = screens.find(type);
    if (it != screens.end()) {
        currentScreen = it->second.get();
        
        // Refresh screen data when switching
        switch (type) {
            case ScreenType::LEVEL:
                if (auto* levelScreen = dynamic_cast<LevelScreen*>(currentScreen)) {
                    levelScreen->refreshLevelData();
                }
                break;
            case ScreenType::GAME_OVER:
                if (auto* gameOverScreen = dynamic_cast<GameOverScreen*>(currentScreen)) {
                    gameOverScreen->refreshData();
                }
                break;
            case ScreenType::LEADERBOARD:
                if (auto* leaderboardScreen = dynamic_cast<LeaderboardScreen*>(currentScreen)) {
                    leaderboardScreen->refreshLeaderboard();
                }
                break;
            default:
                break;
        }
    }
}

Screen* Game::getCurrentScreen() const {
    return currentScreen;
}

void Game::startNewGame(const std::string& playerName, std::unique_ptr<Character> character) {
    player = std::make_unique<Player>(playerName, std::move(character));
    levelManager.reset();
    
    switchScreen(ScreenType::LEVEL);
}

void Game::onLevelComplete() {
    player->nextLevel();
    
    if (levelManager.hasNextLevel()) {
        levelManager.nextLevel();
        switchScreen(ScreenType::LEVEL);
    } else {
        // All levels completed - victory!
        if (auto* gameOverScreen = dynamic_cast<GameOverScreen*>(screens[ScreenType::GAME_OVER].get())) {
            gameOverScreen->setVictory(true);
        }
        
        // Add to leaderboard
        if (player && player->getCharacter()) {
            ScoreEntry entry(
                player->getName(),
                player->getCharacter()->getName(),
                player->getScore(),
                player->getCurrentLevelIndex(),
                ""
            );
            leaderboard.addEntry(entry);
        }
        
        switchScreen(ScreenType::GAME_OVER);
    }
}

void Game::onGameOver() {
    // Out of lives - game over
    if (auto* gameOverScreen = dynamic_cast<GameOverScreen*>(screens[ScreenType::GAME_OVER].get())) {
        gameOverScreen->setVictory(false);
    }
    
    // Add to leaderboard
    if (player && player->getCharacter()) {
        ScoreEntry entry(
            player->getName(),
            player->getCharacter()->getName(),
            player->getScore(),
            player->getCurrentLevelIndex(),
            ""
        );
        leaderboard.addEntry(entry);
    }
    
    switchScreen(ScreenType::GAME_OVER);
}

int Game::calculateLevelScore() {
    if (!player || !player->getCharacter()) return 0;
    
    auto level = getCurrentLevel();
    if (!level) return 0;
    
    int baseScore = 100 * level->getLevelNumber();
    
    // Penalties
    int hintPenalty = player->getHintsUsedThisLevel() * 50;
    int liveLostPenalty = (player->getMaxLives() - player->getLives()) * 30;
    
    // Time bonus (if under 2 minutes)
    float timeSeconds = player->getTimer().getElapsedSeconds();
    int timeBonus = 0;
    if (timeSeconds < 120.0f) {
        timeBonus = static_cast<int>((120.0f - timeSeconds) * 2);
    }
    
    // Character multiplier
    float characterMultiplier = player->getCharacter()->getScoreMultiplier();
    
    int totalScore = static_cast<int>((baseScore - hintPenalty + timeBonus) * characterMultiplier);
    return std::max(0, totalScore);
}

sf::RenderWindow& Game::getWindow() {
    return window;
}

Player* Game::getPlayer() const {
    return player.get();
}

CipherLevel* Game::getCurrentLevel() const {
    return levelManager.getCurrentLevel();
}

Leaderboard& Game::getLeaderboard() {
    return leaderboard;
}

void Game::initializeScreens() {
    screens[ScreenType::MAIN_MENU] = std::make_unique<MainMenuScreen>(this, font);
    screens[ScreenType::CHARACTER_SELECT] = std::make_unique<CharacterSelectScreen>(this, font);
    screens[ScreenType::LEVEL] = std::make_unique<LevelScreen>(this, font);
    screens[ScreenType::GAME_OVER] = std::make_unique<GameOverScreen>(this, font);
    screens[ScreenType::LEADERBOARD] = std::make_unique<LeaderboardScreen>(this, font);
}

void Game::handleEvents() {
    while (auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        
        if (currentScreen) {
            currentScreen->handleEvent(*event, window);
        }
    }
}

void Game::update(float deltaTime) {
    if (currentScreen) {
        currentScreen->update(deltaTime);
    }
}

void Game::render() {
    window.clear(UITheme::BACKGROUND_DARK);
    
    if (currentScreen) {
        currentScreen->render(window);
    }
    
    window.display();
}
