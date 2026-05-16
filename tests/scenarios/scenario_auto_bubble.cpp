#include "pks/RandomArrayGenerator.hpp"
#include "pks/SortAlgorithms.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    pks::RandomArrayGenerator generator(123);
    std::vector<int> values = generator.generate(8, 1, 20);
    pks::BubbleSort algorithm;

    int frames = 0;
    algorithm.sort(values, [&](const std::vector<int>&, const pks::SortEvent&) {
        ++frames;
    });

    std::cout << "Scenario: random array + Bubble Sort\n";
    std::cout << "Frames: " << frames << "\n";
    std::cout << "Sorted: " << std::boolalpha << std::is_sorted(values.begin(), values.end()) << "\n";
    return std::is_sorted(values.begin(), values.end()) ? 0 : 1;
}
