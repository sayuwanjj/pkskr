#pragma once

#include <string>
#include <vector>

namespace pks {

struct ParseResult {
    bool ok{false};
    std::vector<int> values{};
    std::string error{};
};

class ArrayInput {
public:
    ArrayInput(std::size_t maxSize, int minValue, int maxValue);

    ParseResult parse(const std::string& input) const;
    std::size_t maxSize() const noexcept;
    int minValue() const noexcept;
    int maxValue() const noexcept;

private:
    std::size_t maxSize_{};
    int minValue_{};
    int maxValue_{};
};

} // namespace pks
