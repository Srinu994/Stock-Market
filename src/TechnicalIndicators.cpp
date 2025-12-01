#include "../include/TechnicalIndicators.h"
#include <algorithm>
#include <cmath>
#include <numeric>

double calculateRSI(const std::vector<double>& prices) {
    if (prices.size() < 2) return 50.0;
    
    std::vector<double> gains, losses;
    
    for (size_t i = 1; i < prices.size(); ++i) {
        double change = prices[i] - prices[i-1];
        if (change > 0) {
            gains.push_back(change);
            losses.push_back(0);
        } else {
            gains.push_back(0);
            losses.push_back(-change);
        }
    }
    
    if (gains.empty()) return 50.0;
    
    // Calculate average gain and loss (simple average for approximation)
    double avgGain = 0, avgLoss = 0;
    for (double gain : gains) avgGain += gain;
    for (double loss : losses) avgLoss += loss;
    
    avgGain /= gains.size();
    avgLoss /= losses.size();
    
    if (avgLoss == 0) return 100.0;
    
    double rs = avgGain / avgLoss;
    double rsi = 100 - (100 / (1 + rs));
    
    return rsi;
}

double calculateMovingAverage(const std::vector<double>& prices, int period) {
    if (prices.size() < static_cast<size_t>(period)) return prices.back();
    
    double sum = 0;
    for (size_t i = prices.size() - static_cast<size_t>(period); i < prices.size(); ++i) {
        sum += prices[i];
    }
    
    return sum / period;
}

std::pair<double, double> calculateSupportResistance(const std::vector<double>& prices) {
    if (prices.empty()) return {0, 0};
    
    double minPrice = *std::min_element(prices.begin(), prices.end());
    double maxPrice = *std::max_element(prices.begin(), prices.end());
    
    return {minPrice, maxPrice};
}

bool isNearPrice(double currentPrice, double targetPrice, double threshold) {
    double difference = std::abs(currentPrice - targetPrice);
    return difference <= (targetPrice * threshold);
}

std::string generateTradingSuggestion(const std::vector<double>& prices, double currentPrice) {
    if (prices.empty()) return "HOLD";
    
    double rsi = calculateRSI(prices);
    std::pair<double, double> supportResistance = calculateSupportResistance(prices);
    double support = supportResistance.first;
    double resistance = supportResistance.second;
    double ma = calculateMovingAverage(prices, 5);
    
    bool nearSupport = isNearPrice(currentPrice, support);
    bool nearResistance = isNearPrice(currentPrice, resistance);
    bool oversold = rsi < 30;
    bool overbought = rsi > 70;
    bool aboveMA = currentPrice > ma;
    bool belowMA = currentPrice < ma;
    
    if (nearSupport && oversold) {
        return "BUY";
    } else if (nearResistance && overbought) {
        return "SELL";
    } else if (nearSupport && belowMA) {
        return "BUY";
    } else if (nearResistance && aboveMA) {
        return "SELL";
    } else if (oversold) {
        return "BUY";
    } else if (overbought) {
        return "SELL";
    } else {
        return "HOLD";
    }
}
