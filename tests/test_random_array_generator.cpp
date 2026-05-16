#include <gtest/gtest.h>

#include "pks/RandomArrayGenerator.hpp"

#include <algorithm>
#include <stdexcept>

using namespace pks;

TEST(RandomArrayGenerator, GeneratesRequestedSize) {
    RandomArrayGenerator generator(1);
    const auto values = generator.generate(7, 1, 5);
    EXPECT_EQ(values.size(), 7u);
}

TEST(RandomArrayGenerator, ValuesAreInsideRange) {
    RandomArrayGenerator generator(2);
    const auto values = generator.generate(100, 3, 9);
    EXPECT_TRUE(std::all_of(values.begin(), values.end(), [](int value) { return value >= 3 && value <= 9; }));
}

TEST(RandomArrayGenerator, SameSeedProducesSameSequence) {
    RandomArrayGenerator first(42);
    RandomArrayGenerator second(42);
    EXPECT_EQ(first.generate(10, 1, 20), second.generate(10, 1, 20));
}

TEST(RandomArrayGenerator, DifferentSeedsProduceDifferentSequences) {
    RandomArrayGenerator first(42);
    RandomArrayGenerator second(43);
    EXPECT_NE(first.generate(10, 1, 20), second.generate(10, 1, 20));
}

TEST(RandomArrayGenerator, SupportsSingleValueRange) {
    RandomArrayGenerator generator(10);
    const auto values = generator.generate(5, 8, 8);
    EXPECT_TRUE(std::all_of(values.begin(), values.end(), [](int value) { return value == 8; }));
}

TEST(RandomArrayGenerator, RejectsZeroSize) {
    RandomArrayGenerator generator(10);
    EXPECT_THROW(generator.generate(0, 1, 2), std::invalid_argument);
}

TEST(RandomArrayGenerator, RejectsInvertedRange) {
    RandomArrayGenerator generator(10);
    EXPECT_THROW(generator.generate(3, 5, 2), std::invalid_argument);
}
