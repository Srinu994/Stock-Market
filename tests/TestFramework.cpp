#include "TestFramework.h"
#include <cmath>
#include <iomanip>

int TestFramework::totalTests = 0;
int TestFramework::passedTests = 0;
int TestFramework::failedTests = 0;
std::vector<std::string> TestFramework::failedTestNames;

void TestFramework::assertTrue(bool condition, const std::string& testName) {
    totalTests++;
    if (condition) {
        passedTests++;
        std::cout << "✓ PASS: " << testName << std::endl;
    } else {
        failedTests++;
        failedTestNames.push_back(testName);
        std::cout << "✗ FAIL: " << testName << " - Expected true but got false" << std::endl;
    }
}

void TestFramework::assertFalse(bool condition, const std::string& testName) {
    totalTests++;
    if (!condition) {
        passedTests++;
        std::cout << "✓ PASS: " << testName << std::endl;
    } else {
        failedTests++;
        failedTestNames.push_back(testName);
        std::cout << "✗ FAIL: " << testName << " - Expected false but got true" << std::endl;
    }
}

void TestFramework::assertEquals(int expected, int actual, const std::string& testName) {
    totalTests++;
    if (expected == actual) {
        passedTests++;
        std::cout << "✓ PASS: " << testName << std::endl;
    } else {
        failedTests++;
        failedTestNames.push_back(testName);
        std::cout << "✗ FAIL: " << testName << " - Expected " << expected << " but got " << actual << std::endl;
    }
}

void TestFramework::assertEquals(double expected, double actual, double tolerance, const std::string& testName) {
    totalTests++;
    if (std::abs(expected - actual) <= tolerance) {
        passedTests++;
        std::cout << "✓ PASS: " << testName << std::endl;
    } else {
        failedTests++;
        failedTestNames.push_back(testName);
        std::cout << "✗ FAIL: " << testName << " - Expected " << expected << " but got " << actual << std::endl;
    }
}

void TestFramework::assertEquals(const std::string& expected, const std::string& actual, const std::string& testName) {
    totalTests++;
    if (expected == actual) {
        passedTests++;
        std::cout << "✓ PASS: " << testName << std::endl;
    } else {
        failedTests++;
        failedTestNames.push_back(testName);
        std::cout << "✗ FAIL: " << testName << " - Expected '" << expected << "' but got '" << actual << "'" << std::endl;
    }
}

void TestFramework::assertNotNull(void* ptr, const std::string& testName) {
    totalTests++;
    if (ptr != nullptr) {
        passedTests++;
        std::cout << "✓ PASS: " << testName << std::endl;
    } else {
        failedTests++;
        failedTestNames.push_back(testName);
        std::cout << "✗ FAIL: " << testName << " - Expected non-null pointer but got null" << std::endl;
    }
}

void TestFramework::assertNull(void* ptr, const std::string& testName) {
    totalTests++;
    if (ptr == nullptr) {
        passedTests++;
        std::cout << "✓ PASS: " << testName << std::endl;
    } else {
        failedTests++;
        failedTestNames.push_back(testName);
        std::cout << "✗ FAIL: " << testName << " - Expected null pointer but got non-null" << std::endl;
    }
}

void TestFramework::printSummary() {
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "TEST SUMMARY" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    std::cout << "Total Tests: " << totalTests << std::endl;
    std::cout << "Passed: " << passedTests << std::endl;
    std::cout << "Failed: " << failedTests << std::endl;
    
    if (failedTests > 0) {
        std::cout << "\nFailed Tests:" << std::endl;
        for (const auto& testName : failedTestNames) {
            std::cout << "  - " << testName << std::endl;
        }
    }
    
    double passRate = (totalTests > 0) ? (static_cast<double>(passedTests) / totalTests) * 100.0 : 0.0;
    std::cout << "Pass Rate: " << std::fixed << std::setprecision(1) << passRate << "%" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
}

void TestFramework::reset() {
    totalTests = 0;
    passedTests = 0;
    failedTests = 0;
    failedTestNames.clear();
}
