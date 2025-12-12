#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

enum class CipherType {
    CAESAR,
    VIGENERE,
    SUBSTITUTION,
    TRANSPOSITION
};

class CipherLevel {
protected:
    int levelNumber;
    std::string encryptedText;
    std::string solution;
    std::vector<std::string> hints;
    CipherType type;
    std::string description;

public:
    CipherLevel(int level, const std::string& encrypted, const std::string& sol,
                const std::vector<std::string>& h, CipherType t, const std::string& desc);
    
    virtual ~CipherLevel() = default;
    
    // Check if user's answer is correct (case-insensitive)
    virtual bool checkAnswer(const std::string& userInput) const;
    
    // Getters
    int getLevelNumber() const;
    std::string getEncryptedText() const;
    std::string getSolution() const;
    std::string getHint(int index) const;
    int getHintCount() const;
    CipherType getType() const;
    std::string getTypeString() const;
    std::string getDescription() const;
    
protected:
    // Helper to convert string to lowercase for comparison
    static std::string toLower(const std::string& str);
};
