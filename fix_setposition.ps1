# SFML 3.0.2 setPosition API Fix Script
# Converts setPosition(x, y) to setPosition(sf::Vector2f(x, y))

$files = @(
    "src\screens\MainMenuScreen.cpp",
    "src\screens\CharacterSelectScreen.cpp",
    "src\screens\LevelScreen.cpp",
    "src\screens\GameOverScreen.cpp",
    "src\screens\LeaderboardScreen.cpp",
    "src\ui\Button.cpp",
    "src\ui\TextBox.cpp"
)

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Fixing SFML 3.0.2 setPosition API calls" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

foreach ($file in $files) {
    if (Test-Path $file) {
        Write-Host "Processing: $file" -ForegroundColor Yellow
        
        $content = Get-Content $file -Raw
        $originalContent = $content
        
        # Pattern to match: .setPosition(number, number) where number can be float/int
        # Matches: .setPosition(640.0f, 150.0f) or .setPosition(x, y) etc.
        $pattern = '\.setPosition\(([^,]+),\s*([^)]+)\)'
        $replacement = '.setPosition(sf::Vector2f($1, $2))'
        
        $content = $content -replace $pattern, $replacement
        
        if ($content -ne $originalContent) {
            Set-Content $file $content -NoNewline
            Write-Host "  Fixed setPosition calls" -ForegroundColor Green
        } else {
            Write-Host "  No changes needed" -ForegroundColor Gray
        }
    } else {
        Write-Host "  File not found: $file" -ForegroundColor Red
    }
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "All setPosition fixes complete!" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Cyan
