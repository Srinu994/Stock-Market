#include "TestFramework.h"
#include "../include/Portfolio.h"
#include "../include/Stock.h"
#include <vector>

void testPortfolioConstructor() {
    std::cout << "\n=== Testing Portfolio Constructor ===" << std::endl;
    
    Portfolio portfolio;
    ASSERT_EQUALS_DOUBLE(0.0, portfolio.balance, 0.01, "New portfolio should have zero balance");
    ASSERT_TRUE(portfolio.holdings.empty(), "New portfolio should have empty holdings");
}

void testAddMoney() {
    std::cout << "\n=== Testing Add Money ===" << std::endl;
    
    Portfolio portfolio;
    
    // Test case 1: Add positive amount
    portfolio.addMoney(1000.0);
    ASSERT_EQUALS_DOUBLE(1000.0, portfolio.balance, 0.01, "Balance should be updated after adding money");
    
    // Test case 2: Add another amount
    portfolio.addMoney(500.0);
    ASSERT_EQUALS_DOUBLE(1500.0, portfolio.balance, 0.01, "Balance should accumulate correctly");
    
    // Test case 3: Add zero amount (should not change balance)
    portfolio.addMoney(0.0);
    ASSERT_EQUALS_DOUBLE(1500.0, portfolio.balance, 0.01, "Adding zero should not change balance");
    
    // Test case 4: Add negative amount (should not change balance)
    portfolio.addMoney(-100.0);
    ASSERT_EQUALS_DOUBLE(1500.0, portfolio.balance, 0.01, "Adding negative amount should not change balance");
}

void testRemoveMoney() {
    std::cout << "\n=== Testing Remove Money ===" << std::endl;
    
    Portfolio portfolio;
    portfolio.addMoney(1000.0);
    
    // Test case 1: Remove valid amount
    bool result1 = portfolio.removeMoney(300.0);
    ASSERT_TRUE(result1, "Should successfully remove valid amount");
    ASSERT_EQUALS_DOUBLE(700.0, portfolio.balance, 0.01, "Balance should be reduced correctly");
    
    // Test case 2: Remove more than available
    bool result2 = portfolio.removeMoney(1000.0);
    ASSERT_FALSE(result2, "Should fail to remove more than available");
    ASSERT_EQUALS_DOUBLE(700.0, portfolio.balance, 0.01, "Balance should remain unchanged");
    
    // Test case 3: Remove exact amount
    bool result3 = portfolio.removeMoney(700.0);
    ASSERT_TRUE(result3, "Should successfully remove exact amount");
    ASSERT_EQUALS_DOUBLE(0.0, portfolio.balance, 0.01, "Balance should be zero");
    
    // Test case 4: Remove from zero balance
    bool result4 = portfolio.removeMoney(100.0);
    ASSERT_FALSE(result4, "Should fail to remove from zero balance");
    ASSERT_EQUALS_DOUBLE(0.0, portfolio.balance, 0.01, "Balance should remain zero");
    
    // Test case 5: Remove negative amount
    bool result5 = portfolio.removeMoney(-100.0);
    ASSERT_FALSE(result5, "Should fail to remove negative amount");
    ASSERT_EQUALS_DOUBLE(0.0, portfolio.balance, 0.01, "Balance should remain unchanged");
}

void testAddStock() {
    std::cout << "\n=== Testing Add Stock ===" << std::endl;
    
    Portfolio portfolio;
    
    // Test case 1: Add new stock
    portfolio.addStock("AAPL", 10);
    ASSERT_EQUALS(10, portfolio.getStockQuantity("AAPL"), "Should add new stock correctly");
    
    // Test case 2: Add more of same stock
    portfolio.addStock("AAPL", 5);
    ASSERT_EQUALS(15, portfolio.getStockQuantity("AAPL"), "Should accumulate stock quantities");
    
    // Test case 3: Add different stock
    portfolio.addStock("GOOGL", 20);
    ASSERT_EQUALS(20, portfolio.getStockQuantity("GOOGL"), "Should add different stock correctly");
    ASSERT_EQUALS(15, portfolio.getStockQuantity("AAPL"), "Existing stock should remain unchanged");
    
    // Test case 4: Add zero quantity
    portfolio.addStock("MSFT", 0);
    ASSERT_EQUALS(0, portfolio.getStockQuantity("MSFT"), "Adding zero quantity should not add stock");
    
    // Test case 5: Add negative quantity
    portfolio.addStock("TSLA", -5);
    ASSERT_EQUALS(0, portfolio.getStockQuantity("TSLA"), "Adding negative quantity should not add stock");
}

void testRemoveStock() {
    std::cout << "\n=== Testing Remove Stock ===" << std::endl;
    
    Portfolio portfolio;
    portfolio.addStock("AAPL", 20);
    portfolio.addStock("GOOGL", 15);
    
    // Test case 1: Remove valid quantity
    bool result1 = portfolio.removeStock("AAPL", 10);
    ASSERT_TRUE(result1, "Should successfully remove valid quantity");
    ASSERT_EQUALS(10, portfolio.getStockQuantity("AAPL"), "Stock quantity should be reduced correctly");
    
    // Test case 2: Remove more than available
    bool result2 = portfolio.removeStock("AAPL", 15);
    ASSERT_FALSE(result2, "Should fail to remove more than available");
    ASSERT_EQUALS(10, portfolio.getStockQuantity("AAPL"), "Stock quantity should remain unchanged");
    
    // Test case 3: Remove exact quantity
    bool result3 = portfolio.removeStock("AAPL", 10);
    ASSERT_TRUE(result3, "Should successfully remove exact quantity");
    ASSERT_EQUALS(0, portfolio.getStockQuantity("AAPL"), "Stock quantity should be zero");
    
    // Test case 4: Remove from non-existent stock
    bool result4 = portfolio.removeStock("MSFT", 5);
    ASSERT_FALSE(result4, "Should fail to remove from non-existent stock");
    
    // Test case 5: Remove zero quantity
    bool result5 = portfolio.removeStock("GOOGL", 0);
    ASSERT_FALSE(result5, "Should fail to remove zero quantity");
    ASSERT_EQUALS(15, portfolio.getStockQuantity("GOOGL"), "Stock quantity should remain unchanged");
    
    // Test case 6: Remove negative quantity
    bool result6 = portfolio.removeStock("GOOGL", -5);
    ASSERT_FALSE(result6, "Should fail to remove negative quantity");
    ASSERT_EQUALS(15, portfolio.getStockQuantity("GOOGL"), "Stock quantity should remain unchanged");
}

void testGetStockQuantity() {
    std::cout << "\n=== Testing Get Stock Quantity ===" << std::endl;
    
    Portfolio portfolio;
    
    // Test case 1: Get quantity of non-existent stock
    ASSERT_EQUALS(0, portfolio.getStockQuantity("AAPL"), "Should return 0 for non-existent stock");
    
    // Test case 2: Get quantity of existing stock
    portfolio.addStock("AAPL", 25);
    ASSERT_EQUALS(25, portfolio.getStockQuantity("AAPL"), "Should return correct quantity for existing stock");
    
    // Test case 3: Get quantity after modification
    portfolio.addStock("AAPL", 10);
    ASSERT_EQUALS(35, portfolio.getStockQuantity("AAPL"), "Should return updated quantity");
    
    // Test case 4: Get quantity after removal
    portfolio.removeStock("AAPL", 15);
    ASSERT_EQUALS(20, portfolio.getStockQuantity("AAPL"), "Should return reduced quantity");
    
    // Test case 5: Get quantity after complete removal
    portfolio.removeStock("AAPL", 20);
    ASSERT_EQUALS(0, portfolio.getStockQuantity("AAPL"), "Should return 0 after complete removal");
}

void testGetTotalValue() {
    std::cout << "\n=== Testing Get Total Value ===" << std::endl;
    
    Portfolio portfolio;
    portfolio.addMoney(1000.0);
    portfolio.addStock("AAPL", 10);
    portfolio.addStock("GOOGL", 5);
    
    std::vector<Stock> stocks = {
        Stock("AAPL", "Apple Inc.", {150.0, 151.0, 152.0, 153.0, 154.0, 155.0, 156.0, 157.0, 158.0, 159.0}, 159.0),
        Stock("GOOGL", "Alphabet Inc.", {2750.0, 2751.0, 2752.0, 2753.0, 2754.0, 2755.0, 2756.0, 2757.0, 2758.0, 2759.0}, 2759.0)
    };
    
    double expectedValue = 1000.0 + (10 * 159.0) + (5 * 2759.0);
    double actualValue = portfolio.getTotalValue(stocks);
    ASSERT_EQUALS_DOUBLE(expectedValue, actualValue, 0.01, "Total value calculation should be correct");
    
    // Test case 2: Portfolio with no stocks
    Portfolio emptyPortfolio;
    emptyPortfolio.addMoney(500.0);
    double emptyValue = emptyPortfolio.getTotalValue(stocks);
    ASSERT_EQUALS_DOUBLE(500.0, emptyValue, 0.01, "Total value should equal balance for empty portfolio");
    
    // Test case 3: Portfolio with stock not in stock list
    Portfolio portfolioWithUnknownStock;
    portfolioWithUnknownStock.addMoney(100.0);
    portfolioWithUnknownStock.addStock("UNKNOWN", 10);
    double unknownValue = portfolioWithUnknownStock.getTotalValue(stocks);
    ASSERT_EQUALS_DOUBLE(100.0, unknownValue, 0.01, "Total value should ignore unknown stocks");
}

void runPortfolioTests() {
    std::cout << "Running Portfolio Tests..." << std::endl;
    
    testPortfolioConstructor();
    testAddMoney();
    testRemoveMoney();
    testAddStock();
    testRemoveStock();
    testGetStockQuantity();
    testGetTotalValue();
    
    TestFramework::printSummary();
}

int main() {
    TestFramework::reset();
    runPortfolioTests();
    return 0;
}

