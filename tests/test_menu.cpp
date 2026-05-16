#include <gtest/gtest.h>

#include "pks/Menu.hpp"

using namespace pks;

TEST(Menu, ParsesChoiceInsideRange) {
    const auto choice = Menu::parseChoice("2", 1, 3);
    ASSERT_TRUE(choice.has_value());
    EXPECT_EQ(*choice, 2u);
}

TEST(Menu, ParsesChoiceWithTrailingSpaces) {
    const auto choice = Menu::parseChoice("3   ", 1, 3);
    ASSERT_TRUE(choice.has_value());
    EXPECT_EQ(*choice, 3u);
}

TEST(Menu, RejectsChoiceBelowRange) {
    EXPECT_FALSE(Menu::parseChoice("0", 1, 3).has_value());
}

TEST(Menu, RejectsChoiceAboveRange) {
    EXPECT_FALSE(Menu::parseChoice("4", 1, 3).has_value());
}

TEST(Menu, RejectsNonNumericChoice) {
    EXPECT_FALSE(Menu::parseChoice("abc", 1, 3).has_value());
}

TEST(Menu, RejectsChoiceWhenRangeIsInvalid) {
    EXPECT_FALSE(Menu::parseChoice("1", 3, 1).has_value());
}

TEST(Menu, ParsesDelayInsideRange) {
    const auto delay = Menu::parseDelay("100", 0, 1000);
    ASSERT_TRUE(delay.has_value());
    EXPECT_EQ(*delay, 100);
}

TEST(Menu, RejectsNegativeDelayWhenMinimumIsZero) {
    EXPECT_FALSE(Menu::parseDelay("-1", 0, 1000).has_value());
}

TEST(Menu, RejectsDelayAboveMaximum) {
    EXPECT_FALSE(Menu::parseDelay("1001", 0, 1000).has_value());
}

TEST(Menu, RejectsNonNumericDelay) {
    EXPECT_FALSE(Menu::parseDelay("fast", 0, 1000).has_value());
}
