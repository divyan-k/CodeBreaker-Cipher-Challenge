#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class TextBox {
private:
    sf::RectangleShape shape;
    sf::Text text;
    sf::Text placeholderText;
    std::string content;
    std::string placeholder;
    bool isFocused;
    bool showCursor;
    float cursorBlinkTime;
    sf::RectangleShape cursor;

public:
    TextBox(const sf::Vector2f& position, const sf::Vector2f& size,
            const std::string& placeholderStr, const sf::Font& font);
    
    void setFocus(bool focused);
    bool getFocus() const;
    void setPosition(const sf::Vector2f& pos);
    std::string getContent() const;
    void clear();
    
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update(float deltaTime);
    void render(sf::RenderWindow& window);
    
    bool contains(const sf::Vector2f& point) const;
};
