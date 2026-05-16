#pragma once

#include <cstddef>
#include <optional>
#include <string>

namespace pks {

class Menu {
public:
    static std::optional<std::size_t> parseChoice(const std::string& input, std::size_t minChoice, std::size_t maxChoice);
    static std::optional<int> parseDelay(const std::string& input, int minMs, int maxMs);
};

} // namespace pks
