#include "CharacterSelectScreen.h"
#include "../Game.h"
#include "../ui/UITheme.h"
#include "../characters/Analyst.h"
#include "../characters/Strategist.h"
#include "../characters/Speedrunner.h"
#include "../characters/Guardian.h"

CharacterSelectScreen::CharacterSelectScreen(Game* gamePtr, const sf::Font& gameFont)
    : game(gamePtr), font(gameFont), selectedCharacterIndex(-1),
      titleText(font), instructionText(font) {
    
    titleText.setString("Select Your Character");
    titleText.setCharacterSize(UITheme::FONT_SIZE_HEADING);
    titleText.setFillColor(UITheme::TEXT_PRIMARY);
    
    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin(sf::Vector2f(titleBounds.size.x / 2.0f, titleBounds.size.y / 2.0f));
    titleText.setPosition(sf::Vector2f(640.0f, 60.0f));
    
    instructionText.setString("Enter your name:");
    instructionText.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
    instructionText.setFillColor(UITheme::TEXT_PRIMARY);
    instructionText.setPosition(sf::Vector2f(UITheme::MARGIN, 120.0f));
    
    setupUI();
    createCharacterCards();
    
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

void CharacterSelectScreen::setupUI() {
    // Name input textbox
    nameInput = std::make_unique<TextBox>(
        sf::Vector2f(UITheme::MARGIN, 150.0f),
        sf::Vector2f(400.0f, 50.0f),
        "Enter your name...",
        font
    );
    
    // Continue button (disabled initially)
    continueButton = std::make_unique<Button>(
        sf::Vector2f(1280.0f - UITheme::MARGIN - UITheme::BUTTON_WIDTH, 650.0f),
        sf::Vector2f(UITheme::BUTTON_WIDTH, UITheme::BUTTON_HEIGHT),
        "Continue", font
    );
    continueButton->setCallback([this]() {
        std::string playerName = nameInput->getContent();
        if (!playerName.empty() && selectedCharacterIndex >= 0) {
            auto character = createCharacter(selectedCharacterIndex);
            game->startNewGame(playerName, std::move(character));
        }
    });
    
    // Back button
    backButton = std::make_unique<Button>(
        sf::Vector2f(UITheme::MARGIN, 650.0f),
        sf::Vector2f(UITheme::BUTTON_WIDTH, UITheme::BUTTON_HEIGHT),
        "Back", font
    );
    backButton->setCallback([this]() {
        game->switchScreen(ScreenType::MAIN_MENU);
    });
}

void CharacterSelectScreen::createCharacterCards() {
    const std::vector<std::string> names = {"Analyst", "Strategist", "Speedrunner", "Guardian"};
    const std::vector<std::string> descriptions = {
        "+1 extra hint per level",
        "Starts with 6 lives",
        "20% score bonus",
        "First wrong answer is free"
    };
    
    float cardWidth = 250.0f;
    float cardHeight = 180.0f;
    float spacing = 30.0f;
    float startX = (1280.0f - (cardWidth * 2 + spacing)) / 2.0f;
    float startY = 250.0f;
    
    characterCards.clear();
    characterNames.clear();
    characterDescriptions.clear();
    characterButtons.clear();
    
    for (int i = 0; i < 4; i++) {
        int row = i / 2;
        int col = i % 2;
        
        float x = startX + col * (cardWidth + spacing);
        float y = startY + row * (cardHeight + spacing);
        
        // Card background
        sf::RectangleShape card;
        card.setPosition(sf::Vector2f(x, y));
        card.setSize(sf::Vector2f(cardWidth, cardHeight));
        card.setFillColor(UITheme::BUTTON_NORMAL);
        card.setOutlineThickness(2.0f);
        card.setOutlineColor(UITheme::INPUT_BORDER);
        characterCards.push_back(card);
        
        // Character name
        sf::Text name(font);
        name.setString(names[i]);
        name.setCharacterSize(24);
        name.setFillColor(UITheme::TEXT_CIPHER);
        name.setPosition(sf::Vector2f(x + 20.0f, y + 20.0f));
        characterNames.push_back(name);
        
        // Description
        sf::Text desc(font);
        desc.setString(descriptions[i]);
        desc.setCharacterSize(16);
        desc.setFillColor(UITheme::TEXT_PRIMARY);
        desc.setPosition(sf::Vector2f(x + 20.0f, y + 60.0f));
        characterDescriptions.push_back(desc);
        
        // Select button for card
        auto button = std::make_unique<Button>(
            sf::Vector2f(x + (cardWidth - 120.0f) / 2.0f, y + cardHeight - 55.0f),
            sf::Vector2f(120.0f, 40.0f),
            "Select", font
        );
        int index = i;
        button->setCallback([this, index]() {
            selectCharacter(index);
        });
        characterButtons.push_back(std::move(button));
    }
}

void CharacterSelectScreen::selectCharacter(int index) {
    selectedCharacterIndex = index;
    
    // Update card outlines
    for (int i = 0; i < static_cast<int>(characterCards.size()); i++) {
        if (i == selectedCharacterIndex) {
            characterCards[i].setOutlineColor(UITheme::TEXT_CIPHER);
            characterCards[i].setOutlineThickness(3.0f);
        } else {
            characterCards[i].setOutlineColor(UITheme::INPUT_BORDER);
            characterCards[i].setOutlineThickness(2.0f);
        }
    }
}

std::unique_ptr<Character> CharacterSelectScreen::createCharacter(int index) {
    switch (index) {
        case 0: return std::make_unique<Analyst>();
        case 1: return std::make_unique<Strategist>();
        case 2: return std::make_unique<Speedrunner>();
        case 3: return std::make_unique<Guardian>();
        default: return std::make_unique<Analyst>();
    }
}

void CharacterSelectScreen::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    nameInput->handleEvent(event, window);
    continueButton->handleEvent(event, window);
    backButton->handleEvent(event, window);
    
    for (auto& button : characterButtons) {
        button->handleEvent(event, window);
    }
}

void CharacterSelectScreen::update(float deltaTime) {
    nameInput->update(deltaTime);
    continueButton->update(game->getWindow());
    backButton->update(game->getWindow());
    
    for (auto& button : characterButtons) {
        button->update(game->getWindow());
    }
}

void CharacterSelectScreen::render(sf::RenderWindow& window) {
    // Background
    window.draw(backgroundGradient.data(), backgroundGradient.size(), sf::PrimitiveType(4));
    
    // Title and instructions
    window.draw(titleText);
    window.draw(instructionText);
    
    // Name input
    nameInput->render(window);
    
    // Character cards
    for (size_t i = 0; i < characterCards.size(); i++) {
        window.draw(characterCards[i]);
        window.draw(characterNames[i]);
        window.draw(characterDescriptions[i]);
        characterButtons[i]->render(window);
    }
    
    // Buttons
    continueButton->render(window);
    backButton->render(window);
}

ScreenType CharacterSelectScreen::getType() const {
    return ScreenType::CHARACTER_SELECT;
}
