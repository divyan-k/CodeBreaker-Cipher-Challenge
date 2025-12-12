#pragma once
#include "ScoreEntry.h"
#include <vector>
#include <string>

class Leaderboard {
private:
    std::vector<ScoreEntry> entries;
    std::string filePath;

public:
    Leaderboard(const std::string& path = "data/leaderboard.txt");
    
    void loadFromFile();
    void saveToFile();
    void addEntry(const ScoreEntry& entry);
    std::vector<ScoreEntry> getTopEntries(size_t count) const;
    std::vector<ScoreEntry> getAllEntries() const;
    
private:
    void sortEntries();
    std::string getCurrentTimestamp() const;
};
