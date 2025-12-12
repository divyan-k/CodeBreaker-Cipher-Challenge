# CodeBreaker - Cipher Puzzle Game

A C++ cipher puzzle game built with SFML 3.0.2 featuring 12 challenging cipher levels, 4 unique characters with special abilities, and a persistent leaderboard system.

## Features

- **12 Cipher Levels**: Caesar, Vigenère, Substitution, and Transposition ciphers
- **4 Playable Characters**:
  - **Analyst**: +1 extra hint per level
  - **Strategist**: Starts with 6 lives instead of 5
  - **Speedrunner**: 20% score bonus for fast completion
  - **Guardian**: First wrong answer per level doesn't cost a life
- **Lives & Hints System**: Strategic resource management
- **Scoring System**: Time-based, life-based, and character-specific bonuses
- **Persistent Leaderboard**: Top scores saved to file
- **Dark Hacker Aesthetic**: Minimalistic, clean UI with cyan-green highlights

## Requirements

- **C++17** compiler (g++ 14.2.0 or later)
- **SFML 3.0.2** (must be compatible with your compiler)
- **CMake 3.16** or later
- **Windows** (tested with MinGW-W64)

## Building

### 1. Ensure SFML 3.0.2 is installed

This project expects SFML to be located at:
```
C:\SFML-3.0.2-windows-gcc-14.2.0-mingw-64-bit\SFML-3.0.2
```

If your SFML is in a different location, update the `SFML_DIR` path in `CMakeLists.txt`.

### 2. Build with CMake

```bash
cd C:\cipher
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
cmake --build .
```

### 3. Run the game

```bash
cd bin
.\CodeBreaker.exe
```

## How to Play

1. **Start Game**: Enter your name and select a character
2. **Solve Ciphers**: Each level presents an encrypted message
3. **Use Hints**: Click "Use Hint" to get clues (costs 1 life)
4. **Submit Answer**: Type your decrypted answer and click Submit
5. **Progress**: Complete all 12 levels to achieve victory!

## Game Mechanics

### Lives
- Start with 5 lives (6 for Strategist)
- Lose 1 life for each wrong answer
- Lose 1 life when using a hint
- Game over when lives reach 0

### Scoring
```
Base Score = 100 × Level Number
Hint Penalty = -50 per hint used
Time Bonus = +2 points per second under 120 seconds
Character Multiplier = × 1.2 for Speedrunner (others × 1.0)
```

### Cipher Types

| Level | Cipher Type | Difficulty |
|-------|-------------|------------|
| 1-3   | Caesar      | Easy       |
| 4-5   | Substitution| Medium     |
| 6-7   | Vigenère    | Medium     |
| 8-9   | Transposition| Hard      |
| 10-12 | Mixed       | Very Hard  |

## Project Structure

```
C:\cipher\
├── CMakeLists.txt
├── README.md
├── src\
│   ├── main.cpp
│   ├── Game.h / Game.cpp
│   ├── core\
│   │   ├── Player.h / Player.cpp
│   │   ├── Timer.h / Timer.cpp
│   │   └── FileStorage.h / FileStorage.cpp
│   ├── characters\
│   │   ├── Character.h
│   │   ├── Analyst.h / Analyst.cpp
│   │   ├── Strategist.h / Strategist.cpp
│   │   ├── Speedrunner.h / Speedrunner.cpp
│   │   └── Guardian.h / Guardian.cpp
│   ├── levels\
│   │   ├── CipherLevel.h / CipherLevel.cpp
│   │   └── LevelManager.h / LevelManager.cpp
│   ├── screens\
│   │   ├── Screen.h
│   │   ├── MainMenuScreen.h / MainMenuScreen.cpp
│   │   ├── CharacterSelectScreen.h / CharacterSelectScreen.cpp
│   │   ├── LevelScreen.h / LevelScreen.cpp
│   │   ├── GameOverScreen.h / GameOverScreen.cpp
│   │   └── LeaderboardScreen.h / LeaderboardScreen.cpp
│   ├── ui\
│   │   ├── Button.h / Button.cpp
│   │   ├── TextBox.h / TextBox.cpp
│   │   └── UITheme.h
│   └── leaderboard\
│       ├── Leaderboard.h / Leaderboard.cpp
│       └── ScoreEntry.h
└── data\
    └── leaderboard.txt (created automatically)
```

## Customization

### Adding New Levels
Edit `src/levels/LevelManager.cpp` in the `initializeLevels()` method:
```cpp
std::string plaintext = "YOUR MESSAGE";
std::string encrypted = caesarEncrypt(plaintext, 5);
levels.push_back(std::make_unique<CipherLevel>(
    13, encrypted, plaintext,
    std::vector<std::string>{"Hint 1", "Hint 2"},
    CipherType::CAESAR,
    "Description here"
));
```

### Adding New Characters
1. Create a new class inheriting from `Character`
2. Override `applyAbility()` and `onWrongAnswer()`
3. Add to character selection in `CharacterSelectScreen.cpp`

### Adjusting Scoring
Modify the `calculateLevelScore()` method in `src/Game.cpp`:
```cpp
int baseScore = 150 * level->getLevelNumber(); // Increase base score
int hintPenalty = player->getHintsUsedThisLevel() * 75; // Increase penalty
```

### Changing UI Colors
Edit `src/ui/UITheme.h` to customize the color palette:
```cpp
const sf::Color TEXT_CIPHER = sf::Color(0, 255, 200); // Change cipher text color
const sf::Color BACKGROUND_DARK = sf::Color(5, 5, 15); // Darker background
```

## Troubleshooting

### Missing DLLs
Ensure SFML DLLs are in the same directory as the executable:
- sfml-graphics-3.dll
- sfml-window-3.dll
- sfml-system-3.dll

### Font Not Loading
The game uses `C:/Windows/Fonts/consola.ttf`. If unavailable, it falls back to `arial.ttf`.

### Leaderboard Not Saving
Ensure the `data/` directory exists in the same location as the executable. CMake should create it automatically.

## License

This is an educational project. Feel free to use and modify as needed.

## Credits

Built with:
- **SFML 3.0.2** - Simple and Fast Multimedia Library
- **C++17** - Modern C++ features
- **MinGW-W64 GCC 14.2.0** - Compiler
