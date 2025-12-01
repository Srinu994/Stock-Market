#include "../include/Portfolio.h"
#include "../include/Stock.h"
#include <algorithm>

void Portfolio::addMoney(double amount) {
    if (amount > 0) {
        balance += amount;
    }
}

bool Portfolio::removeMoney(double amount) {
    if (amount > 0 && balance >= amount) {
        balance -= amount;
        return true;
    }
    return false;
}

void Portfolio::addStock(const std::string& symbol, int quantity) {
    if (quantity <= 0) return;
    
    // Check if stock already exists in holdings
    for (auto& holding : holdings) {
        if (holding.first == symbol) {
            holding.second += quantity;
            return;
        }
    }
    
    // Add new stock to holdings
    holdings.push_back({symbol, quantity});
}

bool Portfolio::removeStock(const std::string& symbol, int quantity) {
    if (quantity <= 0) return false;
    
    for (auto& holding : holdings) {
        if (holding.first == symbol) {
            if (holding.second >= quantity) {
                holding.second -= quantity;
                
                // Remove from holdings if no shares left
                if (holding.second == 0) {
                    holdings.erase(
                        std::remove_if(holdings.begin(), holdings.end(),
                                     [](const std::pair<std::string, int>& p) { 
                                         return p.second == 0; 
                                     }),
                        holdings.end()
                    );
                }
                return true;
            }
            return false; // Not enough shares
        }
    }
    return false; // Stock not found
}

int Portfolio::getStockQuantity(const std::string& symbol) const {
    for (const auto& holding : holdings) {
        if (holding.first == symbol) {
            return holding.second;
        }
    }
    return 0;
}

double Portfolio::getTotalValue(const std::vector<Stock>& stocks) const {
    double totalValue = balance;
    
    for (const auto& holding : holdings) {
        for (const auto& stock : stocks) {
            if (stock.symbol == holding.first) {
                totalValue += stock.currentPrice * holding.second;
                break;
            }
        }
    }
    
    return totalValue;
}

