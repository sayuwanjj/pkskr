#include "pks/ConsoleVisualizer.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <thread>

namespace pks {

ConsoleVisualizer::ConsoleVisualizer(int maxHeight, std::chrono::milliseconds delay)
    : maxHeight_(maxHeight), delay_(delay) {
    if (maxHeight <= 0) {
        throw std::invalid_argument("max height must be positive");
    }
    if (delay.count() < 0) {
        throw std::invalid_argument("delay must not be negative");
    }
}

std::string ConsoleVisualizer::renderFrame(const std::vector<int>& values, const SortEvent& event) const {
    if (values.empty()) {
        return "[empty array]\n";
    }

    const int maxValue = *std::max_element(values.begin(), values.end());
    const int effectiveMax = std::max(1, maxValue);
    std::vector<int> heights;
    heights.reserve(values.size());
    for (int value : values) {
        const double scaled = static_cast<double>(std::max(0, value)) / effectiveMax * maxHeight_;
        heights.push_back(std::max(1, static_cast<int>(std::round(scaled))));
    }

    std::string frame;
    frame += "Event: " + event.message + "\n";
    for (int level = maxHeight_; level >= 1; --level) {
        for (std::size_t i = 0; i < heights.size(); ++i) {
            const bool highlighted = static_cast<int>(i) == event.first || static_cast<int>(i) == event.second;
            if (heights[i] >= level) {
                frame += highlighted ? "XX" : "##";
            } else {
                frame += "  ";
            }
            frame += ' ';
        }
        frame += '\n';
    }

    for (int value : values) {
        if (value < 10 && value >= 0) {
            frame += ' ';
        }
        frame += std::to_string(value);
        frame += ' ';
    }
    frame += '\n';
    return frame;
}

void ConsoleVisualizer::draw(const std::vector<int>& values, const SortEvent& event, std::ostream& out) const {
    out << renderFrame(values, event);
}

void ConsoleVisualizer::animate(const std::vector<int>& values, const SortEvent& event, std::ostream& out) const {
    out << "\033[2J\033[H";
    draw(values, event, out);
    if (delay_.count() > 0) {
        std::this_thread::sleep_for(delay_);
    }
}

int ConsoleVisualizer::maxHeight() const noexcept {
    return maxHeight_;
}

std::chrono::milliseconds ConsoleVisualizer::delay() const noexcept {
    return delay_;
}

} // namespace pks
