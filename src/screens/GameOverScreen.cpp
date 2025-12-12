#include "GameOverScreen.h"
#include "../Game.h"
#include "../ui/UITheme.h"
#include <sstream>

GameOverScreen::GameOverScreen(Game* gamePtr, const sf::Font& gameFont)
    : game(gamePtr), font(gameFont), victory(false),
      titleText(font), playerNameText(font), characterText(font),
      scoreText(font), levelsText(font) {
    
    // Title
    titleText.setCharacterSize(UITheme::FONT_SIZE_TITLE);
    titleText.setPosition(sf::Vector2f(640.0f, 100.0f));
    
    // Stats
    playerNameText.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
    playerNameText.setFillColor(UITheme::TEXT_PRIMARY);
    playerNameText.setPosition(sf::Vector2f(400.0f, 250.0f));
    
    characterText.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
    characterText.setFillColor(UITheme::TEXT_PRIMARY);
    characterText.setPosition(sf::Vector2f(400.0f, 300.0f));
    
    scoreText.setCharacterSize(UITheme::FONT_SIZE_HEADING);
    scoreText.setFillColor(UITheme::TEXT_CIPHER);
    scoreText.setPosition(sf::Vector2f(400.0f, 350.0f));
    
    levelsText.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
    levelsText.setFillColor(UITheme::TEXT_PRIMARY);
    levelsText.setPosition(sf::Vector2f(400.0f, 420.0f));
    
    // Buttons
    float centerX = 640.0f;
    float startY = 500.0f;
    float spacing = 70.0f;
    
    restartButton = std::make_unique<Button>(
        sf::Vector2f(centerX - UITheme::BUTTON_WIDTH / 2.0f, startY),
        sf::Vector2f(UITheme::BUTTON_WIDTH, UITheme::BUTTON_HEIGHT),
        "Play Again", font
    );
    restartButton->setCallback([this]() {
        game->switchScreen(ScreenType::CHARACTER_SELECT);
    });
    
    leaderboardButton = std::make_unique<Button>(
        sf::Vector2f(centerX - UITheme::BUTTON_WIDTH / 2.0f, startY + spacing),
        sf::Vector2f(UITheme::BUTTON_WIDTH, UITheme::BUTTON_HEIGHT),
        "Leaderboard", font
    );
    leaderboardButton->setCallback([this]() {
        game->switchScreen(ScreenType::LEADERBOARD);
    });
    
    mainMenuButton = std::make_unique<Button>(
        sf::Vector2f(centerX - UITheme::BUTTON_WIDTH / 2.0f, startY + spacing * 2),
        sf::Vector2f(UITheme::BUTTON_WIDTH, UITheme::BUTTON_HEIGHT),
        "Main Menu", font
    );
    mainMenuButton->setCallback([this]() {
        game->switchScreen(ScreenType::MAIN_MENU);
    });
    
    // Gradient background
    std::vector<sf::Vertex> gradient(4);
    gradient[0].position = sf::Vector2f(0.0f, 0.0f);
    gradient[0].color = UITheme::BACKGROUND_DARK;
    gradient[1].position = sf::Vector2f(1280.0f, 0.0f);
    gradient[1].color = UITheme::BACKGROUND_DARK;
    gradient[2].position = sf::Vector2f(1280.0f, 720.0f);
    gradient[2].color = UITheme::BACKGROUND_PURPLE;
    gradient[3].position = sf::Vector2f(0.0f, 720.0f);
    gradient[3].color = UITheme::BACKGROUND_PURPLE;
    backgroundGradient = gradient;
}

void GameOverScreen::setVictory(bool isVictory) {
    victory = isVictory;
}

void GameOverScreen::refreshData() {
    auto player = game->getPlayer();
    if (!player) return;
    
    // Set title based on victory/defeat
    if (victory) {
        titleText.setString("VICTORY!");
        titleText.setFillColor(UITheme::SUCCESS_COLOR);
    } else {
        titleText.setString("GAME OVER");
        titleText.setFillColor(UITheme::ERROR_COLOR);
    }
    
    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin(sf::Vector2f(titleBounds.size.x / 2.0f, titleBounds.size.y / 2.0f));
    
    // Update stats
    playerNameText.setString("Player: " + player->getName());
    
    if (player->getCharacter()) {
        characterText.setString("Character: " + player->getCharacter()->getName());
    }
    
    std::ostringstream scoreOss;
    scoreOss << "Final Score: " << player->getScore();
    scoreText.setString(scoreOss.str());
    
    std::ostringstream levelsOss;
    levelsOss << "Levels Completed: " << (player->getCurrentLevelIndex());
    levelsText.setString(levelsOss.str());
}

void GameOverScreen::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    restartButton->handleEvent(event, window);
    leaderboardButton->handleEvent(event, window);
    mainMenuButton->handleEvent(event, window);
}

void GameOverScreen::update(float deltaTime) {
    restartButton->update(game->getWindow());
    leaderboardButton->update(game->getWindow());
    mainMenuButton->update(game->getWindow());
}

void GameOverScreen::render(sf::RenderWindow& window) {
    window.draw(backgroundGradient.data(), backgroundGradient.size(), sf::PrimitiveType(4));
    
    window.draw(titleText);
    window.draw(playerNameText);
    window.draw(characterText);
    window.draw(scoreText);
    window.draw(levelsText);
    
    restartButton->render(window);
    leaderboardButton->render(window);
    mainMenuButton->render(window);
}

ScreenType GameOverScreen::getType() const {
    return ScreenType::GAME_OVER;
}
