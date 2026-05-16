#include "pks/ArrayInput.hpp"

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace pks {

namespace {
std::string trim(const std::string& text) {
    const auto first = std::find_if_not(text.begin(), text.end(), [](unsigned char ch) { return std::isspace(ch); });
    const auto last = std::find_if_not(text.rbegin(), text.rend(), [](unsigned char ch) { return std::isspace(ch); }).base();
    if (first >= last) {
        return {};
    }
    return std::string(first, last);
}
} // namespace

ArrayInput::ArrayInput(std::size_t maxSize, int minValue, int maxValue)
    : maxSize_(maxSize), minValue_(minValue), maxValue_(maxValue) {
    if (maxSize == 0) {
        throw std::invalid_argument("max size must be positive");
    }
    if (minValue > maxValue) {
        throw std::invalid_argument("min value must not exceed max value");
    }
}

ParseResult ArrayInput::parse(const std::string& input) const {
    const std::string prepared = trim(input);
    if (prepared.empty()) {
        return {false, {}, "empty input"};
    }

    std::string normalized;
    normalized.reserve(prepared.size());
    for (char ch : prepared) {
        if (ch == ',' || ch == ';') {
            normalized.push_back(' ');
        } else {
            normalized.push_back(ch);
        }
    }

    std::istringstream stream(normalized);
    std::vector<int> values;
    std::string token;
    while (stream >> token) {
        char* end = nullptr;
        errno = 0;
        long parsed = std::strtol(token.c_str(), &end, 10);
        if (end == token.c_str() || *end != '\0' || errno == ERANGE) {
            return {false, {}, "invalid integer token: " + token};
        }
        if (parsed < std::numeric_limits<int>::min() || parsed > std::numeric_limits<int>::max()) {
            return {false, {}, "integer token is outside int range: " + token};
        }
        if (parsed < minValue_ || parsed > maxValue_) {
            return {false, {}, "value is outside allowed visualization range: " + token};
        }
        values.push_back(static_cast<int>(parsed));
        if (values.size() > maxSize_) {
            return {false, {}, "array size exceeds maximum"};
        }
    }

    if (values.empty()) {
        return {false, {}, "no integer values found"};
    }
    return {true, values, {}};
}

std::size_t ArrayInput::maxSize() const noexcept {
    return maxSize_;
}

int ArrayInput::minValue() const noexcept {
    return minValue_;
}

int ArrayInput::maxValue() const noexcept {
    return maxValue_;
}

} // namespace pks
