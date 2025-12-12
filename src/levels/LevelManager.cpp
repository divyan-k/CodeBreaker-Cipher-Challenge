#include "LevelManager.h"
#include <algorithm>

LevelManager::LevelManager() : currentLevelIndex(0) {
    initializeLevels();
}

CipherLevel* LevelManager::getCurrentLevel() const {
    if (currentLevelIndex >= 0 && currentLevelIndex < static_cast<int>(levels.size())) {
        return levels[currentLevelIndex].get();
    }
    return nullptr;
}

void LevelManager::nextLevel() {
    if (hasNextLevel()) {
        currentLevelIndex++;
    }
}

bool LevelManager::hasNextLevel() const {
    return currentLevelIndex < static_cast<int>(levels.size()) - 1;
}

bool LevelManager::isLastLevel() const {
    return currentLevelIndex == static_cast<int>(levels.size()) - 1;
}

int LevelManager::getCurrentLevelIndex() const {
    return currentLevelIndex;
}

int LevelManager::getTotalLevels() const {
    return static_cast<int>(levels.size());
}

void LevelManager::reset() {
    currentLevelIndex = 0;
}

void LevelManager::initializeLevels() {
    levels.clear();
    
    // LEVEL 1: Caesar Cipher (shift 3)
    std::string plaintext1 = "WELCOME TO CODEBREAKER";
    std::string encrypted1 = caesarEncrypt(plaintext1, 3);
    levels.push_back(std::make_unique<CipherLevel>(
        1, encrypted1, plaintext1,
        std::vector<std::string>{"Each letter is shifted by the same amount", "Try shifting back by 3 positions", "A becomes D, B becomes E..."},
        CipherType::CAESAR,
        "A simple shift cipher used by Julius Caesar. Crack the code!"
    ));
    
    // LEVEL 2: Caesar Cipher (shift 7)
    std::string plaintext2 = "THE QUICK BROWN FOX";
    std::string encrypted2 = caesarEncrypt(plaintext2, 7);
    levels.push_back(std::make_unique<CipherLevel>(
        2, encrypted2, plaintext2,
        std::vector<std::string>{"Another shift cipher, but different amount", "The shift is 7 positions forward"},
        CipherType::CAESAR,
        "Another message encrypted with a Caesar shift."
    ));
    
    // LEVEL 3: Caesar Cipher (ROT13 - shift 13)
    std::string plaintext3 = "CRYPTOGRAPHY IS FUN";
    std::string encrypted3 = caesarEncrypt(plaintext3, 13);
    levels.push_back(std::make_unique<CipherLevel>(
        3, encrypted3, plaintext3,
        std::vector<std::string>{"This is ROT13 - a special Caesar cipher", "Shift by 13 positions"},
        CipherType::CAESAR,
        "ROT13 - a popular variant of the Caesar cipher."
    ));
    
    // LEVEL 4: Substitution Cipher
    std::string alphabet4 = "QWERTYUIOPASDFGHJKLZXCVBNM"; // Custom alphabet mapping
    std::string plaintext4 = "BREAK THE CODE";
    std::string encrypted4 = substitutionEncrypt(plaintext4, alphabet4);
    levels.push_back(std::make_unique<CipherLevel>(
        4, encrypted4, plaintext4,
        std::vector<std::string>{"Each letter maps to a different letter", "Look for common patterns like THE or AND", "E is often the most common letter"},
        CipherType::SUBSTITUTION,
        "A monoalphabetic substitution cipher. Frequency analysis may help."
    ));
    
    // LEVEL 5: Substitution Cipher
    std::string alphabet5 = "ZYXWVUTSRQPONMLKJIHGFEDCBA"; // Reverse alphabet
    std::string plaintext5 = "HACK THE PLANET";
    std::string encrypted5 = substitutionEncrypt(plaintext5, alphabet5);
    levels.push_back(std::make_unique<CipherLevel>(
        5, encrypted5, plaintext5,
        std::vector<std::string>{"This uses reverse alphabet mapping", "A becomes Z, B becomes Y..."},
        CipherType::SUBSTITUTION,
        "The Atbash cipher - A maps to Z, B to Y, and so on."
    ));
    
    // LEVEL 6: Vigenere Cipher (key: "KEY")
    std::string plaintext6 = "SECURITY THROUGH OBSCURITY";
    std::string encrypted6 = vigenereEncrypt(plaintext6, "KEY");
    levels.push_back(std::make_unique<CipherLevel>(
        6, encrypted6, plaintext6,
        std::vector<std::string>{"This uses a repeating keyword to shift letters", "The keyword is: KEY", "First letter shifted by K (10), second by E (4), third by Y (24)"},
        CipherType::VIGENERE,
        "Vigenère cipher - multiple Caesar shifts using a keyword."
    ));
    
    // LEVEL 7: Vigenere Cipher (key: "CIPHER")
    std::string plaintext7 = "INFORMATION IS POWER";
    std::string encrypted7 = vigenereEncrypt(plaintext7, "CIPHER");
    levels.push_back(std::make_unique<CipherLevel>(
        7, encrypted7, plaintext7,
        std::vector<std::string>{"Another Vigenere cipher with a longer keyword", "The key is: CIPHER"},
        CipherType::VIGENERE,
        "A more complex Vigenère with a longer keyword."
    ));
    
    // LEVEL 8: Transposition Cipher (3 columns)
    std::string plaintext8 = "DEFEND THE EAST WALL";
    std::string encrypted8 = transpositionEncrypt(plaintext8, 3);
    levels.push_back(std::make_unique<CipherLevel>(
        8, encrypted8, plaintext8,
        std::vector<std::string>{"Letters are rearranged, not substituted", "Try arranging in 3 columns", "Read column by column from top to bottom"},
        CipherType::TRANSPOSITION,
        "Columnar transposition - the letters are scrambled!"
    ));
    
    // LEVEL 9: Transposition Cipher (4 columns)
    std::string plaintext9 = "ATTACK AT DAWN";
    std::string encrypted9 = transpositionEncrypt(plaintext9, 4);
    levels.push_back(std::make_unique<CipherLevel>(
        9, encrypted9, plaintext9,
        std::vector<std::string>{"Transposition with 4 columns", "Arrange letters in a 4-column grid"},
        CipherType::TRANSPOSITION,
        "Another transposition cipher with more columns."
    ));
    
    // LEVEL 10: Substitution Cipher (harder)
    std::string alphabet10 = "MNBVCXZASDFGHJKLPOIUYTREWQ";
    std::string plaintext10 = "KNOWLEDGE IS THE KEY TO SUCCESS";
    std::string encrypted10 = substitutionEncrypt(plaintext10, alphabet10);
    levels.push_back(std::make_unique<CipherLevel>(
        10, encrypted10, plaintext10,
        std::vector<std::string>{"Complex substitution pattern", "Look for the most common letters", "THE is a very common word"},
        CipherType::SUBSTITUTION,
        "Advanced substitution - use your analytical skills!"
    ));
    
    // LEVEL 11: Vigenere (key: "SECRET")
    std::string plaintext11 = "YOU HAVE REACHED THE FINAL STAGES";
    std::string encrypted11 = vigenereEncrypt(plaintext11, "SECRET");
    levels.push_back(std::make_unique<CipherLevel>(
        11, encrypted11, plaintext11,
        std::vector<std::string>{"Vigenere with key: SECRET", "Pattern repeats every 6 letters"},
        CipherType::VIGENERE,
        "Advanced Vigenère - almost at the end!"
    ));
    
    // LEVEL 12: Final Challenge - Transposition (5 columns)
    std::string plaintext12 = "CONGRATULATIONS YOU ARE A TRUE CODEBREAKER";
    std::string encrypted12 = transpositionEncrypt(plaintext12, 5);
    levels.push_back(std::make_unique<CipherLevel>(
        12, encrypted12, plaintext12,
        std::vector<std::string>{"Final transposition with 5 columns", "Write in rows, read in columns", "You've got this - one last puzzle!"},
        CipherType::TRANSPOSITION,
        "The final challenge! Prove you're the ultimate codebreaker."
    ));
}

// Caesar cipher encryption helper
std::string LevelManager::caesarEncrypt(const std::string& text, int shift) {
    std::string result = text;
    for (char& c : result) {
        if (std::isalpha(c)) {
            char base = std::isupper(c) ? 'A' : 'a';
            c = static_cast<char>((c - base + shift) % 26 + base);
        }
    }
    return result;
}

// Vigenère cipher encryption helper
std::string LevelManager::vigenereEncrypt(const std::string& text, const std::string& key) {
    std::string result = text;
    int keyIndex = 0;
    
    for (char& c : result) {
        if (std::isalpha(c)) {
            char base = std::isupper(c) ? 'A' : 'a';
            char keyChar = std::toupper(key[keyIndex % key.length()]);
            int shift = keyChar - 'A';
            c = static_cast<char>((c - base + shift) % 26 + base);
            keyIndex++;
        }
    }
    return result;
}

// Substitution cipher encryption helper
std::string LevelManager::substitutionEncrypt(const std::string& text, const std::string& alphabet) {
    std::string result = text;
    const std::string normalAlphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    
    for (char& c : result) {
        if (std::isalpha(c)) {
            bool isUpper = std::isupper(c);
            char upperC = std::toupper(c);
            int index = upperC - 'A';
            c = alphabet[index];
            if (!isUpper) {
                c = std::tolower(c);
            }
        }
    }
    return result;
}

// Transposition cipher encryption helper (columnar)
std::string LevelManager::transpositionEncrypt(const std::string& text, int columns) {
    // Remove spaces for transposition
    std::string cleanText;
    for (char c : text) {
        if (c != ' ') {
            cleanText += c;
        }
    }
    
    int rows = (cleanText.length() + columns - 1) / columns;
    std::vector<std::vector<char>> grid(rows, std::vector<char>(columns, 'X')); // Pad with X
    
    // Fill grid row by row
    int index = 0;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            if (index < static_cast<int>(cleanText.length())) {
                grid[r][c] = cleanText[index++];
            }
        }
    }
    
    // Read column by column
    std::string result;
    for (int c = 0; c < columns; c++) {
        for (int r = 0; r < rows; r++) {
            result += grid[r][c];
        }
    }
    
    return result;
}
