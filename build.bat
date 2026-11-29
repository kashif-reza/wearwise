@echo off
setlocal
cd /d "%~dp0"

where g++ >nul 2>nul
if errorlevel 1 (
    echo ERROR: g++ was not found.
    echo Install a C++17 compiler such as MinGW-w64, then reopen VS Code.
    echo You do NOT need CMake, NMake, or mingw32-make for this project.
    exit /b 1
)

echo Building WearWise...
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude ^
    src\main.cpp ^
    src\StringUtils.cpp ^
    src\WearWiseSystem.cpp ^
    src\ProfileManager.cpp ^
    src\WardrobeManager.cpp ^
    src\OutfitRecommendation.cpp ^
    src\OutfitPlanner.cpp ^
    src\HistoryManager.cpp ^
    src\ColorHarmony.cpp ^
    src\ClothingCareAssistant.cpp ^
    src\TravelPacking.cpp ^
    src\FavoritesWishlist.cpp ^
    src\AIPromptGenerator.cpp ^
    src\WardrobeInsights.cpp ^
    src\SizeAdvisor.cpp ^
    src\OutfitRating.cpp ^
    -o wearwise.exe

if errorlevel 1 (
    echo.
    echo BUILD FAILED. Read the compiler errors above.
    exit /b 1
)

echo.
echo BUILD SUCCESSFUL: wearwise.exe
echo Run it with: .\wearwise.exe
endlocal
