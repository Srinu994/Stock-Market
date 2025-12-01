#include "TestFramework.h"
#include "../include/TechnicalIndicators.h"
#include "../include/Portfolio.h"
#include "../include/Stock.h"
#include "../include/TradingSimulator.h"
#include <iostream>
#include <vector>

// Forward declarations of test functions
void runTechnicalIndicatorsTests();
void runPortfolioTests();
void runTradingSimulatorTests();

void runAllTests() {
    std::cout << "==========================================" << std::endl;
    std::cout << "        STOCK TRADING SIMULATOR" << std::endl;
    std::cout << "           COMPREHENSIVE TESTS" << std::endl;
    std::cout << "==========================================" << std::endl;
    
    // Reset test framework
    TestFramework::reset();
    
    // Run all test suites
    runTechnicalIndicatorsTests();
    runPortfolioTests();
    runTradingSimulatorTests();
    
    // Print final summary
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "           FINAL TEST SUMMARY" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    TestFramework::printSummary();
}

void runTechnicalIndicatorsTests() {
    std::cout << "\n" << std::string(50, '-') << std::endl;
    std::cout << "TECHNICAL INDICATORS TESTS" << std::endl;
    std::cout << std::string(50, '-') << std::endl;
    
    // Test RSI
    std::cout << "\n--- Testing RSI Calculation ---" << std::endl;
    std::vector<double> increasingPrices = {100, 101, 102, 103, 104, 105, 106, 107, 108, 109};
    double rsi1 = calculateRSI(increasingPrices);
    ASSERT_TRUE(rsi1 > 70, "RSI should be high for increasing prices");
    
    std::vector<double> decreasingPrices = {109, 108, 107, 106, 105, 104, 103, 102, 101, 100};
    double rsi2 = calculateRSI(decreasingPrices);
    ASSERT_TRUE(rsi2 < 30, "RSI should be low for decreasing prices");
    
    // Test Moving Average
    std::cout << "\n--- Testing Moving Average ---" << std::endl;
    std::vector<double> prices = {100, 101, 102, 103, 104, 105, 106, 107, 108, 109};
    double ma5 = calculateMovingAverage(prices, 5);
    double expectedMA5 = (105 + 106 + 107 + 108 + 109) / 5.0;
    ASSERT_EQUALS_DOUBLE(expectedMA5, ma5, 0.01, "5-day moving average calculation");
    
    // Test Support & Resistance
    std::cout << "\n--- Testing Support & Resistance ---" << std::endl;
    std::vector<double> priceRange = {100, 105, 95, 110, 98, 108, 92, 112, 96, 106};
    std::pair<double, double> supportResistance = calculateSupportResistance(priceRange);
    double support = supportResistance.first;
    double resistance = supportResistance.second;
    ASSERT_EQUALS_DOUBLE(92.0, support, 0.01, "Support level calculation");
    ASSERT_EQUALS_DOUBLE(112.0, resistance, 0.01, "Resistance level calculation");
    
    // Test Price Proximity
    std::cout << "\n--- Testing Price Proximity ---" << std::endl;
    bool near1 = isNearPrice(100.0, 102.0, 0.02);
    ASSERT_TRUE(near1, "Price should be near target within 2% threshold");
    
    bool near2 = isNearPrice(100.0, 110.0, 0.02);
    ASSERT_FALSE(near2, "Price should not be near target outside 2% threshold");
    
    // Test Trading Suggestion
    std::cout << "\n--- Testing Trading Suggestion ---" << std::endl;
    std::vector<double> oversoldPrices = {100, 99, 98, 97, 96, 95, 94, 93, 92, 91};
    std::string suggestion1 = generateTradingSuggestion(oversoldPrices, 92.0);
    ASSERT_EQUALS_STRING("BUY", suggestion1, "Should suggest BUY for oversold conditions near support");
    
    std::vector<double> overboughtPrices = {100, 101, 102, 103, 104, 105, 106, 107, 108, 109};
    std::string suggestion2 = generateTradingSuggestion(overboughtPrices, 108.0);
    ASSERT_EQUALS_STRING("SELL", suggestion2, "Should suggest SELL for overbought conditions near resistance");
}

void runPortfolioTests() {
    std::cout << "\n" << std::string(50, '-') << std::endl;
    std::cout << "PORTFOLIO TESTS" << std::endl;
    std::cout << std::string(50, '-') << std::endl;
    
    // Test Portfolio Constructor
    std::cout << "\n--- Testing Portfolio Constructor ---" << std::endl;
    Portfolio portfolio;
    ASSERT_EQUALS_DOUBLE(0.0, portfolio.balance, 0.01, "New portfolio should have zero balance");
    ASSERT_TRUE(portfolio.holdings.empty(), "New portfolio should have empty holdings");
    
    // Test Add Money
    std::cout << "\n--- Testing Add Money ---" << std::endl;
    portfolio.addMoney(1000.0);
    ASSERT_EQUALS_DOUBLE(1000.0, portfolio.balance, 0.01, "Balance should be updated after adding money");
    
    portfolio.addMoney(500.0);
    ASSERT_EQUALS_DOUBLE(1500.0, portfolio.balance, 0.01, "Balance should accumulate correctly");
    
    // Test Remove Money
    std::cout << "\n--- Testing Remove Money ---" << std::endl;
    bool result1 = portfolio.removeMoney(300.0);
    ASSERT_TRUE(result1, "Should successfully remove valid amount");
    ASSERT_EQUALS_DOUBLE(1200.0, portfolio.balance, 0.01, "Balance should be reduced correctly");
    
    bool result2 = portfolio.removeMoney(2000.0);
    ASSERT_FALSE(result2, "Should fail to remove more than available");
    ASSERT_EQUALS_DOUBLE(1200.0, portfolio.balance, 0.01, "Balance should remain unchanged");
    
    // Test Add Stock
    std::cout << "\n--- Testing Add Stock ---" << std::endl;
    portfolio.addStock("AAPL", 10);
    ASSERT_EQUALS(10, portfolio.getStockQuantity("AAPL"), "Should add new stock correctly");
    
    portfolio.addStock("AAPL", 5);
    ASSERT_EQUALS(15, portfolio.getStockQuantity("AAPL"), "Should accumulate stock quantities");
    
    // Test Remove Stock
    std::cout << "\n--- Testing Remove Stock ---" << std::endl;
    bool stockResult1 = portfolio.removeStock("AAPL", 10);
    ASSERT_TRUE(stockResult1, "Should successfully remove valid quantity");
    ASSERT_EQUALS(5, portfolio.getStockQuantity("AAPL"), "Stock quantity should be reduced correctly");
    
    bool stockResult2 = portfolio.removeStock("AAPL", 10);
    ASSERT_FALSE(stockResult2, "Should fail to remove more than available");
    ASSERT_EQUALS(5, portfolio.getStockQuantity("AAPL"), "Stock quantity should remain unchanged");
    
    // Test Get Total Value
    std::cout << "\n--- Testing Get Total Value ---" << std::endl;
    portfolio.addStock("GOOGL", 5);
    std::vector<Stock> stocks = {
        Stock("AAPL", "Apple Inc.", {150.0, 151.0, 152.0, 153.0, 154.0, 155.0, 156.0, 157.0, 158.0, 159.0}, 159.0),
        Stock("GOOGL", "Alphabet Inc.", {2750.0, 2751.0, 2752.0, 2753.0, 2754.0, 2755.0, 2756.0, 2757.0, 2758.0, 2759.0}, 2759.0)
    };
    double expectedValue = 1200.0 + (5 * 159.0) + (5 * 2759.0);
    double actualValue = portfolio.getTotalValue(stocks);
    ASSERT_EQUALS_DOUBLE(expectedValue, actualValue, 0.01, "Total value calculation should be correct");
}

void runTradingSimulatorTests() {
    std::cout << "\n" << std::string(50, '-') << std::endl;
    std::cout << "TRADING SIMULATOR TESTS" << std::endl;
    std::cout << std::string(50, '-') << std::endl;
    
    // Test Constructor
    std::cout << "\n--- Testing TradingSimulator Constructor ---" << std::endl;
    TradingSimulator simulator;
    const auto& stocks = simulator.getStocks();
    ASSERT_TRUE(stocks.size() > 0, "Simulator should have stocks initialized");
    
    const auto& portfolio = simulator.getPortfolio();
    ASSERT_EQUALS_DOUBLE(0.0, portfolio.balance, 0.01, "New simulator should have zero balance");
    ASSERT_TRUE(portfolio.holdings.empty(), "New simulator should have empty holdings");
    
    // Test Stock Initialization
    std::cout << "\n--- Testing Stock Initialization ---" << std::endl;
    ASSERT_EQUALS(5, static_cast<int>(stocks.size()), "Should have 5 predefined stocks");
    
    bool foundAAPL = false, foundGOOGL = false, foundMSFT = false;
    for (const auto& stock : stocks) {
        ASSERT_FALSE(stock.symbol.empty(), "Stock symbol should not be empty");
        ASSERT_FALSE(stock.name.empty(), "Stock name should not be empty");
        ASSERT_TRUE(stock.prices.size() == 10, "Stock should have 10 days of price data");
        ASSERT_TRUE(stock.currentPrice > 0, "Stock current price should be positive");
        
        if (stock.symbol == "AAPL") foundAAPL = true;
        if (stock.symbol == "GOOGL") foundGOOGL = true;
        if (stock.symbol == "MSFT") foundMSFT = true;
    }
    
    ASSERT_TRUE(foundAAPL, "AAPL stock should be present");
    ASSERT_TRUE(foundGOOGL, "GOOGL stock should be present");
    ASSERT_TRUE(foundMSFT, "MSFT stock should be present");
    
    // Test Set Selected Stock
    std::cout << "\n--- Testing Set Selected Stock ---" << std::endl;
    simulator.setSelectedStock("AAPL");
    ASSERT_EQUALS_STRING("AAPL", simulator.getSelectedStock(), "Should set selected stock correctly");
    
    simulator.setSelectedStock("GOOGL");
    ASSERT_EQUALS_STRING("GOOGL", simulator.getSelectedStock(), "Should change selected stock");
    
    // Test Set Portfolio Balance
    std::cout << "\n--- Testing Set Portfolio Balance ---" << std::endl;
    simulator.setPortfolioBalance(1000.0);
    ASSERT_EQUALS_DOUBLE(1000.0, simulator.getPortfolio().balance, 0.01, "Should set portfolio balance correctly");
    
    // Test Stock Data Integrity
    std::cout << "\n--- Testing Stock Data Integrity ---" << std::endl;
    for (const auto& stock : stocks) {
        if (!stock.prices.empty()) {
            double lastPrice = stock.prices.back();
            ASSERT_EQUALS_DOUBLE(lastPrice, stock.currentPrice, 0.01, 
                "Current price should match last price in history for " + stock.symbol);
        }
        
        for (double price : stock.prices) {
            ASSERT_TRUE(price > 0, "All prices should be positive for " + stock.symbol);
            ASSERT_TRUE(price > 1.0 && price < 10000.0, 
                "Prices should be in reasonable range for " + stock.symbol);
        }
    }
}

int main() {
    runAllTests();
    return 0;
}
