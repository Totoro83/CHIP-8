#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include "catch2/matchers/catch_matchers_range_equals.hpp"
#include <algorithm>
#include <filesystem>
#include <ranges>

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("The screen is initially cleaned up") {
    // Arrange
    const Interpreter interpreter { createInterpreter() };
    const auto screen = interpreter.getScreenData();

    // Assert
    for (int x = 0; x < 0x3F; ++x) {
        for (int y = 0; y < 0x1F; ++y) {
            REQUIRE(screen.at(x * 0x1F + y) == false);
        }
    }
}

TEST_CASE("The screen can be accessed in two dimensions") {
    // Arrange
    Interpreter interpreter { createInterpreter() };
    auto& screen = interpreter.getScreenData();
    auto screen2D = screen.view2D();

    // Act
    screen2D[3, 5] = true;

    // Assert
    REQUIRE(screen.width == 0x3F);
    REQUIRE(screen.height == 0x1F);
    REQUIRE(screen.at(3 * 0x1F + 5));
    REQUIRE_FALSE(screen.at(0));
}

TEST_CASE("0x00E0 instruction cleans up the screen") {
    // Arrange
    Interpreter interpreter { createInterpreter() };
    auto& screen = interpreter.getScreenData();
    const auto screen2D = screen.view2D();

    screen2D[3, 5] = true;
    screen2D[2, 4] = true;
    screen2D[1, 7] = true;

    // Act
    auto additionalEffect = interpreter.execute(0x00E0);

    // Assert
    REQUIRE(std::ranges::none_of(screen, std::identity()));
    REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
}

TEST_CASE("0xD*** instructions draw a sprite") {
    using std::vector;

    // Arrange
    const auto sprite {
        GENERATE(vector { 0x00 },
                 vector { 0x0F, 0xF0, 0xFF },
                 vector { 0x80, 0x01, 0x00, 0x00, 0x40, 0x02, 0x20, 0x04, 0x10, 0x08, 0x11, 0x22, 0x44, 0x88, 0xFF })
    };

    const uint8_t positionX = GENERATE(0x00, 0x3F - 4);
    const uint8_t positionY = GENERATE(0x00, 0x1F - 4);
    const auto register1Index = GENERATE(0x0, 0xF);
    const auto register2Index = GENERATE(0x2, 0xE);
    const auto startingAddress = GENERATE(0x300, 0xF00);
    CAPTURE(sprite, positionX, positionY, register1Index, register2Index, startingAddress);

    const auto register1 = static_cast<VxRegister>(register1Index);
    const auto register2 = static_cast<VxRegister>(register2Index);
    const auto instruction = 0xD000 | register1Index << 8 | register2Index << 4 | sprite.size();

    Interpreter interpreter { createInterpreter() };
    auto& screen = interpreter.getScreenData();
    const auto screen2D = screen.view2D();

    auto isPixelOn = [&](const uint8_t x, const uint8_t y) {
        if (x < positionX || x >= positionX + 8 ||
            y < positionY || y >= positionY + sprite.size()) {
            return false;
        }
        return ((sprite[y - positionY] << (x - positionX)) & 0b1000'0000) != 0;
    };

    interpreter.vxRegister(register1) = positionX;
    interpreter.vxRegister(register2) = positionY;
    interpreter.iRegister() = startingAddress;
    auto memory = getMemoryRange(interpreter, startingAddress, sprite.size());
    std::ranges::copy(sprite, memory.begin());

    // Act
    auto additionalEffect = interpreter.execute(instruction);

    // Assert
    for (int x = 0; x < screen.width; ++x) {
        for (int y = 0; y < screen.height; ++y) {
            INFO("x: " << x << ", y: " << y);
            CHECK(screen2D[x, y] == isPixelOn(x, y));
        }
    }
    REQUIRE(additionalEffect == AdditionalInstructionEffect::None);
}

TEST_CASE("Reading a sprite outside the memory does not crash or throw") {
    // Arrange
    Interpreter interpreter { createInterpreter() };
    interpreter.iRegister() = 0xFFF;

    // Act + Assert
    REQUIRE_NOTHROW(interpreter.execute(0xD00F));
}

TEST_CASE("Drawing a sprite XOR current pixels") {
    using namespace std::views;

    // Arrange
    constexpr auto sprite = 0b1010'0000;
    constexpr auto address = 0x300;
    constexpr auto instruction = 0xD011;

    Interpreter interpreter { createInterpreter() };
    auto& screen = interpreter.getScreenData();
    const auto screen2D = screen.view2D();

    screen2D[0, 0] = true;
    screen2D[1, 0] = true;
    screen2D[2, 0] = false;
    screen2D[3, 0] = false;

    interpreter.vxRegister(VxRegister::V0) = 0;
    interpreter.vxRegister(VxRegister::V1) = 0;
    interpreter.iRegister() = address;
    interpreter.memoryCell(address) = sprite;

    // Act
    interpreter.execute(instruction);

    // Assert
    auto firstPixels = iota(0, 4) | transform([&](auto x) { return screen2D[x, 0]; });
    auto expectedPixels = std::array { false, true, true, false };
    CHECK_THAT(firstPixels, Catch::Matchers::RangeEquals(expectedPixels));
}

TEST_CASE("If a pixel was on and is set as off, VF is set to 1") {
    using std::pair;

    // Arrange
    const auto [sprite, expected] = GENERATE(pair { 0b1000'0000, 1 }, pair { 0b0000'0000, 0 }, pair { 0b0100'0000, 0 });
    constexpr auto address = 0x300;
    constexpr auto instruction = 0xD011;
    CAPTURE(sprite, expected);

    Interpreter interpreter { createInterpreter() };
    auto& screen = interpreter.getScreenData();
    const auto screen2D = screen.view2D();

    screen2D[0, 0] = true;
    screen2D[1, 0] = false;

    interpreter.vxRegister(VxRegister::V0) = 0;
    interpreter.vxRegister(VxRegister::V1) = 0;
    interpreter.iRegister() = address;
    interpreter.memoryCell(address) = sprite;

    // Act
    interpreter.execute(instruction);

    // Assert
    CHECK(interpreter.vxRegister(VxRegister::VF) == expected);
}
