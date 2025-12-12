#pragma once
#include <string>

struct ScoreEntry {
    std::string playerName;
    std::string characterName;
    int score;
    int levelsCompleted;
    std::string timestamp;
    
    ScoreEntry() : score(0), levelsCompleted(0) {}
    
    ScoreEntry(const std::string& name, const std::string& character, 
               int s, int levels, const std::string& time)
        : playerName(name), characterName(character), score(s), 
          levelsCompleted(levels), timestamp(time) {}
    
    // Comparison for sorting (higher score = better)
    bool operator<(const ScoreEntry& other) const {
        return score > other.score; // Descending order
    }
};
