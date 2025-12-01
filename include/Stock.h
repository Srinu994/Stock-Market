#ifndef STOCK_H
#define STOCK_H

#include <string>
#include <vector>

// Structure to hold stock information
struct Stock {
    std::string symbol;
    std::string name;
    std::vector<double> prices;  // Last 10 days of prices
    double currentPrice;
    
    // Constructor
    Stock(const std::string& sym, const std::string& nm, 
          const std::vector<double>& prc, double current);
    
    // Default constructor
    Stock() : currentPrice(0.0) {}
};

#endif // STOCK_H

