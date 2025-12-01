@echo off
echo ==========================================
echo    STOCK TRADING SIMULATOR BUILD SCRIPT
echo ==========================================

echo.
echo Building main program...
g++ -std=c++17 -Wall -Wextra -O2 -I./include -o stock_simulator.exe src/main.cpp src/Stock.cpp src/Portfolio.cpp src/TechnicalIndicators.cpp src/TradingSimulator.cpp

if %ERRORLEVEL% EQU 0 (
    echo ✓ Main program built successfully!
) else (
    echo ✗ Failed to build main program
    pause
    exit /b 1
)

echo.
echo Building test runner...
g++ -std=c++17 -Wall -Wextra -O2 -I./include -o test_runner.exe tests/TestFramework.cpp tests/TestRunner.cpp src/Stock.cpp src/Portfolio.cpp src/TechnicalIndicators.cpp src/TradingSimulator.cpp

if %ERRORLEVEL% EQU 0 (
    echo ✓ Test runner built successfully!
) else (
    echo ✗ Failed to build test runner
    pause
    exit /b 1
)

echo.
echo ==========================================
echo              BUILD COMPLETE
echo ==========================================
echo.
echo Available commands:
echo   stock_simulator.exe  - Run the main program
echo   test_runner.exe      - Run all tests
echo.
echo Press any key to run the main program...
pause >nul

echo.
echo Starting Stock Trading Simulator...
stock_simulator.exe




