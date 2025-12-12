# Manual Build Instructions (if CMake fails)

If CMake build fails, you can compile manually using g++ directly.

## Prerequisites

Ensure these are in your PATH:
- g++.exe (MinGW-W64 GCC 14.2.0)
- SFML 3.0.2 DLLs

## Manual Compilation

```powershell
# Set SFML path
$SFML = "C:\SFML-3.0.2-windows-gcc-14.2.0-mingw-64-bit\SFML-3.0.2"

# Create output directory
mkdir -Force bin
mkdir -Force bin\data

# Compile all source files
g++ -std=c++17 -c src/main.cpp -I"$SFML/include" -o bin/main.o
g++ -std=c++17 -c src/Game.cpp -I"$SFML/include" -o bin/Game.o
g++ -std=c++17 -c src/core/Player.cpp -I"$SFML/include" -o bin/Player.o
g++ -std=c++17 -c src/core/Timer.cpp -I"$SFML/include" -o bin/Timer.o
g++ -std=c++17 -c src/core/FileStorage.cpp -I"$SFML/include" -o bin/FileStorage.o

g++ -std=c++17 -c src/characters/Analyst.cpp -I"$SFML/include" -o bin/Analyst.o
g++ -std=c++17 -c src/characters/Strategist.cpp -I"$SFML/include" -o bin/Strategist.o
g++ -std=c++17 -c src/characters/Speedrunner.cpp -I"$SFML/include" -o bin/Speedrunner.o
g++ -std=c++17 -c src/characters/Guardian.cpp -I"$SFML/include" -o bin/Guardian.o

g++ -std=c++17 -c src/levels/CipherLevel.cpp -I"$SFML/include" -o bin/CipherLevel.o
g++ -std=c++17 -c src/levels/LevelManager.cpp -I"$SFML/include" -o bin/LevelManager.o

g++ -std=c++17 -c src/leaderboard/Leaderboard.cpp -I"$SFML/include" -o bin/Leaderboard.o

g++ -std=c++17 -c src/ui/Button.cpp -I"$SFML/include" -o bin/Button.o
g++ -std=c++17 -c src/ui/TextBox.cpp -I"$SFML/include" -o bin/TextBox.o

g++ -std=c++17 -c src/screens/MainMenuScreen.cpp -I"$SFML/include" -o bin/MainMenuScreen.o
g++ -std=c++17 -c src/screens/CharacterSelectScreen.cpp -I"$SFML/include" -o bin/CharacterSelectScreen.o
g++ -std=c++17 -c src/screens/LevelScreen.cpp -I"$SFML/include" -o bin/LevelScreen.o
g++ -std=c++17 -c src/screens/GameOverScreen.cpp -I"$SFML/include" -o bin/GameOverScreen.o
g++ -std=c++17 -c src/screens/LeaderboardScreen.cpp -I"$SFML/include" -o bin/LeaderboardScreen.o

# Link everything
g++ -o bin/CodeBreaker.exe `
    bin/*.o `
    -L"$SFML/lib" `
    -lsfml-graphics -lsfml-window -lsfml-system

# Copy SFML DLLs
Copy-Item "$SFML/bin/*.dll" bin/

# Run the game
cd bin
.\CodeBreaker.exe
```

## Quick Build Script

Create a file `manual_build.ps1`:

```powershell
$SFML = "C:\SFML-3.0.2-windows-gcc-14.2.0-mingw-64-bit\SFML-3.0.2"
$sources = @(
    "src/main.cpp",
    "src/Game.cpp",
    "src/core/Player.cpp",
    "src/core/Timer.cpp",
    "src/core/FileStorage.cpp",
    "src/characters/Analyst.cpp",
    "src/characters/Strategist.cpp",
    "src/characters/Speedrunner.cpp",
    "src/characters/Guardian.cpp",
    "src/levels/CipherLevel.cpp",
    "src/levels/LevelManager.cpp",
    "src/leaderboard/Leaderboard.cpp",
    "src/ui/Button.cpp",
    "src/ui/TextBox.cpp",
    "src/screens/MainMenuScreen.cpp",
    "src/screens/CharacterSelectScreen.cpp",
    "src/screens/LevelScreen.cpp",
    "src/screens/GameOverScreen.cpp",
    "src/screens/LeaderboardScreen.cpp"
)

New-Item -ItemType Directory -Force -Path bin | Out-Null
New-Item -ItemType Directory -Force -Path bin\data | Out-Null

Write-Host "Compiling..."
g++ -std=c++17 -O2 $sources `
    -I"$SFML/include" `
    -L"$SFML/lib" `
    -lsfml-graphics -lsfml-window -lsfml-system `
    -o bin/CodeBreaker.exe

if ($LASTEXITCODE -eq 0) {
    Write-Host "Build successful!" -ForegroundColor Green
    Copy-Item "$SFML/bin/*.dll" bin/
    Write-Host "Executable: bin\CodeBreaker.exe" -ForegroundColor Cyan
} else {
    Write-Host "Build failed!" -ForegroundColor Red
}
```

Run with: `powershell -ExecutionPolicy Bypass -File manual_build.ps1`
