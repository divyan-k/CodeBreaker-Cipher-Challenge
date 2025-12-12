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

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Building CodeBreaker Game" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan

New-Item -ItemType Directory -Force -Path bin | Out-Null
New-Item -ItemType Directory -Force -Path bin\data | Out-Null

Write-Host "`nCompiling..." -ForegroundColor Yellow
g++ -std=c++17 -O2 $sources `
    -I"$SFML/include" `
    -L"$SFML/lib" `
    -lsfml-graphics -lsfml-window -lsfml-system `
    -o bin/CodeBreaker.exe

if ($LASTEXITCODE -eq 0) {
    Write-Host "`nBuild successful!" -ForegroundColor Green
    Write-Host "Copying SFML DLLs..." -ForegroundColor Yellow
    Copy-Item "$SFML/bin/*.dll" bin/ -Force
    Write-Host "`n========================================" -ForegroundColor Cyan
    Write-Host "Executable: bin\CodeBreaker.exe" -ForegroundColor Green
    Write-Host "========================================" -ForegroundColor Cyan
    Write-Host "`nRun with: .\bin\CodeBreaker.exe" -ForegroundColor White
} else {
    Write-Host "`nBuild failed! Check errors above." -ForegroundColor Red
    exit 1
}
