#include "catch2/catch_test_macros.hpp"
#include <algorithm>
#include <ranges>

import Interpreter;
import InterpreterTestUtilities;

using namespace chip8;

TEST_CASE("The screen is initially cleaned up") {
    // Arrange
    const Interpreter interpreter { createInterpreter() };
    const auto screen = interpreter.getScreenData();

    // Assert
    for (int x = 0; x < 0x3F; ++x)
        for (int y = 0; y < 0x1F; ++y)
            REQUIRE(screen.at(x * 0x1F + y) == false);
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
    interpreter.execute(0x00E0);

    // Assert
    REQUIRE(std::ranges::none_of(screen, std::identity()));
}
