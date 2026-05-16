#pragma once

#include <cstddef>
#include <random>
#include <vector>

namespace pks {

class RandomArrayGenerator {
public:
    explicit RandomArrayGenerator(unsigned seed = std::random_device{}());

    std::vector<int> generate(std::size_t size, int minValue, int maxValue);

private:
    std::mt19937 engine_;
};

} // namespace pks
