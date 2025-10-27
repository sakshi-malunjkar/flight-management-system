@echo off
echo ========================================
echo    Flight Management System Server
echo ========================================
echo.

echo Checking for existing server...
tasklist /FI "IMAGENAME eq server.exe" 2>NUL | find /I /N "server.exe">NUL
if "%ERRORLEVEL%"=="0" (
    echo Stopping existing server...
    taskkill /F /IM server.exe >nul 2>&1
    timeout /t 2 /nobreak >nul
)

echo Compiling server...
g++ -std=c++17 server.cpp Flight.cpp Passenger.cpp -o server.exe -lws2_32

if exist server.exe (
    echo Starting server...
    echo.
    server.exe
) else (
    echo ❌ Compilation failed!
    pause
)