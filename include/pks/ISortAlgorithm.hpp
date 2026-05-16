#pragma once

#include "pks/SortEvent.hpp"

#include <functional>
#include <string>
#include <vector>

namespace pks {

using StepCallback = std::function<void(const std::vector<int>&, const SortEvent&)>;

class ISortAlgorithm {
public:
    virtual ~ISortAlgorithm() = default;
    virtual std::string name() const = 0;
    virtual void sort(std::vector<int>& data, const StepCallback& onStep) const = 0;
};

} // namespace pks
