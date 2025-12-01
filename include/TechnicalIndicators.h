#ifndef TECHNICAL_INDICATORS_H
#define TECHNICAL_INDICATORS_H

#include <vector>
#include <utility>
#include <string>

// Technical analysis functions
double calculateRSI(const std::vector<double>& prices);
double calculateMovingAverage(const std::vector<double>& prices, int period);
std::pair<double, double> calculateSupportResistance(const std::vector<double>& prices);
bool isNearPrice(double currentPrice, double targetPrice, double threshold = 0.02);

// Trading suggestion logic
std::string generateTradingSuggestion(const std::vector<double>& prices, double currentPrice);

#endif // TECHNICAL_INDICATORS_H
