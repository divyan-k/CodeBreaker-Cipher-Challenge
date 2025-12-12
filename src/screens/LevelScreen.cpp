#include "LevelScreen.h"
#include "../Game.h"
#include "../ui/UITheme.h"
#include "../characters/Guardian.h"
#include <sstream>
#include <iomanip>

LevelScreen::LevelScreen(Game* gamePtr, const sf::Font& gameFont)
    : game(gamePtr), font(gameFont), showFeedback(false), feedbackTimer(0.0f),
      showHint(false), currentHintIndex(0),
      levelNumberText(font), cipherTypeText(font), descriptionText(font),
      encryptedText(font), livesText(font), scoreText(font), timerText(font),
      characterInfoText(font), hintText(font), feedbackText(font) {
    
    setupUI();
    
    // Create gradient background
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

void LevelScreen::setupUI() {
    // Level number
    levelNumberText.setCharacterSize(UITheme::FONT_SIZE_HEADING);
    levelNumberText.setFillColor(UITheme::TEXT_CIPHER);
    levelNumberText.setPosition(sf::Vector2f(UITheme::MARGIN, 30.0f));
    
    // Cipher type
    cipherTypeText.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
    cipherTypeText.setFillColor(UITheme::TEXT_PRIMARY);
    cipherTypeText.setPosition(sf::Vector2f(UITheme::MARGIN, 80.0f));
    
    // Description
    descriptionText.setCharacterSize(UITheme::FONT_SIZE_SMALL);
    descriptionText.setFillColor(UITheme::TEXT_PRIMARY);
    descriptionText.setPosition(sf::Vector2f(UITheme::MARGIN, 110.0f));
    
    // Cipher box
    cipherBox.setPosition(sf::Vector2f(UITheme::MARGIN, 150.0f));
    cipherBox.setSize(sf::Vector2f(1200.0f, 150.0f));
    cipherBox.setFillColor(sf::Color(15, 20, 35));
    cipherBox.setOutlineThickness(2.0f);
    cipherBox.setOutlineColor(UITheme::TEXT_CIPHER);
    
    // Encrypted text (monospace green)
    encryptedText.setCharacterSize(UITheme::FONT_SIZE_CIPHER);
    encryptedText.setFillColor(UITheme::TEXT_CIPHER);
    encryptedText.setPosition(sf::Vector2f(UITheme::MARGIN + 20.0f, 170.0f));
    
    // Hint box
    hintBox.setPosition(sf::Vector2f(UITheme::MARGIN, 320.0f));
    hintBox.setSize(sf::Vector2f(1200.0f, 80.0f));
    hintBox.setFillColor(sf::Color(20, 25, 40));
    hintBox.setOutlineThickness(2.0f);
    hintBox.setOutlineColor(sf::Color(100, 100, 150));
    
    // Hint text
    hintText.setCharacterSize(UITheme::FONT_SIZE_SMALL);
    hintText.setFillColor(sf::Color(200, 200, 255));
    hintText.setPosition(sf::Vector2f(UITheme::MARGIN + 20.0f, 335.0f));
    
    // Answer input
    answerInput = std::make_unique<TextBox>(
        sf::Vector2f(UITheme::MARGIN, 430.0f),
        sf::Vector2f(800.0f, 50.0f),
        "Your answer...",
        font
    );
    
    // Submit button
    submitButton = std::make_unique<Button>(
        sf::Vector2f(UITheme::MARGIN + 820.0f, 430.0f),
        sf::Vector2f(180.0f, 50.0f),
        "Submit", font
    );
    submitButton->setCallback([this]() { onSubmitAnswer(); });
    
    // Hint button
    hintButton = std::make_unique<Button>(
        sf::Vector2f(UITheme::MARGIN, 500.0f),
        sf::Vector2f(180.0f, 50.0f),
        "Use Hint (-1 Life)", font
    );
    hintButton->setCallback([this]() { onRequestHint(); });
    
    // Stats display
    livesText.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
    livesText.setFillColor(UITheme::LIVES_COLOR);
    livesText.setPosition(sf::Vector2f(UITheme::MARGIN, 580.0f));
    
    scoreText.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
    scoreText.setFillColor(UITheme::TEXT_PRIMARY);
    scoreText.setPosition(sf::Vector2f(UITheme::MARGIN+ 250.0f, 580.0f));
    
    timerText.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
    timerText.setFillColor(UITheme::TEXT_PRIMARY);
    timerText.setPosition(sf::Vector2f(UITheme::MARGIN + 500.0f, 580.0f));
    
    characterInfoText.setCharacterSize(UITheme::FONT_SIZE_SMALL);
    characterInfoText.setFillColor(UITheme::TEXT_HIGHLIGHT);
    characterInfoText.setPosition(sf::Vector2f(UITheme::MARGIN, 620.0f));
    
    // Feedback text
    feedbackText.setCharacterSize(36);
    feedbackText.setFillColor(UITheme::SUCCESS_COLOR);
    feedbackText.setPosition(sf::Vector2f(640.0f, 350.0f));
    
    // Back button
    backButton = std::make_unique<Button>(
        sf::Vector2f(1280.0f - UITheme::MARGIN - 140.0f, 650.0f),
        sf::Vector2f(140.0f, 50.0f),
        "Main Menu", font
    );
    backButton->setCallback([this]() {
        game->switchScreen(ScreenType::MAIN_MENU);
    });
}

void LevelScreen::refreshLevelData() {
    auto level = game->getCurrentLevel();
    auto player = game->getPlayer();
    
    if (!level || !player) return;
    
    // Update level info
    std::ostringstream oss;
    oss << "Level " << level->getLevelNumber();
    levelNumberText.setString(oss.str());
    
    cipherTypeText.setString(level->getTypeString());
    descriptionText.setString(level->getDescription());
    encryptedText.setString(level->getEncryptedText());
    
    // Update character info
    if (player->getCharacter()) {
        characterInfoText.setString(player->getCharacter()->getName() + ": " + 
                                    player->getCharacter()->getAbilityDescription());
    }
    
    // Clear previous state
    answerInput->clear();
    showHint = false;
    hintText.setString("");
    currentHintIndex = 0;
    showFeedback = false;
    
    // Reset Guardian immunity for new level
    if (auto* guardian = dynamic_cast<Guardian*>(player->getCharacter())) {
        guardian->resetImmunity();
    }
    
    // Update displays
    updateLivesDisplay();
    updateScoreDisplay();
    updateTimerDisplay();
    
    // Start timer
    player->getTimer().reset();
    player->getTimer().start();
}

void LevelScreen::onSubmitAnswer() {
    auto player = game->getPlayer();
    auto level = game->getCurrentLevel();
    
    if (!player || !level) return;
    
    std::string answer = answerInput->getContent();
    if (answer.empty()) return;
    
    if (level->checkAnswer(answer)) {
        // Correct answer!
        player->getTimer().stop();
        showFeedbackMessage("CORRECT!", UITheme::SUCCESS_COLOR);
        
        // Calculate score for this level
        int levelScore = game->calculateLevelScore();
        player->addScore(levelScore);
        
        // Transition to level complete screen
        game->onLevelComplete();
    } else {
        // Wrong answer
        bool shouldLoseLife = true;
        
        if (player->getCharacter()) {
            shouldLoseLife = player->getCharacter()->onWrongAnswer(*player);
        }
        
        if (shouldLoseLife) {
            player->loseLife();
            showFeedbackMessage("INCORRECT! -1 Life", UITheme::ERROR_COLOR);
        } else {
            showFeedbackMessage("INCORRECT! (Guardian Protected)", sf::Color::Yellow);
        }
        
        updateLivesDisplay();
        
        // Check game over
        if (!player->isAlive()) {
            game->onGameOver();
        }
    }
    
    answerInput->clear();
}

void LevelScreen::onRequestHint() {
    auto player = game->getPlayer();
    auto level = game->getCurrentLevel();
    
    if (!player || !level) return;
    
    if (!player->canUseHint()) {
        showFeedbackMessage("Not enough lives for hint!", UITheme::ERROR_COLOR);
        return;
    }
    
    int maxHints = level->getHintCount();
    if (player->getCharacter()) {
        maxHints += player->getCharacter()->getExtraHints();
    }
    
    if (currentHintIndex >= maxHints) {
        showFeedbackMessage("No more hints available!", UITheme::ERROR_COLOR);
        return;
    }
    
    // Use hint - costs 1 life
    player->loseLife();
    player->incrementHintsUsed();
    
    std::string hint = level->getHint(currentHintIndex);
    currentHintIndex++;
    
    hintText.setString("Hint: " + hint);
    showHint = true;
    
    updateLivesDisplay();
    
    // Check game over
    if (!player->isAlive()) {
        game->onGameOver();
    }
}

void LevelScreen::showFeedbackMessage(const std::string& message, const sf::Color& color) {
    feedbackText.setString(message);
    feedbackText.setFillColor(color);
    
    sf::FloatRect bounds = feedbackText.getLocalBounds();
    feedbackText.setOrigin(sf::Vector2f(bounds.size.x / 2.0f, bounds.size.y / 2.0f));
    feedbackText.setPosition(sf::Vector2f(640.0f, 250.0f));
    
    showFeedback = true;
    feedbackTimer = 0.0f;
}

void LevelScreen::updateLivesDisplay() {
    auto player = game->getPlayer();
    if (player) {
        std::ostringstream oss;
        oss << "Lives: " << player->getLives() << "/" << player->getMaxLives();
        livesText.setString(oss.str());
    }
}

void LevelScreen::updateScoreDisplay() {
    auto player = game->getPlayer();
    if (player) {
        std::ostringstream oss;
        oss << "Score: " << player->getScore();
        scoreText.setString(oss.str());
    }
}

void LevelScreen::updateTimerDisplay() {
    auto player = game->getPlayer();
    if (player) {
        float elapsed = player->getTimer().getElapsedSeconds();
        int minutes = static_cast<int>(elapsed) / 60;
        int seconds = static_cast<int>(elapsed) % 60;
        
        std::ostringstream oss;
        oss << "Time: " << std::setfill('0') << std::setw(2) << minutes 
            << ":" << std::setfill('0') << std::setw(2) << seconds;
        timerText.setString(oss.str());
    }
}

void LevelScreen::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    answerInput->handleEvent(event, window);
    submitButton->handleEvent(event, window);
    hintButton->handleEvent(event, window);
    backButton->handleEvent(event, window);
    
    // Enter key submits answer
    if (event.is<sf::Event::KeyPressed>()) {
        const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
        if (keyPressed && keyPressed->code == sf::Keyboard::Key::Enter) {
            onSubmitAnswer();
        }
    }
}

void LevelScreen::update(float deltaTime) {
    answerInput->update(deltaTime);
    submitButton->update(game->getWindow());
    hintButton->update(game->getWindow());
    backButton->update(game->getWindow());
    
    // Update timer display
    updateTimerDisplay();
    
    // Update feedback animation
    if (showFeedback) {
        feedbackTimer += deltaTime;
        if (feedbackTimer >= 2.0f) {
            showFeedback = false;
        }
    }
}

void LevelScreen::render(sf::RenderWindow& window) {
    // Background
    window.draw(backgroundGradient.data(), backgroundGradient.size(), sf::PrimitiveType(4));
    
    // Level info
    window.draw(levelNumberText);
    window.draw(cipherTypeText);
    window.draw(descriptionText);
    
    // Cipher box
    window.draw(cipherBox);
    window.draw(encryptedText);
    
    // Hint box (if hint is shown)
    if (showHint) {
        window.draw(hintBox);
        window.draw(hintText);
    }
    
    // Input and buttons
    answerInput->render(window);
    submitButton->render(window);
    hintButton->render(window);
    
    // Stats
    window.draw(livesText);
    window.draw(scoreText);
    window.draw(timerText);
    window.draw(characterInfoText);
    
    // Back button
    backButton->render(window);
    
    // Feedback (overlay)
    if (showFeedback) {
        window.draw(feedbackText);
    }
}

ScreenType LevelScreen::getType() const {
    return ScreenType::LEVEL;
}
