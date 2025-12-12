#pragma once
#include <SFML/Graphics/Color.hpp>

namespace UITheme {
    // Background colors
    const sf::Color BACKGROUND_DARK = sf::Color(10, 14, 39);      // #0a0e27 - navy
    const sf::Color BACKGROUND_PURPLE = sf::Color(26, 0, 51);      // #1a0033 - deep purple
    
    // Text colors
    const sf::Color TEXT_PRIMARY = sf::Color(224, 224, 224);       // #e0e0e0 - light gray
    const sf::Color TEXT_CIPHER = sf::Color(0, 255, 159);          // #00ff9f - cyan-green
    const sf::Color TEXT_HIGHLIGHT = sf::Color(0, 255, 159);       // #00ff9f
    
    // Feedback colors
    const sf::Color ERROR_COLOR = sf::Color(255, 51, 102);         // #ff3366 - bright red
    const sf::Color SUCCESS_COLOR = sf::Color(0, 255, 159);        // #00ff9f - cyan-green
    
    // Button colors
    const sf::Color BUTTON_NORMAL = sf::Color(30, 41, 59);         // #1e293b
    const sf::Color BUTTON_HOVER = sf::Color(51, 65, 85);          // #334155
    const sf::Color BUTTON_PRESSED = sf::Color(15, 23, 42);        // #0f172a
    
    // UI element colors
    const sf::Color INPUT_BOX = sf::Color(20, 25, 45);             // Dark input background
    const sf::Color INPUT_BORDER = sf::Color(0, 255, 159, 100);    // Cyan border
    const sf::Color INPUT_BORDER_ACTIVE = sf::Color(0, 255, 159);  // Bright cyan when active
    
    // Lives/Hearts color
    const sf::Color LIVES_COLOR = sf::Color(255, 100, 100);        // #ff6464 - red
    
    // Font sizes
    const int FONT_SIZE_TITLE = 48;
    const int FONT_SIZE_HEADING = 32;
    const int FONT_SIZE_NORMAL = 20;
    const int FONT_SIZE_SMALL = 16;
    const int FONT_SIZE_CIPHER = 18;
    
    // Layout constants
    const float BUTTON_WIDTH = 200.0f;
    const float BUTTON_HEIGHT = 50.0f;
    const float MARGIN = 40.0f;
    const float SPACING = 20.0f;
}
