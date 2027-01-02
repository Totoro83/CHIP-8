module;
#include <vector>
export module ParseCLI:Configuration;
import Quirks;

namespace cli {
    export struct Configuration {
        std::vector<std::uint8_t> rom;
        chip8::Quirks quirks = chip8::Quirks::ShiftQuirk;
    };
}
