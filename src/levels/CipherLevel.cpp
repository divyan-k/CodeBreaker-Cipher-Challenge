#include "CipherLevel.h"

CipherLevel::CipherLevel(int level, const std::string& encrypted, const std::string& sol,
                         const std::vector<std::string>& h, CipherType t, const std::string& desc)
    : levelNumber(level), encryptedText(encrypted), solution(sol), hints(h), type(t), description(desc) {}

bool CipherLevel::checkAnswer(const std::string& userInput) const {
    return toLower(userInput) == toLower(solution);
}

int CipherLevel::getLevelNumber() const {
    return levelNumber;
}

std::string CipherLevel::getEncryptedText() const {
    return encryptedText;
}

std::string CipherLevel::getSolution() const {
    return solution;
}

std::string CipherLevel::getHint(int index) const {
    if (index >= 0 && index < static_cast<int>(hints.size())) {
        return hints[index];
    }
    return "";
}

int CipherLevel::getHintCount() const {
    return static_cast<int>(hints.size());
}

CipherType CipherLevel::getType() const {
    return type;
}

std::string CipherLevel::getTypeString() const {
    switch (type) {
        case CipherType::CAESAR: return "Caesar Cipher";
        case CipherType::VIGENERE: return "Vigenere Cipher";
        case CipherType::SUBSTITUTION: return "Substitution Cipher";
        case CipherType::TRANSPOSITION: return "Transposition Cipher";
        default: return "Unknown";
    }
}

std::string CipherLevel::getDescription() const {
    return description;
}

std::string CipherLevel::toLower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}
