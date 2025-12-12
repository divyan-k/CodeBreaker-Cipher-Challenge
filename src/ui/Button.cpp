#include "Button.h"
#include "UITheme.h"
#include <optional>

Button::Button(const sf::Vector2f& position, const sf::Vector2f& size,
               const std::string& label, const sf::Font& font)
    : isHovered(false), isPressed(false), text(font) {
    
    shape.setPosition(position);
    shape.setSize(size);
    shape.setFillColor(UITheme::BUTTON_NORMAL);
    
    text.setString(label);
    text.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
    text.setFillColor(UITheme::TEXT_PRIMARY);
    
    // Center text in button
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(sf::Vector2f(textBounds.size.x / 2.0f, textBounds.size.y / 2.0f));
    text.setPosition(sf::Vector2f(position.x + size.x / 2.0f, position.y + size.y / 2.0f - 5.0f));
}

void Button::setCallback(std::function<void()> cb) {
    callback = cb;
}

void Button::setPosition(const sf::Vector2f& pos) {
    shape.setPosition(pos);
    sf::Vector2f size = shape.getSize();
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(sf::Vector2f(textBounds.size.x / 2.0f, textBounds.size.y / 2.0f));
    text.setPosition(sf::Vector2f(pos.x + size.x / 2.0f, pos.y + size.y / 2.0f - 5.0f));
}

void Button::setSize(const sf::Vector2f& size) {
    shape.setSize(size);
    sf::Vector2f pos = shape.getPosition();
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(sf::Vector2f(textBounds.size.x / 2.0f, textBounds.size.y / 2.0f));
    text.setPosition(sf::Vector2f(pos.x + size.x / 2.0f, pos.y + size.y / 2.0f - 5.0f));
}

void Button::setText(const std::string& label) {
    text.setString(label);
    sf::Vector2f pos = shape.getPosition();
    sf::Vector2f size = shape.getSize();
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(sf::Vector2f(textBounds.size.x / 2.0f, textBounds.size.y / 2.0f));
    text.setPosition(sf::Vector2f(pos.x + size.x / 2.0f, pos.y + size.y / 2.0f - 5.0f));
}

void Button::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    if (event.is<sf::Event::MouseButtonPressed>()) {
        auto mousePos = sf::Mouse::getPosition(window);
        if (contains(sf::Vector2f(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))) {
            isPressed = true;
        }
    }
    
    if (event.is<sf::Event::MouseButtonReleased>()) {
        auto mousePos = sf::Mouse::getPosition(window);
        if (isPressed && contains(sf::Vector2f(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)))) {
            if (callback) {
                callback();
            }
        }
        isPressed = false;
    }
}

void Button::update(const sf::RenderWindow& window) {
    auto mousePos = sf::Mouse::getPosition(window);
    isHovered = contains(sf::Vector2f(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)));
    
    if (isPressed) {
        shape.setFillColor(UITheme::BUTTON_PRESSED);
    } else if (isHovered) {
        shape.setFillColor(UITheme::BUTTON_HOVER);
    } else {
        shape.setFillColor(UITheme::BUTTON_NORMAL);
    }
}

void Button::render(sf::RenderWindow& window) {
    window.draw(shape);
    window.draw(text);
}

bool Button::contains(const sf::Vector2f& point) const {
    return shape.getGlobalBounds().contains(point);
}

sf::Vector2f Button::getPosition() const {
    return shape.getPosition();
}

sf::Vector2f Button::getSize() const {
    return shape.getSize();
}
