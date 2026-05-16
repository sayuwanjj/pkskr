#pragma once

#include <exception>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace testing {

class Test {};

namespace detail {
struct TestCase {
    std::string suite;
    std::string name;
    std::function<void()> body;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

inline int& failures() {
    static int value = 0;
    return value;
}

inline void recordFailure(const char* file, int line, const std::string& message) {
    ++failures();
    std::cerr << file << ':' << line << ": Failure\n" << message << "\n";
}

class Registrar {
public:
    Registrar(std::string suite, std::string name, std::function<void()> body) {
        registry().push_back({std::move(suite), std::move(name), std::move(body)});
    }
};

template <typename A, typename B>
inline bool equals(const A& a, const B& b) {
    return a == b;
}

} // namespace detail

inline void InitGoogleTest(int*, char**) {}

inline int RUN_ALL_TESTS() {
    int failedTests = 0;
    std::cout << "[==========] Running " << detail::registry().size() << " tests.\n";
    for (const auto& test : detail::registry()) {
        const int before = detail::failures();
        std::cout << "[ RUN      ] " << test.suite << '.' << test.name << '\n';
        try {
            test.body();
        } catch (const std::exception& ex) {
            detail::recordFailure(__FILE__, __LINE__, std::string("Unhandled exception: ") + ex.what());
        } catch (...) {
            detail::recordFailure(__FILE__, __LINE__, "Unhandled non-standard exception");
        }
        if (detail::failures() == before) {
            std::cout << "[       OK ] " << test.suite << '.' << test.name << '\n';
        } else {
            ++failedTests;
            std::cout << "[  FAILED  ] " << test.suite << '.' << test.name << '\n';
        }
    }
    std::cout << "[==========] " << detail::registry().size() << " tests ran.\n";
    std::cout << "[  PASSED  ] " << (detail::registry().size() - failedTests) << " tests.\n";
    if (failedTests != 0) {
        std::cout << "[  FAILED  ] " << failedTests << " tests.\n";
    }
    return failedTests == 0 ? 0 : 1;
}

} // namespace testing

#define GTEST_CONCAT_INNER(a, b) a##b
#define GTEST_CONCAT(a, b) GTEST_CONCAT_INNER(a, b)

#define TEST(SuiteName, TestName) \
    static void GTEST_CONCAT(SuiteName##_##TestName##_impl_, __LINE__)(); \
    static ::testing::detail::Registrar GTEST_CONCAT(SuiteName##_##TestName##_registrar_, __LINE__)(#SuiteName, #TestName, GTEST_CONCAT(SuiteName##_##TestName##_impl_, __LINE__)); \
    static void GTEST_CONCAT(SuiteName##_##TestName##_impl_, __LINE__)()

#define EXPECT_TRUE(condition) \
    do { \
        if (!(condition)) { \
            ::testing::detail::recordFailure(__FILE__, __LINE__, std::string("Expected true: ") + #condition); \
        } \
    } while (false)

#define EXPECT_FALSE(condition) EXPECT_TRUE(!(condition))
#define ASSERT_TRUE(condition) \
    do { \
        if (!(condition)) { \
            ::testing::detail::recordFailure(__FILE__, __LINE__, std::string("Expected true: ") + #condition); \
            return; \
        } \
    } while (false)
#define ASSERT_FALSE(condition) ASSERT_TRUE(!(condition))

#define EXPECT_EQ(a, b) \
    do { \
        if (!((a) == (b))) { \
            std::ostringstream gtest_os; \
            gtest_os << "Expected equality of " << #a << " and " << #b; \
            ::testing::detail::recordFailure(__FILE__, __LINE__, gtest_os.str()); \
        } \
    } while (false)

#define ASSERT_EQ(a, b) \
    do { \
        if (!((a) == (b))) { \
            std::ostringstream gtest_os; \
            gtest_os << "Expected equality of " << #a << " and " << #b; \
            ::testing::detail::recordFailure(__FILE__, __LINE__, gtest_os.str()); \
            return; \
        } \
    } while (false)

#define EXPECT_NE(a, b) \
    do { \
        const auto& gtest_a = (a); \
        const auto& gtest_b = (b); \
        if (!(gtest_a != gtest_b)) { \
            std::ostringstream gtest_os; \
            gtest_os << "Expected inequality of " << #a << " and " << #b; \
            ::testing::detail::recordFailure(__FILE__, __LINE__, gtest_os.str()); \
        } \
    } while (false)

#define EXPECT_LT(a, b) EXPECT_TRUE((a) < (b))
#define EXPECT_LE(a, b) EXPECT_TRUE((a) <= (b))
#define EXPECT_GT(a, b) EXPECT_TRUE((a) > (b))
#define EXPECT_GE(a, b) EXPECT_TRUE((a) >= (b))

#define EXPECT_THROW(statement, ExceptionType) \
    do { \
        bool gtest_thrown = false; \
        try { \
            statement; \
        } catch (const ExceptionType&) { \
            gtest_thrown = true; \
        } catch (...) { \
        } \
        if (!gtest_thrown) { \
            ::testing::detail::recordFailure(__FILE__, __LINE__, std::string("Expected exception: ") + #ExceptionType); \
        } \
    } while (false)

#define ASSERT_THROW(statement, ExceptionType) \
    do { \
        bool gtest_thrown = false; \
        try { \
            statement; \
        } catch (const ExceptionType&) { \
            gtest_thrown = true; \
        } catch (...) { \
        } \
        if (!gtest_thrown) { \
            ::testing::detail::recordFailure(__FILE__, __LINE__, std::string("Expected exception: ") + #ExceptionType); \
            return; \
        } \
    } while (false)

#define EXPECT_NO_THROW(statement) \
    do { \
        try { \
            statement; \
        } catch (const std::exception& ex) { \
            ::testing::detail::recordFailure(__FILE__, __LINE__, std::string("Unexpected exception: ") + ex.what()); \
        } catch (...) { \
            ::testing::detail::recordFailure(__FILE__, __LINE__, "Unexpected non-standard exception"); \
        } \
    } while (false)
