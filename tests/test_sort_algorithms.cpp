#include <gtest/gtest.h>

#include "pks/SortAlgorithms.hpp"

#include <algorithm>
#include <memory>
#include <vector>

using namespace pks;

namespace {
void expectSorted(ISortAlgorithm& algorithm, std::vector<int> values) {
    std::vector<SortEventType> events;
    algorithm.sort(values, [&](const std::vector<int>&, const SortEvent& event) {
        events.push_back(event.type);
    });
    EXPECT_TRUE(std::is_sorted(values.begin(), values.end()));
    EXPECT_FALSE(events.empty());
    EXPECT_EQ(events.back(), SortEventType::Complete);
}

void expectAlgorithmWorksOnCommonInputs(ISortAlgorithm& algorithm) {
    expectSorted(algorithm, {});
    expectSorted(algorithm, {1});
    expectSorted(algorithm, {1, 2, 3, 4});
    expectSorted(algorithm, {4, 3, 2, 1});
    expectSorted(algorithm, {3, 1, 2, 1, 3});
    expectSorted(algorithm, {5, -2, 9, 0, -2});
}
} // namespace

TEST(BubbleSort, HasExpectedName) {
    BubbleSort algorithm;
    EXPECT_EQ(algorithm.name(), "Bubble Sort");
}

TEST(BubbleSort, SortsCommonInputs) {
    BubbleSort algorithm;
    expectAlgorithmWorksOnCommonInputs(algorithm);
}

TEST(BubbleSort, EmitsCompareOrCompleteForSortedArray) {
    BubbleSort algorithm;
    std::vector<int> values{1, 2, 3};
    int compares = 0;
    algorithm.sort(values, [&](const std::vector<int>&, const SortEvent& event) {
        if (event.type == SortEventType::Compare) {
            ++compares;
        }
    });
    EXPECT_GT(compares, 0);
}

TEST(BubbleSort, EmitsSwapForUnsortedArray) {
    BubbleSort algorithm;
    std::vector<int> values{2, 1};
    int swaps = 0;
    algorithm.sort(values, [&](const std::vector<int>&, const SortEvent& event) {
        if (event.type == SortEventType::Swap) {
            ++swaps;
        }
    });
    EXPECT_EQ(swaps, 1);
}

TEST(SelectionSort, HasExpectedName) {
    SelectionSort algorithm;
    EXPECT_EQ(algorithm.name(), "Selection Sort");
}

TEST(SelectionSort, SortsCommonInputs) {
    SelectionSort algorithm;
    expectAlgorithmWorksOnCommonInputs(algorithm);
}

TEST(SelectionSort, EmitsCompareEvents) {
    SelectionSort algorithm;
    std::vector<int> values{3, 2, 1};
    int compares = 0;
    algorithm.sort(values, [&](const std::vector<int>&, const SortEvent& event) {
        if (event.type == SortEventType::Compare) {
            ++compares;
        }
    });
    EXPECT_EQ(compares, 3);
}

TEST(SelectionSort, EmitsMarkSortedEvents) {
    SelectionSort algorithm;
    std::vector<int> values{3, 2, 1};
    int marked = 0;
    algorithm.sort(values, [&](const std::vector<int>&, const SortEvent& event) {
        if (event.type == SortEventType::MarkSorted) {
            ++marked;
        }
    });
    EXPECT_EQ(marked, 3);
}

TEST(InsertionSort, HasExpectedName) {
    InsertionSort algorithm;
    EXPECT_EQ(algorithm.name(), "Insertion Sort");
}

TEST(InsertionSort, SortsCommonInputs) {
    InsertionSort algorithm;
    expectAlgorithmWorksOnCommonInputs(algorithm);
}

TEST(InsertionSort, EmitsSetValueEvents) {
    InsertionSort algorithm;
    std::vector<int> values{3, 1, 2};
    int setValues = 0;
    algorithm.sort(values, [&](const std::vector<int>&, const SortEvent& event) {
        if (event.type == SortEventType::SetValue) {
            ++setValues;
        }
    });
    EXPECT_GT(setValues, 0);
}

TEST(InsertionSort, KeepsAlreadySortedInputSorted) {
    InsertionSort algorithm;
    std::vector<int> values{1, 2, 3, 4};
    algorithm.sort(values, {});
    EXPECT_EQ(values, std::vector<int>({1, 2, 3, 4}));
}
