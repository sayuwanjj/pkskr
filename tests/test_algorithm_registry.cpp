#include <gtest/gtest.h>

#include "pks/AlgorithmRegistry.hpp"
#include "pks/SortAlgorithms.hpp"

#include <algorithm>
#include <stdexcept>

using namespace pks;

namespace {
class TestAlgorithm final : public ISortAlgorithm {
public:
    explicit TestAlgorithm(std::string algorithmName) : algorithmName_(std::move(algorithmName)) {}
    std::string name() const override { return algorithmName_; }
    void sort(std::vector<int>& data, const StepCallback& onStep) const override {
        std::sort(data.begin(), data.end());
        if (onStep) {
            onStep(data, {SortEventType::Complete, -1, -1, "custom complete"});
        }
    }
private:
    std::string algorithmName_;
};

class EmptyNameAlgorithm final : public ISortAlgorithm {
public:
    std::string name() const override { return {}; }
    void sort(std::vector<int>&, const StepCallback&) const override {}
};
} // namespace

TEST(AlgorithmRegistry, StartsEmpty) {
    AlgorithmRegistry registry;
    EXPECT_TRUE(registry.empty());
    EXPECT_EQ(registry.size(), 0u);
}

TEST(AlgorithmRegistry, RegistersAlgorithmAndReturnsByIndex) {
    AlgorithmRegistry registry;
    registry.registerAlgorithm(std::make_unique<TestAlgorithm>("Custom Sort"));
    EXPECT_FALSE(registry.empty());
    EXPECT_EQ(registry.size(), 1u);
    EXPECT_EQ(registry.byIndex(0).name(), "Custom Sort");
}

TEST(AlgorithmRegistry, FindsAlgorithmByName) {
    AlgorithmRegistry registry;
    registry.registerAlgorithm(std::make_unique<TestAlgorithm>("A"));
    registry.registerAlgorithm(std::make_unique<TestAlgorithm>("B"));
    ASSERT_TRUE(registry.findByName("B") != nullptr);
    EXPECT_EQ(registry.findByName("B")->name(), "B");
}

TEST(AlgorithmRegistry, ReturnsNullWhenNameIsMissing) {
    AlgorithmRegistry registry;
    registry.registerAlgorithm(std::make_unique<TestAlgorithm>("A"));
    EXPECT_TRUE(registry.findByName("Missing") == nullptr);
}

TEST(AlgorithmRegistry, ReturnsNamesInRegistrationOrder) {
    AlgorithmRegistry registry;
    registry.registerAlgorithm(std::make_unique<TestAlgorithm>("First"));
    registry.registerAlgorithm(std::make_unique<TestAlgorithm>("Second"));
    EXPECT_EQ(registry.names(), std::vector<std::string>({"First", "Second"}));
}

TEST(AlgorithmRegistry, RejectsNullAlgorithm) {
    AlgorithmRegistry registry;
    EXPECT_THROW(registry.registerAlgorithm(nullptr), std::invalid_argument);
}

TEST(AlgorithmRegistry, RejectsDuplicateAlgorithmName) {
    AlgorithmRegistry registry;
    registry.registerAlgorithm(std::make_unique<TestAlgorithm>("A"));
    EXPECT_THROW(registry.registerAlgorithm(std::make_unique<TestAlgorithm>("A")), std::invalid_argument);
}

TEST(AlgorithmRegistry, RejectsEmptyAlgorithmName) {
    AlgorithmRegistry registry;
    EXPECT_THROW(registry.registerAlgorithm(std::make_unique<EmptyNameAlgorithm>()), std::invalid_argument);
}

TEST(AlgorithmRegistry, RejectsOutOfRangeIndex) {
    AlgorithmRegistry registry;
    registry.registerAlgorithm(std::make_unique<TestAlgorithm>("A"));
    EXPECT_THROW(registry.byIndex(1), std::out_of_range);
}

TEST(AlgorithmRegistry, DefaultRegistryContainsThreeBuiltInAlgorithms) {
    auto registry = makeDefaultRegistry();
    EXPECT_EQ(registry.size(), 3u);
    EXPECT_TRUE(registry.findByName("Bubble Sort") != nullptr);
    EXPECT_TRUE(registry.findByName("Selection Sort") != nullptr);
    EXPECT_TRUE(registry.findByName("Insertion Sort") != nullptr);
}
