#include "TestFramework.h"
#include "../include/TradingSimulator.h"
#include <vector>

void testTradingSimulatorConstructor() {
    std::cout << "\n=== Testing TradingSimulator Constructor ===" << std::endl;
    
    TradingSimulator simulator;
    
    // Test that stocks are initialized
    const auto& stocks = simulator.getStocks();
    ASSERT_TRUE(stocks.size() > 0, "Simulator should have stocks initialized");
    
    // Test that portfolio is initialized
    const auto& portfolio = simulator.getPortfolio();
    ASSERT_EQUALS_DOUBLE(0.0, portfolio.balance, 0.01, "New simulator should have zero balance");
    ASSERT_TRUE(portfolio.holdings.empty(), "New simulator should have empty holdings");
    
    // Test that no stock is selected initially
    std::string selectedStock = simulator.getSelectedStock();
    ASSERT_TRUE(selectedStock.empty(), "No stock should be selected initially");
}

void testStockInitialization() {
    std::cout << "\n=== Testing Stock Initialization ===" << std::endl;
    
    TradingSimulator simulator;
    const auto& stocks = simulator.getStocks();
    
    // Test that we have the expected number of stocks
    ASSERT_EQUALS(5, static_cast<int>(stocks.size()), "Should have 5 predefined stocks");
    
    // Test that stocks have valid data
    for (const auto& stock : stocks) {
        ASSERT_FALSE(stock.symbol.empty(), "Stock symbol should not be empty");
        ASSERT_FALSE(stock.name.empty(), "Stock name should not be empty");
        ASSERT_TRUE(stock.prices.size() == 10, "Stock should have 10 days of price data");
        ASSERT_TRUE(stock.currentPrice > 0, "Stock current price should be positive");
    }
    
    // Test specific stocks exist
    bool foundAAPL = false, foundGOOGL = false, foundMSFT = false;
    for (const auto& stock : stocks) {
        if (stock.symbol == "AAPL") foundAAPL = true;
        if (stock.symbol == "GOOGL") foundGOOGL = true;
        if (stock.symbol == "MSFT") foundMSFT = true;
    }
    
    ASSERT_TRUE(foundAAPL, "AAPL stock should be present");
    ASSERT_TRUE(foundGOOGL, "GOOGL stock should be present");
    ASSERT_TRUE(foundMSFT, "MSFT stock should be present");
}

void testSetSelectedStock() {
    std::cout << "\n=== Testing Set Selected Stock ===" << std::endl;
    
    TradingSimulator simulator;
    
    // Test setting a valid stock
    simulator.setSelectedStock("AAPL");
    ASSERT_EQUALS_STRING("AAPL", simulator.getSelectedStock(), "Should set selected stock correctly");
    
    // Test changing selected stock
    simulator.setSelectedStock("GOOGL");
    ASSERT_EQUALS_STRING("GOOGL", simulator.getSelectedStock(), "Should change selected stock");
    
    // Test setting empty string
    simulator.setSelectedStock("");
    ASSERT_TRUE(simulator.getSelectedStock().empty(), "Should clear selected stock");
}

void testSetPortfolioBalance() {
    std::cout << "\n=== Testing Set Portfolio Balance ===" << std::endl;
    
    TradingSimulator simulator;
    
    // Test setting positive balance
    simulator.setPortfolioBalance(1000.0);
    ASSERT_EQUALS_DOUBLE(1000.0, simulator.getPortfolio().balance, 0.01, "Should set portfolio balance correctly");
    
    // Test setting zero balance
    simulator.setPortfolioBalance(0.0);
    ASSERT_EQUALS_DOUBLE(0.0, simulator.getPortfolio().balance, 0.01, "Should set zero balance");
    
    // Test setting negative balance (should be allowed for testing)
    simulator.setPortfolioBalance(-500.0);
    ASSERT_EQUALS_DOUBLE(-500.0, simulator.getPortfolio().balance, 0.01, "Should set negative balance for testing");
}

void testStockDataIntegrity() {
    std::cout << "\n=== Testing Stock Data Integrity ===" << std::endl;
    
    TradingSimulator simulator;
    const auto& stocks = simulator.getStocks();
    
    for (const auto& stock : stocks) {
        // Test that current price matches last price in history
        if (!stock.prices.empty()) {
            double lastPrice = stock.prices.back();
            ASSERT_EQUALS_DOUBLE(lastPrice, stock.currentPrice, 0.01, 
                "Current price should match last price in history for " + stock.symbol);
        }
        
        // Test that all prices are positive
        for (double price : stock.prices) {
            ASSERT_TRUE(price > 0, "All prices should be positive for " + stock.symbol);
        }
        
        // Test that prices are in reasonable range (not too high or too low)
        for (double price : stock.prices) {
            ASSERT_TRUE(price > 1.0 && price < 10000.0, 
                "Prices should be in reasonable range for " + stock.symbol);
        }
    }
}

void testPortfolioOperations() {
    std::cout << "\n=== Testing Portfolio Operations ===" << std::endl;
    
    TradingSimulator simulator;
    
    // Test adding money through portfolio
    auto& portfolio = const_cast<Portfolio&>(simulator.getPortfolio());
    portfolio.addMoney(1000.0);
    ASSERT_EQUALS_DOUBLE(1000.0, simulator.getPortfolio().balance, 0.01, "Should add money to portfolio");
    
    // Test adding stocks
    portfolio.addStock("AAPL", 10);
    ASSERT_EQUALS(10, portfolio.getStockQuantity("AAPL"), "Should add stocks to portfolio");
    
    // Test removing money
    bool removed = portfolio.removeMoney(300.0);
    ASSERT_TRUE(removed, "Should successfully remove money");
    ASSERT_EQUALS_DOUBLE(700.0, simulator.getPortfolio().balance, 0.01, "Balance should be reduced");
    
    // Test removing stocks
    bool stockRemoved = portfolio.removeStock("AAPL", 5);
    ASSERT_TRUE(stockRemoved, "Should successfully remove stocks");
    ASSERT_EQUALS(5, portfolio.getStockQuantity("AAPL"), "Stock quantity should be reduced");
}

void testStockPriceConsistency() {
    std::cout << "\n=== Testing Stock Price Consistency ===" << std::endl;
    
    TradingSimulator simulator;
    const auto& stocks = simulator.getStocks();
    
    for (const auto& stock : stocks) {
        // Test that price history is not empty
        ASSERT_TRUE(stock.prices.size() == 10, "Price history should have exactly 10 days for " + stock.symbol);
        
        // Test that prices are not all the same (some variation expected)
        bool allSame = true;
        double firstPrice = stock.prices[0];
        for (double price : stock.prices) {
            if (std::abs(price - firstPrice) > 0.01) {
                allSame = false;
                break;
            }
        }
        ASSERT_FALSE(allSame, "Prices should have some variation for " + stock.symbol);
        
        // Test that prices are in ascending or descending order (not random)
        bool ascending = true, descending = true;
        for (size_t i = 1; i < stock.prices.size(); ++i) {
            if (stock.prices[i] <= stock.prices[i-1]) ascending = false;
            if (stock.prices[i] >= stock.prices[i-1]) descending = false;
        }
        ASSERT_TRUE(ascending || descending, "Prices should show some trend for " + stock.symbol);
    }
}

void runTradingSimulatorTests() {
    std::cout << "Running TradingSimulator Tests..." << std::endl;
    
    testTradingSimulatorConstructor();
    testStockInitialization();
    testSetSelectedStock();
    testSetPortfolioBalance();
    testStockDataIntegrity();
    testPortfolioOperations();
    testStockPriceConsistency();
    
    TestFramework::printSummary();
}

int main() {
    TestFramework::reset();
    runTradingSimulatorTests();
    return 0;
}

