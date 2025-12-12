# SFML 3.0.2 FloatRect Fix Script  
# Converts titleBounds.width to titleBounds.size.x
# Converts titleBounds.height to titleBounds.size.y

$files = Get-ChildItem -Path "src" -Recurse -Include "*.cpp"

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Fixing SFML 3.0.2 FloatRect API" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

foreach ($file in $files) {
    Write-Host "Processing: $($file.FullName)" -ForegroundColor Yellow
    
    $content = Get-Content $file.FullName -Raw
    $originalContent = $content
    
    # Pattern to match: bounds.width -> bounds.size.x
    $content = $content -replace '(\w+Bounds)\.width', '$1.size.x'
    # Pattern to match: bounds.height -> bounds.size.y  
    $content = $content -replace '(\w+Bounds)\.height', '$1.size.y'
    
    if ($content -ne $originalContent) {
        Set-Content $file.FullName $content -NoNewline
        Write-Host "  Fixed FloatRect properties" -ForegroundColor Green
    } else {
        Write-Host "  No changes needed" -ForegroundColor Gray
    }
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "All FloatRect fixes complete!" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Cyan
