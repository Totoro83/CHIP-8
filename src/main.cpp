#include <fstream>
#include <iostream>
#include <ranges>
#include <vector>

import Interpreter;
import UI;
import InterpreterPresenter;
import SDLView;
import Chip8Model;

namespace {
    std::string getROMPath(const int argc, char *argv[]) {
        if (argc < 2) {
            throw std::runtime_error("The first argument must be the rom to load");
        }
        return argv[1];
    }

    std::ifstream openROM(const std::string_view romPath) {
        std::ifstream file { romPath.data(), std::ios::binary };
        if (!file) {
            throw std::runtime_error(std::format("Cannot open file {}", romPath));
        }
        return file;
    }

    std::vector<std::uint8_t> readRom(const std::string_view path, std::ifstream& file) {
        file >> std::noskipws;
        const auto contents = std::views::istream<uint8_t>(file) | std::ranges::to<std::vector<std::uint8_t>>();
        if (!file.eof()) {
            throw std::runtime_error(std::format("Cannot read file {}", path));
        }
        return contents;
    }
}

int main(int argc, char *argv[]) {
    try {
        const auto romPath = getROMPath(argc, argv);
        auto romFile = openROM(romPath);
        const auto contents = readRom(romPath, romFile);

        model::Chip8Model model { model::Random8bitGenerator { } };
        view::SDLView view { ui::Size { chip8::Screen::width, chip8::Screen::height } };
        presenter::InterpreterPresenter interpreterPresenter { model, view };

        interpreterPresenter.loadROM(contents);
        interpreterPresenter.run();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
