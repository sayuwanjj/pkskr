#include <gtest/gtest.h>

#include "pks/ArrayInput.hpp"

#include <stdexcept>
#include <vector>

using namespace pks;

TEST(ArrayInput, ParsesSpaceSeparatedValues) {
    ArrayInput parser(10, 1, 20);
    const auto result = parser.parse("5 3 1 10");
    EXPECT_TRUE(result.ok);
    EXPECT_EQ(result.values, std::vector<int>({5, 3, 1, 10}));
}

TEST(ArrayInput, ParsesCommaAndSemicolonSeparatedValues) {
    ArrayInput parser(10, 1, 20);
    const auto result = parser.parse("1,2; 3, 4");
    EXPECT_TRUE(result.ok);
    EXPECT_EQ(result.values, std::vector<int>({1, 2, 3, 4}));
}

TEST(ArrayInput, RejectsEmptyInput) {
    ArrayInput parser(10, 1, 20);
    const auto result = parser.parse("   ");
    EXPECT_FALSE(result.ok);
    EXPECT_NE(result.error.find("empty"), std::string::npos);
}

TEST(ArrayInput, RejectsNonIntegerToken) {
    ArrayInput parser(10, 1, 20);
    const auto result = parser.parse("1 2 x 4");
    EXPECT_FALSE(result.ok);
    EXPECT_NE(result.error.find("invalid"), std::string::npos);
}

TEST(ArrayInput, RejectsValueBelowMinimum) {
    ArrayInput parser(10, 1, 20);
    const auto result = parser.parse("1 0 2");
    EXPECT_FALSE(result.ok);
    EXPECT_NE(result.error.find("range"), std::string::npos);
}

TEST(ArrayInput, RejectsValueAboveMaximum) {
    ArrayInput parser(10, 1, 20);
    const auto result = parser.parse("1 21 2");
    EXPECT_FALSE(result.ok);
    EXPECT_NE(result.error.find("range"), std::string::npos);
}

TEST(ArrayInput, RejectsTooManyValues) {
    ArrayInput parser(3, 1, 20);
    const auto result = parser.parse("1 2 3 4");
    EXPECT_FALSE(result.ok);
    EXPECT_NE(result.error.find("size"), std::string::npos);
}

TEST(ArrayInput, ConstructorRejectsInvalidLimits) {
    EXPECT_THROW(ArrayInput(0, 1, 20), std::invalid_argument);
    EXPECT_THROW(ArrayInput(10, 20, 1), std::invalid_argument);
}
