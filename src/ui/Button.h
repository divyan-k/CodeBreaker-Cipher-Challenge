#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <string>

class Button {
private:
    sf::RectangleShape shape;
    sf::Text text;
    std::function<void()> callback;
    bool isHovered;
    bool isPressed;

public:
    Button(const sf::Vector2f& position, const sf::Vector2f& size, 
           const std::string& label, const sf::Font& font);
    
    void setCallback(std::function<void()> cb);
    void setPosition(const sf::Vector2f& pos);
    void setSize(const sf::Vector2f& size);
    void setText(const std::string& label);
    
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update(const sf::RenderWindow& window);
    void render(sf::RenderWindow& window);
    
    bool contains(const sf::Vector2f& point) const;
    sf::Vector2f getPosition() const;
    sf::Vector2f getSize() const;
};
