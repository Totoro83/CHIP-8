#include <cstdint>
#include <fstream>
#include <iostream>
#include <ranges>
#include <vector>

import Interpreter;
import UI;
import InterpreterView;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Error: the first argument must be the ROM to load.\n";
        return EXIT_FAILURE;
    }

    std::ifstream file { argv[1], std::ios::binary };
    if (!file) {
        std::cerr << "Cannot open file: " << argv[1] << '\n';
        return EXIT_FAILURE;
    }

    file >> std::noskipws;
    auto contents = std::views::istream<uint8_t>(file) | std::ranges::to<std::vector<std::uint8_t>>();
    if (!file.eof()) {
        std::cerr << "Cannot read file: " << argv[1] << '\n';
        return EXIT_FAILURE;
    }

    try {
        InterpreterView interpreterView { contents };
        interpreterView.run();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
