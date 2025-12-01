# Makefile for Stock Trading Simulator

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I./include

# Directories
SRC_DIR = src
INCLUDE_DIR = include
TEST_DIR = tests
BUILD_DIR = build

# Target executable names
MAIN_TARGET = stock_simulator
TEST_TARGET = test_runner
TECHNICAL_TEST_TARGET = test_technical
PORTFOLIO_TEST_TARGET = test_portfolio
SIMULATOR_TEST_TARGET = test_simulator

# Source files
MAIN_SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/Stock.cpp $(SRC_DIR)/Portfolio.cpp $(SRC_DIR)/TechnicalIndicators.cpp $(SRC_DIR)/TradingSimulator.cpp
TEST_SOURCES = $(TEST_DIR)/TestFramework.cpp $(TEST_DIR)/TestRunner.cpp $(SRC_DIR)/Stock.cpp $(SRC_DIR)/Portfolio.cpp $(SRC_DIR)/TechnicalIndicators.cpp $(SRC_DIR)/TradingSimulator.cpp
TECHNICAL_TEST_SOURCES = $(TEST_DIR)/TestFramework.cpp $(TEST_DIR)/TestTechnicalIndicators.cpp $(SRC_DIR)/TechnicalIndicators.cpp
PORTFOLIO_TEST_SOURCES = $(TEST_DIR)/TestFramework.cpp $(TEST_DIR)/TestPortfolio.cpp $(SRC_DIR)/Stock.cpp $(SRC_DIR)/Portfolio.cpp
SIMULATOR_TEST_SOURCES = $(TEST_DIR)/TestFramework.cpp $(TEST_DIR)/TestTradingSimulator.cpp $(SRC_DIR)/Stock.cpp $(SRC_DIR)/Portfolio.cpp $(SRC_DIR)/TechnicalIndicators.cpp $(SRC_DIR)/TradingSimulator.cpp

# Default target
all: $(MAIN_TARGET)

# Build the main executable
$(MAIN_TARGET): $(MAIN_SOURCES)
	$(CXX) $(CXXFLAGS) -o $(MAIN_TARGET) $(MAIN_SOURCES)

# Build the comprehensive test runner
$(TEST_TARGET): $(TEST_SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) $(TEST_SOURCES)

# Build individual test executables
$(TECHNICAL_TEST_TARGET): $(TECHNICAL_TEST_SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TECHNICAL_TEST_TARGET) $(TECHNICAL_TEST_SOURCES)

$(PORTFOLIO_TEST_TARGET): $(PORTFOLIO_TEST_SOURCES)
	$(CXX) $(CXXFLAGS) -o $(PORTFOLIO_TEST_TARGET) $(PORTFOLIO_TEST_SOURCES)

$(SIMULATOR_TEST_TARGET): $(SIMULATOR_TEST_SOURCES)
	$(CXX) $(CXXFLAGS) -o $(SIMULATOR_TEST_TARGET) $(SIMULATOR_TEST_SOURCES)

# Build all tests
tests: $(TEST_TARGET) $(TECHNICAL_TEST_TARGET) $(PORTFOLIO_TEST_TARGET) $(SIMULATOR_TEST_TARGET)

# Run the main program
run: $(MAIN_TARGET)
	./$(MAIN_TARGET)

# Run all tests
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# Run individual test suites
test-technical: $(TECHNICAL_TEST_TARGET)
	./$(TECHNICAL_TEST_TARGET)

test-portfolio: $(PORTFOLIO_TEST_TARGET)
	./$(PORTFOLIO_TEST_TARGET)

test-simulator: $(SIMULATOR_TEST_TARGET)
	./$(SIMULATOR_TEST_TARGET)

# Clean build files
clean:
	rm -f $(MAIN_TARGET) $(TEST_TARGET) $(TECHNICAL_TEST_TARGET) $(PORTFOLIO_TEST_TARGET) $(SIMULATOR_TEST_TARGET)
	rm -rf $(BUILD_DIR)

# Install dependencies (for Ubuntu/Debian)
install-deps:
	sudo apt-get update
	sudo apt-get install -y g++ make

# Install dependencies (for CentOS/RHEL/Fedora)
install-deps-rpm:
	sudo yum install -y gcc-c++ make

# Install dependencies (for macOS with Homebrew)
install-deps-mac:
	brew install gcc

# Show project structure
structure:
	@echo "Project Structure:"
	@echo "├── include/"
	@echo "│   ├── Stock.h"
	@echo "│   ├── Portfolio.h"
	@echo "│   ├── TechnicalIndicators.h"
	@echo "│   └── TradingSimulator.h"
	@echo "├── src/"
	@echo "│   ├── main.cpp"
	@echo "│   ├── Stock.cpp"
	@echo "│   ├── Portfolio.cpp"
	@echo "│   ├── TechnicalIndicators.cpp"
	@echo "│   └── TradingSimulator.cpp"
	@echo "├── tests/"
	@echo "│   ├── TestFramework.h"
	@echo "│   ├── TestFramework.cpp"
	@echo "│   ├── TestRunner.cpp"
	@echo "│   ├── TestTechnicalIndicators.cpp"
	@echo "│   ├── TestPortfolio.cpp"
	@echo "│   └── TestTradingSimulator.cpp"
	@echo "├── Makefile"
	@echo "└── README.md"

# Help target
help:
	@echo "Available targets:"
	@echo "  all              - Build the main executable (default)"
	@echo "  tests            - Build all test executables"
	@echo "  test             - Run comprehensive test suite"
	@echo "  test-technical   - Run technical indicators tests"
	@echo "  test-portfolio   - Run portfolio tests"
	@echo "  test-simulator   - Run trading simulator tests"
	@echo "  run              - Build and run the main program"
	@echo "  clean            - Remove all build files"
	@echo "  structure        - Show project structure"
	@echo "  help             - Show this help message"
	@echo "  install-deps     - Install dependencies (Ubuntu/Debian)"
	@echo "  install-deps-rpm - Install dependencies (CentOS/RHEL/Fedora)"
	@echo "  install-deps-mac - Install dependencies (macOS)"

.PHONY: all tests test test-technical test-portfolio test-simulator run clean structure help install-deps install-deps-rpm install-deps-mac
