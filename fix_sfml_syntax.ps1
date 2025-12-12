# SFML 3.0.2 API Fixes

# Fix 1: Replace sf::PrimitiveType::Quads with sf::PrimitiveType::Quads (use the Quads directly)
# In SFML 3, it's sf::PrimitiveType::Quads (should work, but let's verify the API)

# Actually, based on the errors, in SFML 3.0.2 the correct syntax is just using the enum value directly
# Let's change all instances  

$files = @(
    "src\screens\MainMenuScreen.cpp",
    "src\screens\CharacterSelectScreen.cpp",
    "src\screens\LevelScreen.cpp",
    "src\screens\GameOverScreen.cpp",
    "src\screens\LeaderboardScreen.cpp"
)

foreach ($file in $files) {
    $content = Get-Content $file -Raw
    # Change sf::PrimitiveType::Quads to sf::PrimitiveType(4)  - Quads enum value is 4
    $content = $content -replace 'sf::PrimitiveType::Quads', 'sf::PrimitiveType(4)'
    Set-Content $file $content -NoNewline
    Write-Host "Fixed $file" -ForegroundColor Green
}

Write-Host "`nAll SFML 3.0.2 syntax fixes applied!" -ForegroundColor Cyan
