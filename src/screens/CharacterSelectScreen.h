#pragma once
#include "Screen.h"
#include "../ui/Button.h"
#include "../ui/TextBox.h"
#include "../characters/Character.h"
#include <memory>
#include <vector>

class Game;

class CharacterSelectScreen : public Screen {
private:
    Game* game;
    sf::Font font;
    sf::Text titleText;
    sf::Text instructionText;
    std::unique_ptr<TextBox> nameInput;
    std::vector<std::unique_ptr<Button>> characterButtons;
    std::unique_ptr<Button> continueButton;
    std::unique_ptr<Button> backButton;
    
    int selectedCharacterIndex;
    std::vector<sf::Vertex> backgroundGradient;
    
    // Character info displays
    std::vector<sf::RectangleShape> characterCards;
    std::vector<sf::Text> characterNames;
    std::vector<sf::Text> characterDescriptions;

public:
    CharacterSelectScreen(Game* gamePtr, const sf::Font& gameFont);
    
    void handleEvent(const sf::Event& event, sf::RenderWindow& window) override;
    void update(float deltaTime) override;
    void render(sf::RenderWindow& window) override;
    ScreenType getType() const override;

private:
    void setupUI();
    void createCharacterCards();
    void selectCharacter(int index);
    std::unique_ptr<Character> createCharacter(int index);
};
