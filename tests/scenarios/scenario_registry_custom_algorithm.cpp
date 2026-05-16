#include "pks/AlgorithmRegistry.hpp"
#include "pks/SortAlgorithms.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <vector>

class ReverseSort final : public pks::ISortAlgorithm {
public:
    std::string name() const override { return "Reverse Sort"; }
    void sort(std::vector<int>& data, const pks::StepCallback& onStep) const override {
        std::sort(data.begin(), data.end(), std::greater<int>());
        if (onStep) {
            onStep(data, {pks::SortEventType::Complete, -1, -1, "reverse complete"});
        }
    }
};

int main() {
    pks::AlgorithmRegistry registry = pks::makeDefaultRegistry();
    registry.registerAlgorithm(std::make_unique<ReverseSort>());

    const pks::ISortAlgorithm* algorithm = registry.findByName("Reverse Sort");
    if (algorithm == nullptr) {
        std::cerr << "Custom algorithm was not registered\n";
        return 1;
    }

    std::vector<int> values{1, 5, 3, 2, 4};
    algorithm->sort(values, {});
    const bool sortedDescending = std::is_sorted(values.begin(), values.end(), std::greater<int>());

    std::cout << "Scenario: registry + custom algorithm\n";
    std::cout << "Algorithms in registry: " << registry.size() << "\n";
    std::cout << "Sorted descending: " << std::boolalpha << sortedDescending << "\n";
    return sortedDescending ? 0 : 1;
}
