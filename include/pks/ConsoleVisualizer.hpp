#pragma once

#include "pks/SortEvent.hpp"

#include <chrono>
#include <ostream>
#include <string>
#include <vector>

namespace pks {

class ConsoleVisualizer {
public:
    explicit ConsoleVisualizer(int maxHeight = 20, std::chrono::milliseconds delay = std::chrono::milliseconds(80));

    std::string renderFrame(const std::vector<int>& values, const SortEvent& event) const;
    void draw(const std::vector<int>& values, const SortEvent& event, std::ostream& out) const;
    void animate(const std::vector<int>& values, const SortEvent& event, std::ostream& out) const;

    int maxHeight() const noexcept;
    std::chrono::milliseconds delay() const noexcept;

private:
    int maxHeight_{};
    std::chrono::milliseconds delay_{};
};

} // namespace pks
