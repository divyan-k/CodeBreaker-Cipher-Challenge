@echo off
echo ========================================
echo Building CodeBreaker Game
echo ========================================

REM Create build directory
if not exist build mkdir build
cd build

echo.
echo Configuring with CMake...
cmake .. -G "MinGW Makefiles" -DSFML_DIR="C:/SFML-3.0.2-windows-gcc-14.2.0-mingw-64-bit/SFML-3.0.2/lib/cmake/SFML"

if %ERRORLEVEL% NEQ 0 (
    echo ERROR: CMake configuration failed!
    echo.
    echo Please ensure:
    echo 1. CMake is installed and in PATH
    echo 2. SFML 3.0.2 is located at: C:\SFML-3.0.2-windows-gcc-14.2.0-mingw-64-bit\SFML-3.0.2
    echo 3. MinGW-W64 GCC 14.2.0 is installed and in PATH
    pause
    exit /b 1
)

echo.
echo Building project...
cmake --build . --config Release

if %ERRORLEVEL% NEQ 0 (
    echo ERROR: Build failed!
    pause
    exit /b 1
)

echo.
echo ========================================
echo Build successful!
echo Executable: build\bin\CodeBreaker.exe
echo ========================================
echo.
pause
