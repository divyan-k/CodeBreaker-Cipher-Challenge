#include "Leaderboard.h"
#include "../core/FileStorage.h"
#include <algorithm>
#include <sstream>
#include <chrono>
#include <iomanip>

Leaderboard::Leaderboard(const std::string& path) : filePath(path) {
    loadFromFile();
}

void Leaderboard::loadFromFile() {
    entries.clear();
    
    if (!FileStorage::fileExists(filePath)) {
        return;
    }
    
    auto lines = FileStorage::readLines(filePath);
    
    for (const auto& line : lines) {
        if (line.empty()) continue;
        
        std::istringstream iss(line);
        std::string name, character, scoreStr, levelsStr, timestamp;
        
        // Format: name,character,score,levels,timestamp
        if (std::getline(iss, name, ',') &&
            std::getline(iss, character, ',') &&
            std::getline(iss, scoreStr, ',') &&
            std::getline(iss, levelsStr, ',') &&
            std::getline(iss, timestamp)) {
            
            try {
                int score = std::stoi(scoreStr);
                int levels = std::stoi(levelsStr);
                entries.emplace_back(name, character, score, levels, timestamp);
            } catch (...) {
                // Skip malformed entries
            }
        }
    }
    
    sortEntries();
}

void Leaderboard::saveToFile() {
    std::vector<std::string> lines;
    
    for (const auto& entry : entries) {
        std::ostringstream oss;
        oss << entry.playerName << ","
            << entry.characterName << ","
            << entry.score << ","
            << entry.levelsCompleted << ","
            << entry.timestamp;
        lines.push_back(oss.str());
    }
    
    FileStorage::writeLines(filePath, lines);
}

void Leaderboard::addEntry(const ScoreEntry& entry) {
    ScoreEntry newEntry = entry;
    if (newEntry.timestamp.empty()) {
        newEntry.timestamp = getCurrentTimestamp();
    }
    
    entries.push_back(newEntry);
    sortEntries();
    saveToFile();
}

std::vector<ScoreEntry> Leaderboard::getTopEntries(size_t count) const {
    std::vector<ScoreEntry> result;
    size_t limit = std::min(count, entries.size());
    
    for (size_t i = 0; i < limit; i++) {
        result.push_back(entries[i]);
    }
    
    return result;
}

std::vector<ScoreEntry> Leaderboard::getAllEntries() const {
    return entries;
}

void Leaderboard::sortEntries() {
    std::sort(entries.begin(), entries.end());
}

std::string Leaderboard::getCurrentTimestamp() const {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M");
    return oss.str();
}
