#pragma once
#include "Screen.h"
#include "../ui/Button.h"
#include "../ui/TextBox.h"
#include <memory>
#include <vector>

class Game;

class LevelScreen : public Screen {
private:
    Game* game;
    sf::Font font;
    
    // UI elements
    sf::Text levelNumberText;
    sf::Text cipherTypeText;
    sf::Text descriptionText;
    sf::Text encryptedText;
    sf::Text livesText;
    sf::Text scoreText;
    sf::Text timerText;
    sf::Text characterInfoText;
    sf::Text hintText;
    sf::Text feedbackText;
    
    std::unique_ptr<TextBox> answerInput;
    std::unique_ptr<Button> submitButton;
    std::unique_ptr<Button> hintButton;
    std::unique_ptr<Button> backButton;
    
    // Cipher text box
    sf::RectangleShape cipherBox;
    sf::RectangleShape hintBox;
    
    // Feedback animation
    bool showFeedback;
    float feedbackTimer;
    sf::Color feedbackColor;
    
    // Hint display
    bool showHint;
    int currentHintIndex;
    
    std::vector<sf::Vertex> backgroundGradient;

public:
    LevelScreen(Game* gamePtr, const sf::Font& gameFont);
    
    void handleEvent(const sf::Event& event, sf::RenderWindow& window) override;
    void update(float deltaTime) override;
    void render(sf::RenderWindow& window) override;
    ScreenType getType() const override;
    
    void refreshLevelData();

private:
    void setupUI();
    void onSubmitAnswer();
    void onRequestHint();
    void showFeedbackMessage(const std::string& message, const sf::Color& color);
    void updateLivesDisplay();
    void updateScoreDisplay();
    void updateTimerDisplay();
};
