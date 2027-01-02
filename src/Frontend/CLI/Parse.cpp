module;
#include <fstream>
#include <iostream>
#include <ranges>
#include <CLI/CLI.hpp>
module ParseCLI;
import :Configuration;
import :ParseError;

namespace {
    std::vector<std::uint8_t> readROM(const std::string& path) {
        std::ifstream file { path, std::ios::binary };
        if (!file) {
            throw CLI::ValidationError(std::format("Cannot open file {}", path));
        }

        file >> std::noskipws;
        const auto rom = std::views::istream<uint8_t>(file) | std::ranges::to<std::vector<std::uint8_t>>();
        if (!file.eof()) {
            throw CLI::ValidationError(std::format("Cannot read file {}", path));
        }
        return rom;
    }

    std::optional<chip8::Quirks> toQuirks(const int64_t quirk) {
        if (quirk < 0) {
            return chip8::Quirks::None;
        }
        if (quirk > 0) {
            return chip8::Quirks::ShiftQuirk;
        }
        return std::nullopt;
    }
}

namespace cli {
    Configuration parseArguments(const int argc, char *argv[]) {
        CLI::App app { "CHIP-8 interpreter" };
        Configuration configuration;
        std::vector<uint8_t> rom { };
        app.add_option_function<std::string>("rom",
                                             [&configuration](auto& val) { configuration.rom = readROM(val); },
                                             "ROM file to load")->required()->check(CLI::ExistingFile);
        app.add_flag_function("--shift-quirk,!--no-shift-quirk",
                              [&configuration](auto val) {
                                  configuration.quirks = toQuirks(val).value_or(configuration.quirks);
                              },
                              "Enable the CHIP-8 shift quirk");

        try {
            app.parse(argc, argv);
        } catch (const CLI::ParseError& e) {
            throw parseError { app.exit(e) };
        }
        return configuration;
    }
}
