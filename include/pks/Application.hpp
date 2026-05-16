#pragma once

#include "pks/AlgorithmRegistry.hpp"
#include "pks/ArrayInput.hpp"
#include "pks/ConsoleVisualizer.hpp"
#include "pks/RandomArrayGenerator.hpp"

#include <istream>
#include <ostream>

namespace pks {

class Application {
public:
    Application();
    explicit Application(AlgorithmRegistry registry);

    int run(std::istream& in, std::ostream& out);

private:
    AlgorithmRegistry registry_;
    RandomArrayGenerator generator_;
};

} // namespace pks
