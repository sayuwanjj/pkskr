#include "pks/RandomArrayGenerator.hpp"

#include <stdexcept>

namespace pks {

RandomArrayGenerator::RandomArrayGenerator(unsigned seed)
    : engine_(seed) {}

std::vector<int> RandomArrayGenerator::generate(std::size_t size, int minValue, int maxValue) {
    if (size == 0) {
        throw std::invalid_argument("array size must be positive");
    }
    if (minValue > maxValue) {
        throw std::invalid_argument("min value must not exceed max value");
    }

    std::uniform_int_distribution<int> distribution(minValue, maxValue);
    std::vector<int> values;
    values.reserve(size);
    for (std::size_t i = 0; i < size; ++i) {
        values.push_back(distribution(engine_));
    }
    return values;
}

} // namespace pks
