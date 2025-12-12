#include "TextBox.h"
#include "UITheme.h"
#include <optional>

TextBox::TextBox(const sf::Vector2f& position, const sf::Vector2f& size,
                 const std::string& placeholderStr, const sf::Font& font)
    : placeholder(placeholderStr), isFocused(false), showCursor(true), cursorBlinkTime(0.0f),
      text(font), placeholderText(font) {
    
    shape.setPosition(position);
    shape.setSize(size);
    shape.setFillColor(UITheme::INPUT_BOX);
    shape.setOutlineThickness(2.0f);
    shape.setOutlineColor(UITheme::INPUT_BORDER);
    
    text.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
    text.setFillColor(UITheme::TEXT_PRIMARY);
    text.setPosition(sf::Vector2f(position.x + 10.0f, position.y + 10.0f));
    
    placeholderText.setString(placeholderStr);
    placeholderText.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
    placeholderText.setFillColor(sf::Color(150, 150, 150));
    placeholderText.setPosition(sf::Vector2f(position.x + 10.0f, position.y + 10.0f));
    
    cursor.setSize(sf::Vector2f(2.0f, 24.0f));
    cursor.setFillColor(UITheme::TEXT_CIPHER);
}

void TextBox::setFocus(bool focused) {
    isFocused = focused;
    if (focused) {
        shape.setOutlineColor(UITheme::INPUT_BORDER_ACTIVE);
    } else {
        shape.setOutlineColor(UITheme::INPUT_BORDER);
    }
}

bool TextBox::getFocus() const {
    return isFocused;
}

void TextBox::setPosition(const sf::Vector2f& pos) {
    shape.setPosition(pos);
    text.setPosition(sf::Vector2f(pos.x + 10.0f, pos.y + 10.0f));
    placeholderText.setPosition(sf::Vector2f(pos.x + 10.0f, pos.y + 10.0f));
}

std::string TextBox::getContent() const {
    return content;
}

void TextBox::clear() {
    content.clear();
    text.setString("");
}

void TextBox::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    if (event.is<sf::Event::MouseButtonPressed>()) {
        auto mousePos = sf::Mouse::getPosition(window);
        setFocus(contains(sf::Vector2f(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))));
    }
    
    if (isFocused && event.is<sf::Event::TextEntered>()) {
        const auto* textEntered = event.getIf<sf::Event::TextEntered>();
        if (textEntered) {
            char chr = static_cast<char>(textEntered->unicode);
            
            if (chr == '\b') { // Backspace
                if (!content.empty()) {
                    content.pop_back();
                    text.setString(content);
                }
            } else if (chr >= 32 && chr < 127) { // Printable characters
                content += chr;
                text.setString(content);
            }
        }
    }
}

void TextBox::update(float deltaTime) {
    if (isFocused) {
        cursorBlinkTime += deltaTime;
        if (cursorBlinkTime >= 0.5f) {
            showCursor = !showCursor;
            cursorBlinkTime = 0.0f;
        }
    }
    
    // Update cursor position
    sf::FloatRect textBounds = text.getGlobalBounds();
    sf::Vector2f pos = shape.getPosition();
    cursor.setPosition(sf::Vector2f(pos.x + 10.0f + textBounds.size.x + 2.0f, pos.y + 12.0f));
}

void TextBox::render(sf::RenderWindow& window) {
    window.draw(shape);
    
    if (content.empty()) {
        window.draw(placeholderText);
    } else {
        window.draw(text);
    }
    
    if (isFocused && showCursor) {
        window.draw(cursor);
    }
}

bool TextBox::contains(const sf::Vector2f& point) const {
    return shape.getGlobalBounds().contains(point);
}
