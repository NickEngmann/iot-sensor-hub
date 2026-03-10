#ifndef UNITY_H
#define UNITY_H

#include <iostream>

#define TEST_ASSERT_TRUE(condition) do { if (!(condition)) { std::cerr << "Test failed: " << #condition << std::endl; exit(1); } } while(0)
#define TEST_ASSERT_FALSE(condition) do { if (condition) { std::cerr << "Test failed: " << #condition << std::endl; exit(1); } } while(0)
#define TEST_ASSERT_EQUAL_INT(expected, actual) do { if ((expected) != (actual)) { std::cerr << "Test failed: " << #expected " == " << #actual << std::endl; exit(1); } } while(0)

#define UNITY_BEGIN() do { std::cout << "Running tests..." << std::endl; }
#define RUN_TEST(test_func) test_func()
#define UNITY_END() do { std::cout << "Tests completed." << std::endl; return 0; }

#endif // UNITY_H
