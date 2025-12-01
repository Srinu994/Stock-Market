## Stock Trading Simulator — Documentation

This document complements `README.md` with a deeper look at architecture, public APIs, build/run options across platforms, testing, extensibility, and troubleshooting.

### Contents
- Overview
- Build and Run
- Project Architecture
- Public API Reference
- Usage Guide
- Testing
- Extending the Project
- Troubleshooting

## Overview
A modular C++17 console application for simulating stock trading with technical indicators (MA, RSI, Support/Resistance) and a simple suggestion engine. The codebase emphasizes clarity, separation of concerns, and unit tests with a custom lightweight framework.

## Build and Run

### Prerequisites
- C++ compiler with C++17 support (GCC 7+, Clang 5+, MSVC 2017+)
- Make (Linux/macOS) or PowerShell/CMD (Windows)

### Linux/macOS (Makefile)
```bash
make           # Build main executable (stock_simulator)
make run       # Build then run
make tests     # Build all tests
make test      # Run comprehensive test suite
make clean     # Remove build artifacts
```

### Windows (Batch script)
From the project root in PowerShell or CMD:
```bat
build.bat      # Builds stock_simulator.exe and test_runner.exe, then runs the app
```

### Manual Compilation
```bash
# Main program
g++ -std=c++17 -Wall -Wextra -O2 -I./include -o stock_simulator \
    src/main.cpp src/Stock.cpp src/Portfolio.cpp src/TechnicalIndicators.cpp src/TradingSimulator.cpp

# Test runner
g++ -std=c++17 -Wall -Wextra -O2 -I./include -o test_runner \
    tests/TestFramework.cpp tests/TestRunner.cpp \
    src/Stock.cpp src/Portfolio.cpp src/TechnicalIndicators.cpp src/TradingSimulator.cpp
```

## Project Architecture

### Modules
- `Stock` (data model): Symbol, name, price history (10 days), and current price.
- `Portfolio` (domain state): Cash balance and holdings (symbol → quantity), plus money and stock operations.
- `TechnicalIndicators` (pure functions): RSI, Moving Average, Support/Resistance, and helper utilities; suggestion generator.
- `TradingSimulator` (application/service layer): Orchestrates I/O, menu flow, and user actions; owns `Portfolio` and stock list.

### Data Flow (high level)
1. `TradingSimulator::run()` drives the main loop and menu.
2. User choices call operations on `Portfolio` and calculations in `TechnicalIndicators`.
3. Derived outputs (MA/RSI/S&R/suggestions) are displayed; state changes are applied to `Portfolio`.

### Cross-Platform Notes
- Screen clear uses `system("cls")` on Windows and `system("clear")` on Unix-like systems.
- No external runtime dependencies.

## Public API Reference

### Stock (`include/Stock.h`)
- `struct Stock { std::string symbol; std::string name; std::vector<double> prices; double currentPrice; }`
- Constructors: `Stock(const std::string&, const std::string&, const std::vector<double>&, double)` and default.

### Portfolio (`include/Portfolio.h`)
- State: `double balance; std::vector<std::pair<std::string,int>> holdings`.
- `void addMoney(double amount)`
- `bool removeMoney(double amount)`
- `void addStock(const std::string& symbol, int quantity)`
- `bool removeStock(const std::string& symbol, int quantity)`
- `int getStockQuantity(const std::string& symbol) const`
- `double getTotalValue(const std::vector<Stock>& stocks) const`

### TechnicalIndicators (`include/TechnicalIndicators.h`)
- `double calculateRSI(const std::vector<double>& prices)`
- `double calculateMovingAverage(const std::vector<double>& prices, int period)`
- `std::pair<double,double> calculateSupportResistance(const std::vector<double>& prices)`
- `bool isNearPrice(double currentPrice, double targetPrice, double threshold = 0.02)`
- `std::string generateTradingSuggestion(const std::vector<double>& prices, double currentPrice)`

### TradingSimulator (`include/TradingSimulator.h`)
- Lifecycle/UI: `TradingSimulator()`, `void initializeStocks()`, `void displayMainMenu()`, `void run()`
- Actions: `depositMoney()`, `viewStockList()`, `selectStock()`, `showMovingAverage()`, `showRSI()`, `showSupportResistance()`, `buyStock()`, `sellStock()`, `showSuggestion()`
- Testing helpers (getters/setters): `getStocks()`, `getPortfolio()`, `getSelectedStock()`, `setSelectedStock()`, `setPortfolioBalance()`

## Usage Guide

### Typical Workflow
1. Start the application (`make run` or run executable).
2. Deposit funds.
3. View available stocks and select one.
4. Inspect indicators (MA, RSI, Support/Resistance).
5. Review suggestion and place trades (buy/sell).
6. Repeat or exit.

### Menu Map
1. Deposit Money
2. View Stock List
3. Select Stock
4. Show Moving Average
5. Show RSI
6. Show Support & Resistance
7. Buy Stock
8. Sell Stock
9. Trading Suggestion
10. Exit

## Testing

### Build tests
```bash
make tests       # or run build.bat on Windows to build test_runner.exe
```

### Run all tests
```bash
make test        # or run test_runner / test_runner.exe directly
```

### Run suites individually
```bash
make test-technical
make test-portfolio
make test-simulator
```

## Extending the Project

### Add a new Technical Indicator
1. Declare function in `include/TechnicalIndicators.h`.
2. Implement in `src/TechnicalIndicators.cpp` using pure, testable logic.
3. Add tests under `tests/` (create a new `Test...cpp` or extend existing ones).
4. Expose via a new menu option in `TradingSimulator` if user-facing.

### Add/Modify Stocks
- Update `TradingSimulator::initializeStocks()` to add symbols, names, and price history. Keep at least 10 data points for consistent calculations.

### Improve Suggestions
- Edit `generateTradingSuggestion(...)` to combine additional signals, thresholds, or risk rules. Keep it deterministic and testable.

### Persistence (optional enhancement)
- Introduce serialization for `Portfolio` and selected stock symbol to save/restore sessions. Keep I/O isolated from indicator logic.

## Troubleshooting

- Compiler not found
  - Linux/macOS: install `g++` and `make` (see `Makefile` install targets).
  - Windows: install MSYS2/MinGW or use `build.bat` with a working `g++` on PATH.

- Make not recognized (Windows)
  - Use `build.bat` instead, or install `make` via MSYS2/Chocolatey.

- ANSI/console issues on Windows
  - Run in standard CMD/PowerShell; if clearing the screen misbehaves, ignore cosmetic clears and continue.

- Linker errors after edits
  - Ensure all new functions are declared in headers and defined in corresponding `.cpp` files, and included in build commands/Makefile sources.

- Test failures
  - Run `make test` to see which suite fails. Use the focused targets (`test-technical`, `test-portfolio`, `test-simulator`) while iterating.

## See Also
- `README.md` for feature overview, examples, and quickstart.
- `Makefile` and `build.bat` for build recipes per platform.





