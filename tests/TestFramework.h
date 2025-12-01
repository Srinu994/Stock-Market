#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <iostream>
#include <string>
#include <vector>

class TestFramework {
private:
    static int totalTests;
    static int passedTests;
    static int failedTests;
    static std::vector<std::string> failedTestNames;

public:
    static void assertTrue(bool condition, const std::string& testName);
    static void assertFalse(bool condition, const std::string& testName);
    static void assertEquals(int expected, int actual, const std::string& testName);
    static void assertEquals(double expected, double actual, double tolerance, const std::string& testName);
    static void assertEquals(const std::string& expected, const std::string& actual, const std::string& testName);
    static void assertNotNull(void* ptr, const std::string& testName);
    static void assertNull(void* ptr, const std::string& testName);
    
    static void printSummary();
    static void reset();
};

#define ASSERT_TRUE(condition, testName) TestFramework::assertTrue(condition, testName)
#define ASSERT_FALSE(condition, testName) TestFramework::assertFalse(condition, testName)
#define ASSERT_EQUALS(expected, actual, testName) TestFramework::assertEquals(expected, actual, testName)
#define ASSERT_EQUALS_DOUBLE(expected, actual, tolerance, testName) TestFramework::assertEquals(expected, actual, tolerance, testName)
#define ASSERT_EQUALS_STRING(expected, actual, testName) TestFramework::assertEquals(expected, actual, testName)
#define ASSERT_NOT_NULL(ptr, testName) TestFramework::assertNotNull(ptr, testName)
#define ASSERT_NULL(ptr, testName) TestFramework::assertNull(ptr, testName)

#endif // TEST_FRAMEWORK_H

