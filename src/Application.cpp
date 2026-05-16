#include "pks/Application.hpp"
#include "pks/Menu.hpp"

#include <chrono>
#include <iostream>
#include <sstream>

namespace pks {

Application::Application()
    : registry_(makeDefaultRegistry()), generator_(42) {}

Application::Application(AlgorithmRegistry registry)
    : registry_(std::move(registry)), generator_(42) {}

int Application::run(std::istream& in, std::ostream& out) {
    if (registry_.empty()) {
        out << "No algorithms registered.\n";
        return 1;
    }

    out << "Sorting visualizer\n";
    out << "Algorithms:\n";
    const auto names = registry_.names();
    for (std::size_t i = 0; i < names.size(); ++i) {
        out << (i + 1) << ". " << names[i] << '\n';
    }
    out << "Choose algorithm: ";

    std::string line;
    if (!std::getline(in, line)) {
        return 1;
    }
    const auto choice = Menu::parseChoice(line, 1, registry_.size());
    if (!choice) {
        out << "Invalid algorithm choice.\n";
        return 1;
    }

    out << "Input mode: 1 - random, 2 - manual: ";
    if (!std::getline(in, line)) {
        return 1;
    }
    const auto mode = Menu::parseChoice(line, 1, 2);
    if (!mode) {
        out << "Invalid input mode.\n";
        return 1;
    }

    std::vector<int> values;
    if (*mode == 1) {
        out << "Array size (1..30): ";
        if (!std::getline(in, line)) {
            return 1;
        }
        const auto size = Menu::parseChoice(line, 1, 30);
        if (!size) {
            out << "Invalid array size.\n";
            return 1;
        }
        values = generator_.generate(*size, 1, 20);
    } else {
        out << "Enter integers from 1 to 20 separated by spaces, commas or semicolons: ";
        if (!std::getline(in, line)) {
            return 1;
        }
        ArrayInput parser(30, 1, 20);
        const auto result = parser.parse(line);
        if (!result.ok) {
            out << "Invalid array: " << result.error << '\n';
            return 1;
        }
        values = result.values;
    }

    out << "Delay in ms (0..1000): ";
    if (!std::getline(in, line)) {
        return 1;
    }
    const auto delay = Menu::parseDelay(line, 0, 1000);
    if (!delay) {
        out << "Invalid delay.\n";
        return 1;
    }

    const ISortAlgorithm& algorithm = registry_.byIndex(*choice - 1);
    out << "Algorithm: " << algorithm.name() << '\n';
    out << "Initial array: ";
    for (int value : values) {
        out << value << ' ';
    }
    out << "\n\n";

    ConsoleVisualizer visualizer(20, std::chrono::milliseconds(*delay));
    algorithm.sort(values, [&](const std::vector<int>& current, const SortEvent& event) {
        visualizer.animate(current, event, out);
    });

    out << "Sorted array: ";
    for (int value : values) {
        out << value << ' ';
    }
    out << "\nDone.\n";
    return 0;
}

} // namespace pks
