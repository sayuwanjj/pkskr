#pragma once

#include <cstddef>
#include <string>

namespace pks {

enum class SortEventType {
    Compare,
    Swap,
    SetValue,
    MarkSorted,
    Complete
};

struct SortEvent {
    SortEventType type{SortEventType::Compare};
    int first{-1};
    int second{-1};
    std::string message{};
};

} // namespace pks
