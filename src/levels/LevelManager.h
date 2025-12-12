#pragma once
#include "CipherLevel.h"
#include <memory>
#include <vector>

class LevelManager {
private:
    std::vector<std::unique_ptr<CipherLevel>> levels;
    int currentLevelIndex;

public:
    LevelManager();
    
    // Get current level
    CipherLevel* getCurrentLevel() const;
    
    // Advance to next level
    void nextLevel();
    
    // Query
    bool hasNextLevel() const;
    bool isLastLevel() const;
    int getCurrentLevelIndex() const;
    int getTotalLevels() const;
    
    // Reset to first level
    void reset();

private:
    // Create all levels
    void initializeLevels();
    
    // Helper functions to create specific cipher text
    static std::string caesarEncrypt(const std::string& text, int shift);
    static std::string vigenereEncrypt(const std::string& text, const std::string& key);
    static std::string substitutionEncrypt(const std::string& text, const std::string& alphabet);
    static std::string transpositionEncrypt(const std::string& text, int columns);
};
