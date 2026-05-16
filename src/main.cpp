#include "pks/Application.hpp"

#include <iostream>

int main() {
    pks::Application app;
    return app.run(std::cin, std::cout);
}
