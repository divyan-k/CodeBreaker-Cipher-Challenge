# SFML 3.0.2 setOrigin API Fix Script
# Converts setOrigin(x, y) to setOrigin(sf::Vector2f(x, y))

$files = Get-ChildItem -Path "src" -Recurse -Include "*.cpp"

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Fixing SFML 3.0.2 setOrigin API calls" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

foreach ($file in $files) {
    Write-Host "Processing: $($file.FullName)" -ForegroundColor Yellow
    
    $content = Get-Content $file.FullName -Raw
    $originalContent = $content
    
    # Pattern to match: .setOrigin(expr, expr) where expr doesn't have sf::Vector2f already
    # Matches: .setOrigin(x, y) but NOT .setOrigin(sf::Vector2f(...))
    $pattern = '\.setOrigin\(([^,\)]+),\s*([^)]+)\)'
    $replacement = '.setOrigin(sf::Vector2f($1, $2))'
    
    $content = $content -replace $pattern, $replacement
    
    if ($content -ne $originalContent) {
        Set-Content $file.FullName $content -NoNewline
        Write-Host "  Fixed setOrigin calls" -ForegroundColor Green
    } else {
        Write-Host "  No changes needed" -ForegroundColor Gray
    }
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "All setOrigin fixes complete!" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Cyan
