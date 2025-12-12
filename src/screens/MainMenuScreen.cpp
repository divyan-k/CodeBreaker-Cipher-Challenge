#include "MainMenuScreen.h"
#include "../Game.h"
#include "../ui/UITheme.h"

MainMenuScreen::MainMenuScreen(Game* gamePtr, const sf::Font& gameFont)
    : game(gamePtr), font(gameFont), titleText(font) {
    
    titleText.setString("CODEBREAKER");
    titleText.setCharacterSize(UITheme::FONT_SIZE_TITLE);
    titleText.setFillColor(UITheme::TEXT_CIPHER);
    
    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin(sf::Vector2f(titleBounds.size.x / 2.0f, titleBounds.size.y / 2.0f));
    titleText.setPosition(sf::Vector2f(640.0f, 150.0f));
    
    setupButtons();
    createGradientBackground(sf::Vector2u(1280, 720));
}

void MainMenuScreen::setupButtons() {
    buttons.clear();
    
    float centerX = 640.0f;
    float startY = 300.0f;
    float spacing = 70.0f;
    
    // Start Game button
    auto startButton = std::make_unique<Button>(
        sf::Vector2f(centerX - UITheme::BUTTON_WIDTH / 2.0f, startY),
        sf::Vector2f(UITheme::BUTTON_WIDTH, UITheme::BUTTON_HEIGHT),
        "Start Game", font
    );
    startButton->setCallback([this]() {
        game->switchScreen(ScreenType::CHARACTER_SELECT);
    });
    buttons.push_back(std::move(startButton));
    
    // Leaderboard button
    auto leaderboardButton = std::make_unique<Button>(
        sf::Vector2f(centerX - UITheme::BUTTON_WIDTH / 2.0f, startY + spacing),
        sf::Vector2f(UITheme::BUTTON_WIDTH, UITheme::BUTTON_HEIGHT),
        "Leaderboard", font
    );
    leaderboardButton->setCallback([this]() {
        game->switchScreen(ScreenType::LEADERBOARD);
    });
    buttons.push_back(std::move(leaderboardButton));
    
    // Exit button
    auto exitButton = std::make_unique<Button>(
        sf::Vector2f(centerX - UITheme::BUTTON_WIDTH / 2.0f, startY + spacing * 2),
        sf::Vector2f(UITheme::BUTTON_WIDTH, UITheme::BUTTON_HEIGHT),
        "Exit", font
    );
    exitButton->setCallback([this]() {
        game->quit();
    });
    buttons.push_back(std::move(exitButton));
}

void MainMenuScreen::createGradientBackground(const sf::Vector2u& windowSize) {
    backgroundGradient.clear();
    backgroundGradient.resize(4);
    
    // Top-left
    backgroundGradient[0].position = sf::Vector2f(0.0f, 0.0f);
    backgroundGradient[0].color = UITheme::BACKGROUND_DARK;
    
    // Top-right
    backgroundGradient[1].position = sf::Vector2f(static_cast<float>(windowSize.x), 0.0f);
    backgroundGradient[1].color = UITheme::BACKGROUND_DARK;
    
    // Bottom-right
    backgroundGradient[2].position = sf::Vector2f(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y));
    backgroundGradient[2].color = UITheme::BACKGROUND_PURPLE;
    
    // Bottom-left
    backgroundGradient[3].position = sf::Vector2f(0.0f, static_cast<float>(windowSize.y));
    backgroundGradient[3].color = UITheme::BACKGROUND_PURPLE;
}

void MainMenuScreen::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    for (auto& button : buttons) {
        button->handleEvent(event, window);
    }
}

void MainMenuScreen::update(float deltaTime) {
    for (auto& button : buttons) {
        button->update(game->getWindow());
    }
}

void MainMenuScreen::render(sf::RenderWindow& window) {
    // Draw gradient background
    window.draw(backgroundGradient.data(), backgroundGradient.size(), sf::PrimitiveType(4));
    
    // Draw title
    window.draw(titleText);
    
    // Draw buttons
    for (auto& button : buttons) {
        button->render(window);
    }
}

ScreenType MainMenuScreen::getType() const {
    return ScreenType::MAIN_MENU;
}
