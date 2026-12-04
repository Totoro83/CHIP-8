#include <catch2/catch_test_macros.hpp>
#include "catch2/generators/catch_generators.hpp"
#include "catch2/generators/catch_generators_range.hpp"

import Emulator;
import UI;

TEST_CASE("Registers Vx can be independently read and written") {
    const uint8_t value1 { static_cast<uint8_t>(GENERATE(1, 2)) };
    const uint8_t value2 { static_cast<uint8_t>(2 - value1) };
    const uint8_t registerIndex1 { static_cast<uint8_t>(GENERATE(range(0, 15))) };
    const auto register1 { static_cast<VxRegister>(registerIndex1) };
    const auto register2 { static_cast<VxRegister>(GENERATE_COPY(range(registerIndex1 + 1, 16))) };
    CPU cpu;

    cpu.vxRegister(register1) = value1;
    cpu.vxRegister(register2) = value2;

    REQUIRE(cpu.vxRegister(register1) == value1);
    REQUIRE(cpu.vxRegister(register2) == value2);
    REQUIRE(static_cast<const CPU>(cpu).vxRegister(register1) == value1);
    REQUIRE(static_cast<const CPU>(cpu).vxRegister(register2) == value2);
}
