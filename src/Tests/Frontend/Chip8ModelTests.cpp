#include <array>
#include <cstdint>
#include <stdexcept>
#include <catch2/catch_test_macros.hpp>

import Chip8Model;
import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

constexpr std::size_t romCapacity = 0x1000 - MemoryMap::RomStart;

TEST_CASE("Chip8Model does not throw when loading a ROM that fits its memory") {
    // Arrange
    constexpr std::array<std::uint8_t, romCapacity> rom { };

    model::Chip8Model model { zeroNumberGenerator };

    // Act + Assert
    CHECK_NOTHROW(model.loadROM(rom));
}

TEST_CASE("Chip8Model throws when loading a ROM too large") {
    // Arrange
    constexpr std::array<std::uint8_t, romCapacity + 1> rom { };

    model::Chip8Model model { zeroNumberGenerator };

    // Act + Assert
    CHECK_THROWS_AS(model.loadROM(rom), std::length_error);
}
