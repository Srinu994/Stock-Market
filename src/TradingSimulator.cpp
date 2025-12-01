#include "../include/TradingSimulator.h"
#include "../include/TechnicalIndicators.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <algorithm>

TradingSimulator::TradingSimulator() : selectedStock("") {
    initializeStocks();
}

void TradingSimulator::initializeStocks() {
    // Initialize with sample stock data (last 10 days of prices)
    stocks = {
        Stock("AAPL", "Apple Inc.", {150.25, 152.30, 151.80, 153.45, 154.20, 155.10, 156.75, 157.40, 158.90, 159.50}, 159.50),
        Stock("GOOGL", "Alphabet Inc.", {2750.00, 2765.50, 2778.90, 2785.20, 2790.10, 2805.75, 2812.30, 2820.45, 2835.60, 2840.25}, 2840.25),
        Stock("MSFT", "Microsoft Corp.", {320.50, 322.75, 324.10, 325.80, 327.45, 328.90, 330.25, 331.60, 333.20, 334.75}, 334.75),
        Stock("TSLA", "Tesla Inc.", {850.00, 865.50, 878.90, 885.20, 890.10, 905.75, 912.30, 920.45, 935.60, 940.25}, 940.25),
        Stock("AMZN", "Amazon.com Inc.", {3300.00, 3325.50, 3338.90, 3345.20, 3350.10, 3365.75, 3372.30, 3380.45, 3395.60, 3400.25}, 3400.25)
    };
}

Stock* TradingSimulator::findStock(const std::string& symbol) {
    for (auto& stock : stocks) {
        if (stock.symbol == symbol) {
            return &stock;
        }
    }
    return nullptr;
}

void TradingSimulator::displayMainMenu() {
    std::cout << "==========================================\n";
    std::cout << "        STOCK TRADING SIMULATOR\n";
    std::cout << "==========================================\n";
    std::cout << "Current Balance: $" << std::fixed << std::setprecision(2) << portfolio.balance << "\n";
    if (!selectedStock.empty()) {
        std::cout << "Selected Stock: " << selectedStock << "\n";
    }
    std::cout << "==========================================\n";
    std::cout << "1.  Deposit Money\n";
    std::cout << "2.  View Stock List\n";
    std::cout << "3.  Select Stock\n";
    std::cout << "4.  Show Moving Average (MA) for selected stock\n";
    std::cout << "5.  Show RSI for selected stock\n";
    std::cout << "6.  Show Support & Resistance for selected stock\n";
    std::cout << "7.  Buy Stock\n";
    std::cout << "8.  Sell Stock\n";
    std::cout << "9.  Suggestion to Buy/Sell based on MA, RSI, Support & Resistance\n";
    std::cout << "10. Exit\n";
    std::cout << "==========================================\n";
}

void TradingSimulator::depositMoney() {
    clearScreen();
    std::cout << "==========================================\n";
    std::cout << "              DEPOSIT MONEY\n";
    std::cout << "==========================================\n";
    std::cout << "Current Balance: $" << std::fixed << std::setprecision(2) << portfolio.balance << "\n\n";
    
    double amount;
    std::cout << "Enter amount to deposit: $";
    
    if (!(std::cin >> amount) || amount <= 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\nInvalid amount! Please enter a positive number.\n";
        pauseScreen();
        return;
    }
    
    portfolio.addMoney(amount);
    std::cout << "\nSuccessfully deposited $" << std::fixed << std::setprecision(2) << amount << "\n";
    std::cout << "New Balance: $" << std::fixed << std::setprecision(2) << portfolio.balance << "\n";
    pauseScreen();
}

void TradingSimulator::viewStockList() {
    clearScreen();
    std::cout << "==========================================\n";
    std::cout << "              STOCK LIST\n";
    std::cout << "==========================================\n";
    std::cout << std::setw(8) << "Symbol" << std::setw(20) << "Company Name" << std::setw(15) << "Current Price" << "\n";
    std::cout << "------------------------------------------------\n";
    
    for (const auto& stock : stocks) {
        std::cout << std::setw(8) << stock.symbol 
                 << std::setw(20) << stock.name 
                 << std::setw(15) << "$" << std::fixed << std::setprecision(2) << stock.currentPrice << "\n";
    }
    
    std::cout << "\n";
    pauseScreen();
}

void TradingSimulator::selectStock() {
    clearScreen();
    std::cout << "==========================================\n";
    std::cout << "              SELECT STOCK\n";
    std::cout << "==========================================\n";
    
    // Display available stocks
    for (size_t i = 0; i < stocks.size(); ++i) {
        std::cout << (i + 1) << ". " << stocks[i].symbol << " - " << stocks[i].name << "\n";
    }
    
    int choice;
    std::cout << "\nEnter your choice (1-" << stocks.size() << "): ";
    
    if (!(std::cin >> choice) || choice < 1 || choice > static_cast<int>(stocks.size())) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\nInvalid choice!\n";
        pauseScreen();
        return;
    }
    
    selectedStock = stocks[choice - 1].symbol;
    std::cout << "\nSelected stock: " << selectedStock << " - " << stocks[choice - 1].name << "\n";
    pauseScreen();
}

void TradingSimulator::showMovingAverage() {
    clearScreen();
    std::cout << "==========================================\n";
    std::cout << "              MOVING AVERAGE\n";
    std::cout << "==========================================\n";
    
    if (selectedStock.empty()) {
        std::cout << "Please select a stock first (Option 3).\n";
        pauseScreen();
        return;
    }
    
    Stock* stock = findStock(selectedStock);
    if (stock == nullptr) {
        std::cout << "Selected stock not found!\n";
        pauseScreen();
        return;
    }
    
    double ma = calculateMovingAverage(stock->prices, 5);
    
    std::cout << "Stock: " << stock->symbol << " - " << stock->name << "\n";
    std::cout << "Current Price: $" << std::fixed << std::setprecision(2) << stock->currentPrice << "\n";
    std::cout << "5-Day Moving Average: $" << std::fixed << std::setprecision(2) << ma << "\n";
    
    if (stock->currentPrice > ma) {
        std::cout << "Current price is ABOVE the moving average (Bullish)\n";
    } else if (stock->currentPrice < ma) {
        std::cout << "Current price is BELOW the moving average (Bearish)\n";
    } else {
        std::cout << "Current price is AT the moving average (Neutral)\n";
    }
    
    std::cout << "\n";
    pauseScreen();
}

void TradingSimulator::showRSI() {
    clearScreen();
    std::cout << "==========================================\n";
    std::cout << "                    RSI\n";
    std::cout << "==========================================\n";
    
    if (selectedStock.empty()) {
        std::cout << "Please select a stock first (Option 3).\n";
        pauseScreen();
        return;
    }
    
    Stock* stock = findStock(selectedStock);
    if (stock == nullptr) {
        std::cout << "Selected stock not found!\n";
        pauseScreen();
        return;
    }
    
    double rsi = calculateRSI(stock->prices);
    
    std::cout << "Stock: " << stock->symbol << " - " << stock->name << "\n";
    std::cout << "Current Price: $" << std::fixed << std::setprecision(2) << stock->currentPrice << "\n";
    std::cout << "RSI (14-period): " << std::fixed << std::setprecision(2) << rsi << "\n";
    
    if (rsi > 70) {
        std::cout << "RSI indicates OVERBOUGHT conditions (Bearish)\n";
    } else if (rsi < 30) {
        std::cout << "RSI indicates OVERSOLD conditions (Bullish)\n";
    } else {
        std::cout << "RSI indicates NEUTRAL conditions\n";
    }
    
    std::cout << "\n";
    pauseScreen();
}

void TradingSimulator::showSupportResistance() {
    clearScreen();
    std::cout << "==========================================\n";
    std::cout << "          SUPPORT & RESISTANCE\n";
    std::cout << "==========================================\n";
    
    if (selectedStock.empty()) {
        std::cout << "Please select a stock first (Option 3).\n";
        pauseScreen();
        return;
    }
    
    Stock* stock = findStock(selectedStock);
    if (stock == nullptr) {
        std::cout << "Selected stock not found!\n";
        pauseScreen();
        return;
    }
    
    std::pair<double, double> supportResistance = calculateSupportResistance(stock->prices);
    double support = supportResistance.first;
    double resistance = supportResistance.second;
    
    std::cout << "Stock: " << stock->symbol << " - " << stock->name << "\n";
    std::cout << "Current Price: $" << std::fixed << std::setprecision(2) << stock->currentPrice << "\n";
    std::cout << "Support Level: $" << std::fixed << std::setprecision(2) << support << "\n";
    std::cout << "Resistance Level: $" << std::fixed << std::setprecision(2) << resistance << "\n";
    
    if (isNearPrice(stock->currentPrice, support)) {
        std::cout << "Current price is near SUPPORT level (Potential buy opportunity)\n";
    } else if (isNearPrice(stock->currentPrice, resistance)) {
        std::cout << "Current price is near RESISTANCE level (Potential sell opportunity)\n";
    } else {
        std::cout << "Current price is in the middle range\n";
    }
    
    std::cout << "\n";
    pauseScreen();
}

void TradingSimulator::buyStock() {
    clearScreen();
    std::cout << "==========================================\n";
    std::cout << "                BUY STOCK\n";
    std::cout << "==========================================\n";
    
    if (selectedStock.empty()) {
        std::cout << "Please select a stock first (Option 3).\n";
        pauseScreen();
        return;
    }
    
    Stock* stock = findStock(selectedStock);
    if (stock == nullptr) {
        std::cout << "Selected stock not found!\n";
        pauseScreen();
        return;
    }
    
    std::cout << "Stock: " << stock->symbol << " - " << stock->name << "\n";
    std::cout << "Current Price: $" << std::fixed << std::setprecision(2) << stock->currentPrice << "\n";
    std::cout << "Available Balance: $" << std::fixed << std::setprecision(2) << portfolio.balance << "\n\n";
    
    int quantity;
    std::cout << "Enter number of shares to buy: ";
    
    if (!(std::cin >> quantity) || quantity <= 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\nInvalid quantity! Please enter a positive number.\n";
        pauseScreen();
        return;
    }
    
    double totalCost = stock->currentPrice * quantity;
    
    if (totalCost > portfolio.balance) {
        std::cout << "\nInsufficient balance! You need $" << std::fixed << std::setprecision(2) << totalCost 
                 << " but have $" << std::fixed << std::setprecision(2) << portfolio.balance << "\n";
        pauseScreen();
        return;
    }
    
    // Confirm transaction
    std::cout << "\nTransaction Summary:\n";
    std::cout << "Shares: " << quantity << "\n";
    std::cout << "Price per share: $" << std::fixed << std::setprecision(2) << stock->currentPrice << "\n";
    std::cout << "Total cost: $" << std::fixed << std::setprecision(2) << totalCost << "\n";
    std::cout << "\nConfirm purchase? (y/n): ";
    
    char confirm;
    std::cin >> confirm;
    
    if (std::tolower(confirm) == 'y') {
        portfolio.removeMoney(totalCost);
        portfolio.addStock(selectedStock, quantity);
        
        std::cout << "\nPurchase successful!\n";
        std::cout << "New Balance: $" << std::fixed << std::setprecision(2) << portfolio.balance << "\n";
    } else {
        std::cout << "\nPurchase cancelled.\n";
    }
    
    pauseScreen();
}

void TradingSimulator::sellStock() {
    clearScreen();
    std::cout << "==========================================\n";
    std::cout << "               SELL STOCK\n";
    std::cout << "==========================================\n";
    
    if (selectedStock.empty()) {
        std::cout << "Please select a stock first (Option 3).\n";
        pauseScreen();
        return;
    }
    
    Stock* stock = findStock(selectedStock);
    if (stock == nullptr) {
        std::cout << "Selected stock not found!\n";
        pauseScreen();
        return;
    }
    
    int ownedShares = portfolio.getStockQuantity(selectedStock);
    if (ownedShares == 0) {
        std::cout << "You don't own any shares of " << selectedStock << ".\n";
        pauseScreen();
        return;
    }
    
    std::cout << "Stock: " << stock->symbol << " - " << stock->name << "\n";
    std::cout << "Current Price: $" << std::fixed << std::setprecision(2) << stock->currentPrice << "\n";
    std::cout << "Shares Owned: " << ownedShares << "\n";
    std::cout << "Available Balance: $" << std::fixed << std::setprecision(2) << portfolio.balance << "\n\n";
    
    int quantity;
    std::cout << "Enter number of shares to sell: ";
    
    if (!(std::cin >> quantity) || quantity <= 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\nInvalid quantity! Please enter a positive number.\n";
        pauseScreen();
        return;
    }
    
    if (quantity > ownedShares) {
        std::cout << "\nYou only own " << ownedShares << " shares. Cannot sell " << quantity << " shares.\n";
        pauseScreen();
        return;
    }
    
    double totalValue = stock->currentPrice * quantity;
    
    // Confirm transaction
    std::cout << "\nTransaction Summary:\n";
    std::cout << "Shares: " << quantity << "\n";
    std::cout << "Price per share: $" << std::fixed << std::setprecision(2) << stock->currentPrice << "\n";
    std::cout << "Total value: $" << std::fixed << std::setprecision(2) << totalValue << "\n";
    std::cout << "\nConfirm sale? (y/n): ";
    
    char confirm;
    std::cin >> confirm;
    
    if (std::tolower(confirm) == 'y') {
        portfolio.addMoney(totalValue);
        portfolio.removeStock(selectedStock, quantity);
        
        std::cout << "\nSale successful!\n";
        std::cout << "New Balance: $" << std::fixed << std::setprecision(2) << portfolio.balance << "\n";
    } else {
        std::cout << "\nSale cancelled.\n";
    }
    
    pauseScreen();
}

void TradingSimulator::showSuggestion() {
    clearScreen();
    std::cout << "==========================================\n";
    std::cout << "              TRADING SUGGESTION\n";
    std::cout << "==========================================\n";
    
    if (selectedStock.empty()) {
        std::cout << "Please select a stock first (Option 3).\n";
        pauseScreen();
        return;
    }
    
    Stock* stock = findStock(selectedStock);
    if (stock == nullptr) {
        std::cout << "Selected stock not found!\n";
        pauseScreen();
        return;
    }
    
    std::string suggestion = generateTradingSuggestion(stock->prices, stock->currentPrice);
    
    std::cout << "Stock: " << stock->symbol << " - " << stock->name << "\n";
    std::cout << "Current Price: $" << std::fixed << std::setprecision(2) << stock->currentPrice << "\n\n";
    
    std::cout << "SUGGESTION: " << suggestion << "\n";
    
    std::cout << "\n";
    pauseScreen();
}

void TradingSimulator::run() {
    int choice;
    
    do {
        clearScreen();
        displayMainMenu();
        
        std::cout << "\nEnter your choice (1-10): ";
        
        // Input validation
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\nInvalid input! Please enter a number between 1-10.\n";
            pauseScreen();
            continue;
        }
        
        switch (choice) {
            case 1:
                depositMoney();
                break;
            case 2:
                viewStockList();
                break;
            case 3:
                selectStock();
                break;
            case 4:
                showMovingAverage();
                break;
            case 5:
                showRSI();
                break;
            case 6:
                showSupportResistance();
                break;
            case 7:
                buyStock();
                break;
            case 8:
                sellStock();
                break;
            case 9:
                showSuggestion();
                break;
            case 10:
                std::cout << "\nThank you for using Stock Trading Simulator!\n";
                break;
            default:
                std::cout << "\nInvalid choice! Please enter a number between 1-10.\n";
                pauseScreen();
        }
        
    } while (choice != 10);
}

void TradingSimulator::clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void TradingSimulator::pauseScreen() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}
