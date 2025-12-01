#include "TestFramework.h"
#include "../include/TechnicalIndicators.h"
#include <vector>

void testCalculateRSI() {
    std::cout << "\n=== Testing RSI Calculation ===" << std::endl;
    
    // Test case 1: Increasing prices (should give high RSI)
    std::vector<double> increasingPrices = {100, 101, 102, 103, 104, 105, 106, 107, 108, 109};
    double rsi1 = calculateRSI(increasingPrices);
    ASSERT_TRUE(rsi1 > 70, "RSI should be high for increasing prices");
    
    // Test case 2: Decreasing prices (should give low RSI)
    std::vector<double> decreasingPrices = {109, 108, 107, 106, 105, 104, 103, 102, 101, 100};
    double rsi2 = calculateRSI(decreasingPrices);
    ASSERT_TRUE(rsi2 < 30, "RSI should be low for decreasing prices");
    
    // Test case 3: Mixed prices
    std::vector<double> mixedPrices = {100, 102, 101, 103, 102, 104, 103, 105, 104, 106};
    double rsi3 = calculateRSI(mixedPrices);
    ASSERT_TRUE(rsi3 >= 0 && rsi3 <= 100, "RSI should be between 0 and 100");
    
    // Test case 4: Single price (edge case)
    std::vector<double> singlePrice = {100};
    double rsi4 = calculateRSI(singlePrice);
    ASSERT_EQUALS_DOUBLE(50.0, rsi4, 0.1, "RSI should be 50 for single price");
    
    // Test case 5: Empty vector (edge case)
    std::vector<double> emptyPrices;
    double rsi5 = calculateRSI(emptyPrices);
    ASSERT_EQUALS_DOUBLE(50.0, rsi5, 0.1, "RSI should be 50 for empty vector");
}

void testCalculateMovingAverage() {
    std::cout << "\n=== Testing Moving Average Calculation ===" << std::endl;
    
    // Test case 1: 5-day moving average
    std::vector<double> prices = {100, 101, 102, 103, 104, 105, 106, 107, 108, 109};
    double ma5 = calculateMovingAverage(prices, 5);
    double expectedMA5 = (105 + 106 + 107 + 108 + 109) / 5.0;
    ASSERT_EQUALS_DOUBLE(expectedMA5, ma5, 0.01, "5-day moving average calculation");
    
    // Test case 2: 3-day moving average
    double ma3 = calculateMovingAverage(prices, 3);
    double expectedMA3 = (107 + 108 + 109) / 3.0;
    ASSERT_EQUALS_DOUBLE(expectedMA3, ma3, 0.01, "3-day moving average calculation");
    
    // Test case 3: Period larger than data size
    double ma15 = calculateMovingAverage(prices, 15);
    ASSERT_EQUALS_DOUBLE(109.0, ma15, 0.01, "Moving average with period > data size");
    
    // Test case 4: Single price
    std::vector<double> singlePrice = {100};
    double ma1 = calculateMovingAverage(singlePrice, 5);
    ASSERT_EQUALS_DOUBLE(100.0, ma1, 0.01, "Moving average for single price");
}

void testCalculateSupportResistance() {
    std::cout << "\n=== Testing Support & Resistance Calculation ===" << std::endl;
    
    // Test case 1: Normal price range
    std::vector<double> prices = {100, 105, 95, 110, 98, 108, 92, 112, 96, 106};
    auto [support, resistance] = calculateSupportResistance(prices);
    ASSERT_EQUALS_DOUBLE(92.0, support, 0.01, "Support level calculation");
    ASSERT_EQUALS_DOUBLE(112.0, resistance, 0.01, "Resistance level calculation");
    
    // Test case 2: All same prices
    std::vector<double> samePrices = {100, 100, 100, 100, 100};
    auto [support2, resistance2] = calculateSupportResistance(samePrices);
    ASSERT_EQUALS_DOUBLE(100.0, support2, 0.01, "Support for same prices");
    ASSERT_EQUALS_DOUBLE(100.0, resistance2, 0.01, "Resistance for same prices");
    
    // Test case 3: Empty vector
    std::vector<double> emptyPrices;
    auto [support3, resistance3] = calculateSupportResistance(emptyPrices);
    ASSERT_EQUALS_DOUBLE(0.0, support3, 0.01, "Support for empty vector");
    ASSERT_EQUALS_DOUBLE(0.0, resistance3, 0.01, "Resistance for empty vector");
}

void testIsNearPrice() {
    std::cout << "\n=== Testing Price Proximity ===" << std::endl;
    
    // Test case 1: Price near target (within 2% threshold)
    bool near1 = isNearPrice(100.0, 102.0, 0.02);
    ASSERT_TRUE(near1, "Price should be near target within 2% threshold");
    
    // Test case 2: Price not near target
    bool near2 = isNearPrice(100.0, 110.0, 0.02);
    ASSERT_FALSE(near2, "Price should not be near target outside 2% threshold");
    
    // Test case 3: Price exactly at target
    bool near3 = isNearPrice(100.0, 100.0, 0.02);
    ASSERT_TRUE(near3, "Price should be near target when exactly equal");
    
    // Test case 4: Custom threshold
    bool near4 = isNearPrice(100.0, 105.0, 0.05);
    ASSERT_TRUE(near4, "Price should be near target within 5% threshold");
    
    // Test case 5: Zero target price
    bool near5 = isNearPrice(1.0, 0.0, 0.02);
    ASSERT_FALSE(near5, "Price should not be near zero target");
}

void testGenerateTradingSuggestion() {
    std::cout << "\n=== Testing Trading Suggestion ===" << std::endl;
    
    // Test case 1: Oversold conditions near support
    std::vector<double> oversoldPrices = {100, 99, 98, 97, 96, 95, 94, 93, 92, 91};
    std::string suggestion1 = generateTradingSuggestion(oversoldPrices, 92.0);
    ASSERT_EQUALS_STRING("BUY", suggestion1, "Should suggest BUY for oversold conditions near support");
    
    // Test case 2: Overbought conditions near resistance
    std::vector<double> overboughtPrices = {100, 101, 102, 103, 104, 105, 106, 107, 108, 109};
    std::string suggestion2 = generateTradingSuggestion(overboughtPrices, 108.0);
    ASSERT_EQUALS_STRING("SELL", suggestion2, "Should suggest SELL for overbought conditions near resistance");
    
    // Test case 3: Neutral conditions
    std::vector<double> neutralPrices = {100, 101, 100, 102, 101, 103, 102, 104, 103, 105};
    std::string suggestion3 = generateTradingSuggestion(neutralPrices, 103.0);
    ASSERT_EQUALS_STRING("HOLD", suggestion3, "Should suggest HOLD for neutral conditions");
    
    // Test case 4: Empty prices
    std::vector<double> emptyPrices;
    std::string suggestion4 = generateTradingSuggestion(emptyPrices, 100.0);
    ASSERT_EQUALS_STRING("HOLD", suggestion4, "Should suggest HOLD for empty price data");
}

void runTechnicalIndicatorsTests() {
    std::cout << "Running Technical Indicators Tests..." << std::endl;
    
    testCalculateRSI();
    testCalculateMovingAverage();
    testCalculateSupportResistance();
    testIsNearPrice();
    testGenerateTradingSuggestion();
    
    TestFramework::printSummary();
}

int main() {
    TestFramework::reset();
    runTechnicalIndicatorsTests();
    return 0;
}

