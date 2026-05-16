#pragma once

#include "pks/ISortAlgorithm.hpp"

#include <memory>
#include <string>
#include <vector>

namespace pks {

class AlgorithmRegistry {
public:
    void registerAlgorithm(std::unique_ptr<ISortAlgorithm> algorithm);
    const ISortAlgorithm& byIndex(std::size_t index) const;
    const ISortAlgorithm* findByName(const std::string& name) const;
    std::vector<std::string> names() const;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

private:
    std::vector<std::unique_ptr<ISortAlgorithm>> algorithms_;
};

AlgorithmRegistry makeDefaultRegistry();

} // namespace pks
