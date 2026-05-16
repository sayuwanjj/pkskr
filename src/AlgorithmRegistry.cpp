#include "pks/AlgorithmRegistry.hpp"
#include "pks/SortAlgorithms.hpp"

#include <algorithm>
#include <stdexcept>

namespace pks {

void AlgorithmRegistry::registerAlgorithm(std::unique_ptr<ISortAlgorithm> algorithm) {
    if (!algorithm) {
        throw std::invalid_argument("algorithm must not be null");
    }
    const std::string algorithmName = algorithm->name();
    if (algorithmName.empty()) {
        throw std::invalid_argument("algorithm name must not be empty");
    }
    if (findByName(algorithmName) != nullptr) {
        throw std::invalid_argument("algorithm with this name is already registered");
    }
    algorithms_.push_back(std::move(algorithm));
}

const ISortAlgorithm& AlgorithmRegistry::byIndex(std::size_t index) const {
    if (index >= algorithms_.size()) {
        throw std::out_of_range("algorithm index is out of range");
    }
    return *algorithms_[index];
}

const ISortAlgorithm* AlgorithmRegistry::findByName(const std::string& name) const {
    const auto it = std::find_if(algorithms_.begin(), algorithms_.end(), [&](const auto& algorithm) {
        return algorithm->name() == name;
    });
    return it == algorithms_.end() ? nullptr : it->get();
}

std::vector<std::string> AlgorithmRegistry::names() const {
    std::vector<std::string> result;
    result.reserve(algorithms_.size());
    for (const auto& algorithm : algorithms_) {
        result.push_back(algorithm->name());
    }
    return result;
}

std::size_t AlgorithmRegistry::size() const noexcept {
    return algorithms_.size();
}

bool AlgorithmRegistry::empty() const noexcept {
    return algorithms_.empty();
}

AlgorithmRegistry makeDefaultRegistry() {
    AlgorithmRegistry registry;
    registry.registerAlgorithm(std::make_unique<BubbleSort>());
    registry.registerAlgorithm(std::make_unique<SelectionSort>());
    registry.registerAlgorithm(std::make_unique<InsertionSort>());
    return registry;
}

} // namespace pks
