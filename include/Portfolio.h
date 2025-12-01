#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include <string>
#include <vector>
#include <utility>
#include "Stock.h"

// Structure to hold user portfolio
struct Portfolio {
    double balance;
    std::vector<std::pair<std::string, int>> holdings;  // stock symbol and quantity
    
    // Constructor
    Portfolio() : balance(0.0) {}
    
    // Methods
    void addMoney(double amount);
    bool removeMoney(double amount);
    void addStock(const std::string& symbol, int quantity);
    bool removeStock(const std::string& symbol, int quantity);
    int getStockQuantity(const std::string& symbol) const;
    double getTotalValue(const std::vector<Stock>& stocks) const;
};

#endif // PORTFOLIO_H
