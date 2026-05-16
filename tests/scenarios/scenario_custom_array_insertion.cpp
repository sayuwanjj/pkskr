#include "pks/ArrayInput.hpp"
#include "pks/SortAlgorithms.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    pks::ArrayInput parser(20, 1, 20);
    const auto parsed = parser.parse("9, 1, 8, 2, 7");
    if (!parsed.ok) {
        std::cerr << "Parse error: " << parsed.error << "\n";
        return 1;
    }

    std::vector<int> values = parsed.values;
    pks::InsertionSort algorithm;
    algorithm.sort(values, {});

    std::cout << "Scenario: manual array + Insertion Sort\n";
    std::cout << "Sorted: " << std::boolalpha << std::is_sorted(values.begin(), values.end()) << "\n";
    return std::is_sorted(values.begin(), values.end()) ? 0 : 1;
}
