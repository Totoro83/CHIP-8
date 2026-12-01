#include <catch2/catch_test_macros.hpp>

import Emulator;
import UI;

TEST_CASE("Emulator module can be used") {
    CHECK_NOTHROW(TestModule::Print());
}