@echo off
setlocal
cd /d "%~dp0"

call build.bat
if errorlevel 1 (
    echo.
    echo WearWise could not be started because the build failed.
    exit /b 1
)

echo.
echo Starting WearWise...
echo Keep this terminal window open while using the application.
wearwise.exe
endlocal
