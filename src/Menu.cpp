#include "pks/Menu.hpp"

#include <cerrno>
#include <cstdlib>

namespace pks {

std::optional<std::size_t> Menu::parseChoice(const std::string& input, std::size_t minChoice, std::size_t maxChoice) {
    if (minChoice > maxChoice || input.empty()) {
        return std::nullopt;
    }
    char* end = nullptr;
    errno = 0;
    unsigned long parsed = std::strtoul(input.c_str(), &end, 10);
    while (end && *end == ' ') {
        ++end;
    }
    if (end == input.c_str() || (end && *end != '\0') || errno == ERANGE) {
        return std::nullopt;
    }
    if (parsed < minChoice || parsed > maxChoice) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(parsed);
}

std::optional<int> Menu::parseDelay(const std::string& input, int minMs, int maxMs) {
    if (minMs > maxMs || input.empty()) {
        return std::nullopt;
    }
    char* end = nullptr;
    errno = 0;
    long parsed = std::strtol(input.c_str(), &end, 10);
    while (end && *end == ' ') {
        ++end;
    }
    if (end == input.c_str() || (end && *end != '\0') || errno == ERANGE) {
        return std::nullopt;
    }
    if (parsed < minMs || parsed > maxMs) {
        return std::nullopt;
    }
    return static_cast<int>(parsed);
}

} // namespace pks
