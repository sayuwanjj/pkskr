#include "pks/SortAlgorithms.hpp"

#include <algorithm>
#include <utility>

namespace pks {

namespace {
void emit(const StepCallback& onStep, const std::vector<int>& data, SortEvent event) {
    if (onStep) {
        onStep(data, event);
    }
}
} // namespace

std::string BubbleSort::name() const {
    return "Bubble Sort";
}

void BubbleSort::sort(std::vector<int>& data, const StepCallback& onStep) const {
    bool swapped = true;
    for (std::size_t pass = 0; pass < data.size() && swapped; ++pass) {
        swapped = false;
        for (std::size_t i = 0; i + 1 < data.size() - pass; ++i) {
            emit(onStep, data, {SortEventType::Compare, static_cast<int>(i), static_cast<int>(i + 1), "compare"});
            if (data[i] > data[i + 1]) {
                std::swap(data[i], data[i + 1]);
                swapped = true;
                emit(onStep, data, {SortEventType::Swap, static_cast<int>(i), static_cast<int>(i + 1), "swap"});
            }
        }
        if (!data.empty()) {
            emit(onStep, data, {SortEventType::MarkSorted, static_cast<int>(data.size() - pass - 1), -1, "pass completed"});
        }
    }
    emit(onStep, data, {SortEventType::Complete, -1, -1, "complete"});
}

std::string SelectionSort::name() const {
    return "Selection Sort";
}

void SelectionSort::sort(std::vector<int>& data, const StepCallback& onStep) const {
    for (std::size_t i = 0; i < data.size(); ++i) {
        std::size_t minIndex = i;
        for (std::size_t j = i + 1; j < data.size(); ++j) {
            emit(onStep, data, {SortEventType::Compare, static_cast<int>(minIndex), static_cast<int>(j), "find minimum"});
            if (data[j] < data[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            std::swap(data[i], data[minIndex]);
            emit(onStep, data, {SortEventType::Swap, static_cast<int>(i), static_cast<int>(minIndex), "move minimum"});
        }
        emit(onStep, data, {SortEventType::MarkSorted, static_cast<int>(i), -1, "position fixed"});
    }
    emit(onStep, data, {SortEventType::Complete, -1, -1, "complete"});
}

std::string InsertionSort::name() const {
    return "Insertion Sort";
}

void InsertionSort::sort(std::vector<int>& data, const StepCallback& onStep) const {
    for (std::size_t i = 1; i < data.size(); ++i) {
        int key = data[i];
        std::size_t j = i;
        emit(onStep, data, {SortEventType::Compare, static_cast<int>(j - 1), static_cast<int>(i), "take key"});
        while (j > 0 && data[j - 1] > key) {
            emit(onStep, data, {SortEventType::Compare, static_cast<int>(j - 1), static_cast<int>(j), "shift check"});
            data[j] = data[j - 1];
            emit(onStep, data, {SortEventType::SetValue, static_cast<int>(j), static_cast<int>(j - 1), "shift"});
            --j;
        }
        data[j] = key;
        emit(onStep, data, {SortEventType::SetValue, static_cast<int>(j), static_cast<int>(i), "insert"});
    }
    emit(onStep, data, {SortEventType::Complete, -1, -1, "complete"});
}

} // namespace pks
