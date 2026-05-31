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

  
    while (true) {
        out << "\n=== Sorting visualizer ===\n";
        out << "Algorithms:\n";
        const auto names = registry_.names();
        for (std::size_t i = 0; i < names.size(); ++i) {
            out << (i + 1) << ". " << names[i] << '\n';
        }
        out << "0. Exit\n"; 
        out << "Choose algorithm (0 to exit): ";

        std::string line;
 
        if (!std::getline(in, line)) {
            break;
        }

        const auto choice = Menu::parseChoice(line, 0, registry_.size());
        if (!choice) {
            out << "-> Error: Invalid algorithm choice. Please try again.\n";
            continue; 
        }

        if (*choice == 0) {
            out << "Exiting...\n";
            break; 
        }

        out << "Input mode: 1 - random, 2 - manual: ";
        if (!std::getline(in, line)) {
            break;
        }
        const auto mode = Menu::parseChoice(line, 1, 2);
        if (!mode) {
            out << "-> Error: Invalid input mode. Please try again.\n";
            continue;
        }

        std::vector<int> values;
        if (*mode == 1) {
            out << "Array size (1..30): ";
            if (!std::getline(in, line)) {
                break;
            }
            const auto size = Menu::parseChoice(line, 1, 30);
            if (!size) {
                out << "-> Error: Invalid array size. Please try again.\n";
                continue;
            }
            values = generator_.generate(*size, 1, 20);
        } else {
            out << "Enter integers from 1 to 20 separated by spaces, commas or semicolons: ";
            if (!std::getline(in, line)) {
                break;
            }
            ArrayInput parser(30, 1, 20);
            const auto result = parser.parse(line);
            if (!result.ok) {
                out << "-> Error: Invalid array: " << result.error << "\n";
                continue;
            }
            values = result.values;
        }

        out << "Delay in ms (0..1000): ";
        if (!std::getline(in, line)) {
            break;
        }
        const auto delay = Menu::parseDelay(line, 0, 1000);
        if (!delay) {
            out << "-> Error: Invalid delay. Please try again.\n";
            continue;
        }

        const ISortAlgorithm& algorithm = registry_.byIndex(*choice - 1);
        out << "\nAlgorithm: " << algorithm.name() << '\n';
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
        
    }

    return 0;
}

}