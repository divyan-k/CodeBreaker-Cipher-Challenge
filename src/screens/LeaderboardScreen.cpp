#include "LeaderboardScreen.h"
#include "../Game.h"
#include "../ui/UITheme.h"
#include <sstream>
#include <iomanip>

LeaderboardScreen::LeaderboardScreen(Game* gamePtr, const sf::Font& gameFont)
    : game(gamePtr), font(gameFont), titleText(font) {
    
    titleText.setString("LEADERBOARD");
    titleText.setCharacterSize(UITheme::FONT_SIZE_TITLE);
    titleText.setFillColor(UITheme::TEXT_CIPHER);
    
    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin(sf::Vector2f(titleBounds.size.x / 2.0f, titleBounds.size.y / 2.0f));
    titleText.setPosition(sf::Vector2f(640.0f, 60.0f));
    
    backButton = std::make_unique<Button>(
        sf::Vector2f(UITheme::MARGIN, 650.0f),
        sf::Vector2f(UITheme::BUTTON_WIDTH, UITheme::BUTTON_HEIGHT),
        "Back", font
    );
    backButton->setCallback([this]() {
        game->switchScreen(ScreenType::MAIN_MENU);
    });
    
    // Gradient background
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

void LeaderboardScreen::refreshLeaderboard() {
    entryTexts.clear();
    
    auto entries = game->getLeaderboard().getTopEntries(10);
    
    if (entries.empty()) {
        sf::Text noEntries(font);
        noEntries.setString("No scores yet. Be the first!");
        noEntries.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
        noEntries.setFillColor(UITheme::TEXT_PRIMARY);
        noEntries.setPosition(sf::Vector2f(400.0f, 300.0f));
        entryTexts.push_back(noEntries);
        return;
    }
    
    // Header
    sf::Text header(font);
    header.setString("Rank    Name              Character       Score    Levels");
    header.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
    header.setFillColor(UITheme::TEXT_CIPHER);
    header.setPosition(sf::Vector2f(100.0f, 150.0f));
    entryTexts.push_back(header);
    
    // Entries
    float yPos = 200.0f;
    for (size_t i = 0; i < entries.size(); i++) {
        const auto& entry = entries[i];
        
        std::ostringstream oss;
        oss << std::setw(2) << (i + 1) << ".     "
            << std::left << std::setw(16) << entry.playerName.substr(0, 15)
            << "  " << std::setw(14) << entry.characterName
            << "  " << std::setw(8) << entry.score
            << "  " << entry.levelsCompleted;
        
        sf::Text entryText(font);
        entryText.setString(oss.str());
        entryText.setCharacterSize(UITheme::FONT_SIZE_NORMAL);
        entryText.setFillColor(UITheme::TEXT_PRIMARY);
        entryText.setPosition(sf::Vector2f(100.0f, yPos));
        
        // Highlight top 3
        if (i == 0) entryText.setFillColor(sf::Color(255, 215, 0)); // Gold
        else if (i == 1) entryText.setFillColor(sf::Color(192, 192, 192)); // Silver
        else if (i == 2) entryText.setFillColor(sf::Color(205, 127, 50)); // Bronze
        
        entryTexts.push_back(entryText);
        yPos += 45.0f;
    }
}

void LeaderboardScreen::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    backButton->handleEvent(event, window);
}

void LeaderboardScreen::update(float deltaTime) {
    backButton->update(game->getWindow());
}

void LeaderboardScreen::render(sf::RenderWindow& window) {
    window.draw(backgroundGradient.data(), backgroundGradient.size(), sf::PrimitiveType(4));
    
    window.draw(titleText);
    
    for (auto& text : entryTexts) {
        window.draw(text);
    }
    
    backButton->render(window);
}

ScreenType LeaderboardScreen::getType() const {
    return ScreenType::LEADERBOARD;
}
