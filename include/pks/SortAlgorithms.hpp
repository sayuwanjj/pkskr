#pragma once

#include "pks/ISortAlgorithm.hpp"

namespace pks {

class BubbleSort final : public ISortAlgorithm {
public:
    std::string name() const override;
    void sort(std::vector<int>& data, const StepCallback& onStep) const override;
};

class SelectionSort final : public ISortAlgorithm {
public:
    std::string name() const override;
    void sort(std::vector<int>& data, const StepCallback& onStep) const override;
};

class InsertionSort final : public ISortAlgorithm {
public:
    std::string name() const override;
    void sort(std::vector<int>& data, const StepCallback& onStep) const override;
};

} // namespace pks
