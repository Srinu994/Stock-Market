# Stock Trading Simulator

A comprehensive C++ console-based stock trading simulator that allows users to practice trading with realistic technical analysis indicators. Built with a modular architecture and comprehensive unit testing.

## Project Structure

```
Stock_Project-1/
├── include/                    # Header files
│   ├── Stock.h                # Stock data structure
│   ├── Portfolio.h            # Portfolio management
│   ├── TechnicalIndicators.h  # Technical analysis functions
│   └── TradingSimulator.h     # Main simulator class
├── src/                       # Source files
│   ├── main.cpp              # Application entry point
│   ├── Stock.cpp             # Stock implementation
│   ├── Portfolio.cpp         # Portfolio implementation
│   ├── TechnicalIndicators.cpp # Technical analysis implementation
│   └── TradingSimulator.cpp  # Main simulator implementation
├── tests/                     # Unit tests
│   ├── TestFramework.h       # Custom test framework
│   ├── TestFramework.cpp     # Test framework implementation
│   ├── TestRunner.cpp        # Comprehensive test runner
│   ├── TestTechnicalIndicators.cpp # Technical indicators tests
│   ├── TestPortfolio.cpp     # Portfolio tests
│   └── TestTradingSimulator.cpp # Simulator tests
├── Makefile                  # Build configuration
└── README.md                 # This file
```

## Features

### Core Trading Features
- **Deposit Money**: Add funds to your trading account
- **Buy/Sell Stocks**: Execute trades with real-time price validation
- **Portfolio Management**: Track your holdings and account balance
- **Stock Selection**: Choose from predefined stocks for analysis

### Technical Analysis Indicators
- **Moving Average (MA)**: 5-day moving average calculation
- **Relative Strength Index (RSI)**: 14-period RSI calculation
- **Support & Resistance**: Identify key price levels
- **Trading Suggestions**: AI-powered buy/sell recommendations based on technical indicators

### User Experience
- **Clean Console Interface**: Professional-looking menu system
- **Input Validation**: Robust error handling for all user inputs
- **Transaction Confirmation**: Safe trading with confirmation prompts
- **Real-time Balance Updates**: Instant portfolio updates after trades

### Code Quality
- **Modular Architecture**: Clean separation of concerns
- **Comprehensive Unit Tests**: 100% test coverage for core functionality
- **Custom Test Framework**: No external dependencies for testing
- **Cross-Platform Compatibility**: Works on Windows, Linux, and macOS

## Technical Indicators Explained

### Moving Average (MA)
- Calculates the average price over the last 5 days
- Helps identify trend direction
- Current price above MA = Bullish, below MA = Bearish

### Relative Strength Index (RSI)
- Measures momentum and overbought/oversold conditions
- Range: 0-100
- RSI > 70 = Overbought (potential sell signal)
- RSI < 30 = Oversold (potential buy signal)

### Support & Resistance
- **Support**: Lowest price in the last 10 days (potential buy level)
- **Resistance**: Highest price in the last 10 days (potential sell level)
- Price near support = potential bounce opportunity
- Price near resistance = potential reversal opportunity

### Trading Suggestions
The system provides intelligent trading recommendations based on:
- Price proximity to support/resistance levels
- RSI overbought/oversold conditions
- Moving average trend analysis
- Combined signal strength

## Predefined Stocks

The simulator includes 5 popular stocks with realistic price data:
- **AAPL** - Apple Inc.
- **GOOGL** - Alphabet Inc.
- **MSFT** - Microsoft Corp.
- **TSLA** - Tesla Inc.
- **AMZN** - Amazon.com Inc.

Each stock includes 10 days of historical price data for technical analysis.

## Compilation and Installation

### Prerequisites
- C++ compiler with C++17 support (GCC 7+ or Clang 5+)
- Make utility

### Using Makefile (Recommended)

1. **Show project structure:**
   ```bash
   make structure
   ```

2. **Build the main program:**
   ```bash
   make
   ```

3. **Run the program:**
   ```bash
   make run
   ```

4. **Build all tests:**
   ```bash
   make tests
   ```

5. **Run comprehensive test suite:**
   ```bash
   make test
   ```

6. **Run individual test suites:**
   ```bash
   make test-technical    # Technical indicators tests
   make test-portfolio    # Portfolio tests
   make test-simulator    # Trading simulator tests
   ```

7. **Clean build files:**
   ```bash
   make clean
   ```

8. **Show help:**
   ```bash
   make help
   ```

### Manual Compilation

```bash
# Build main program
g++ -std=c++17 -Wall -Wextra -O2 -I./include -o stock_simulator \
    src/main.cpp src/Stock.cpp src/Portfolio.cpp src/TechnicalIndicators.cpp src/TradingSimulator.cpp

# Build comprehensive test runner
g++ -std=c++17 -Wall -Wextra -O2 -I./include -o test_runner \
    tests/TestFramework.cpp tests/TestRunner.cpp \
    src/Stock.cpp src/Portfolio.cpp src/TechnicalIndicators.cpp src/TradingSimulator.cpp
```

## Unit Testing

The project includes a comprehensive custom test framework with no external dependencies:

### Test Coverage
- **Technical Indicators**: RSI, Moving Average, Support & Resistance calculations
- **Portfolio Management**: Money operations, stock holdings, total value calculation
- **Trading Simulator**: Initialization, stock data integrity, portfolio operations

### Running Tests
```bash
# Run all tests
make test

# Run specific test suites
make test-technical
make test-portfolio
make test-simulator
```

### Test Output Example
```
==========================================
        STOCK TRADING SIMULATOR
           COMPREHENSIVE TESTS
==========================================

--------------------------------------------------
TECHNICAL INDICATORS TESTS
--------------------------------------------------

--- Testing RSI Calculation ---
✓ PASS: RSI should be high for increasing prices
✓ PASS: RSI should be low for decreasing prices

--- Testing Moving Average ---
✓ PASS: 5-day moving average calculation

==================================================
           FINAL TEST SUMMARY
==================================================
Total Tests: 45
Passed: 45
Failed: 0
Pass Rate: 100.0%
==================================================
```

## Usage Instructions

1. **Start the Program**: Run `make run`
2. **Deposit Money**: Use option 1 to add funds to your account
3. **View Stocks**: Use option 2 to see available stocks
4. **Select a Stock**: Use option 3 to choose a stock for analysis
5. **Analyze Indicators**: Use options 4-6 to view technical indicators
6. **Get Trading Suggestions**: Use option 9 for AI-powered recommendations
7. **Execute Trades**: Use options 7-8 to buy or sell stocks
8. **Exit**: Use option 10 to quit the program

## Menu Options

1. **Deposit Money** - Add funds to your trading account
2. **View Stock List** - Display all available stocks with current prices
3. **Select Stock** - Choose a stock for analysis and trading
4. **Show Moving Average** - Display 5-day MA for selected stock
5. **Show RSI** - Display RSI indicator for selected stock
6. **Show Support & Resistance** - Display key price levels
7. **Buy Stock** - Purchase shares of selected stock
8. **Sell Stock** - Sell shares of selected stock
9. **Trading Suggestion** - Get AI-powered buy/sell recommendations
10. **Exit** - Quit the program

## Error Handling

The program includes comprehensive error handling for:
- Invalid menu selections
- Insufficient funds for purchases
- Invalid stock quantities
- Missing stock selections
- Invalid input formats

## Technical Implementation

### Data Structures
- `Stock`: Contains symbol, name, price history, and current price
- `Portfolio`: Manages account balance and stock holdings

### Key Functions
- `calculateRSI()`: Implements standard RSI formula
- `calculateMovingAverage()`: Computes period-based moving averages
- `calculateSupportResistance()`: Finds min/max price levels
- `isNearPrice()`: Determines price proximity to key levels

### Cross-Platform Compatibility
- Windows: Uses `system("cls")` for screen clearing
- Unix/Linux/macOS: Uses `system("clear")` for screen clearing

## Educational Value

This simulator is perfect for:
- Learning technical analysis concepts
- Practicing trading strategies
- Understanding market indicators
- Developing trading discipline
- Risk-free trading practice
- Learning C++ programming with real-world examples
- Understanding software architecture and testing

## Disclaimer

This is a simulation program for educational purposes only. It does not involve real money or real market data. Always do your own research and consult financial advisors before making actual investment decisions.

## License

This project is open source and available for educational use.

## Contributing

Feel free to enhance the program by:
- Adding more technical indicators
- Implementing additional stocks
- Improving the UI/UX
- Adding data persistence
- Creating more sophisticated trading algorithms
- Adding more unit tests
- Improving the test framework
