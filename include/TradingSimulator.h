#ifndef TRADING_SIMULATOR_H
#define TRADING_SIMULATOR_H

#include "Stock.h"
#include "Portfolio.h"
#include <string>
#include <vector>

class TradingSimulator {
private:
    std::vector<Stock> stocks;
    Portfolio portfolio;
    std::string selectedStock;
    
    // Helper functions
    Stock* findStock(const std::string& symbol);
    void clearScreen();
    void pauseScreen();
    
public:
    TradingSimulator();
    
    // Core functionality
    void initializeStocks();
    void displayMainMenu();
    void depositMoney();
    void viewStockList();
    void selectStock();
    void showMovingAverage();
    void showRSI();
    void showSupportResistance();
    void buyStock();
    void sellStock();
    void showSuggestion();
    void run();
    
    // Getters for testing
    const std::vector<Stock>& getStocks() const { return stocks; }
    const Portfolio& getPortfolio() const { return portfolio; }
    std::string getSelectedStock() const { return selectedStock; }
    
    // Setters for testing
    void setSelectedStock(const std::string& symbol) { selectedStock = symbol; }
    void setPortfolioBalance(double balance) { portfolio.balance = balance; }
};

#endif // TRADING_SIMULATOR_H

