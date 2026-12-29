#include <array>
#include <chrono>
#include <span>
#include <vector>
#include "catch2/catch_test_macros.hpp"
#include <catch2/trompeloeil.hpp>

import Color;
import Interpreter;
import InterpreterPresenter;
import MVPInterfaces;

using namespace std::chrono_literals;
using namespace trompeloeil;
using namespace chip8;

namespace {
    using Duration = std::chrono::duration<double>;
    using ScreenData = std::span<const bool>;
    using ROM = std::span<const uint8_t>;

    class MockModel final : public model::Model {
        public:
            MAKE_MOCK1(simulateFor, void(Duration), noexcept override);
            MAKE_CONST_MOCK0(isPlayingSound, bool(), noexcept override);
            MAKE_MOCK2(setKey, void(chip8::Key, bool), override);
            MAKE_MOCK0(getScreenData, ScreenData(), noexcept override);
            MAKE_MOCK1(loadROM, void(ROM), override);
    };

    class MockView final : public view::View {
        public:
            MAKE_CONST_MOCK0(isPlayingSound, bool(), noexcept override);
            MAKE_MOCK1(setSoundState, void(bool), override);
            MAKE_CONST_MOCK1(isKeyPressed, bool(chip8::Key), noexcept override);
            MAKE_MOCK1(setImage, void(std::span<const ui::Color>), override);
            MAKE_MOCK0(processEvents, bool(), override);
            MAKE_CONST_MOCK0(getDeltaTime, Duration(), noexcept override);
    };

    class TimeGenerator {
        public:
            [[nodiscard]] virtual std::chrono::steady_clock::time_point getTimePoint() const noexcept = 0;

            virtual ~TimeGenerator() = default;
    };

    class MockTimeGenerator : public TimeGenerator {
        public:
            MAKE_CONST_MOCK0(getTimePoint, std::chrono::steady_clock::time_point(), noexcept override);
    };
}

TEST_CASE("InterpreterPresenter forwards ROM bytes to the model") {
    // Arrange
    MockModel model;
    MockView view;
    const presenter::InterpreterPresenter presenter { model, view };
    const std::vector<uint8_t> rom { 0x00, 0x0F, 0xF0, 0xFF };

    // Require
    REQUIRE_CALL(model, loadROM(_)).WITH(std::ranges::equal(_1, rom));

    // Act
    presenter.loadROM(rom);
}

TEST_CASE("InterpreterPresenter run synchronizes the model and the view together") {
    using std::chrono::steady_clock;

    MockModel model;
    MockView view;
    MockTimeGenerator timeGenerator;
    auto timeGeneratorFunction = [&] { return timeGenerator.getTimePoint(); };

    int processEventsCounter { 0 };

    constexpr auto steps = 2;

    // Default calls
    ALLOW_CALL(model, simulateFor(_));
    ALLOW_CALL(model, isPlayingSound()).LR_RETURN(false);
    ALLOW_CALL(model, setKey(_, _));
    ALLOW_CALL(model, getScreenData()).LR_RETURN(ScreenData { });
    ALLOW_CALL(view, setSoundState(_));
    ALLOW_CALL(view, setImage(_));
    ALLOW_CALL(view, isKeyPressed(_)).LR_RETURN(false);
    ALLOW_CALL(view, processEvents()).LR_RETURN(++processEventsCounter < steps + 1);
    ALLOW_CALL(timeGenerator, getTimePoint()).LR_RETURN(steady_clock::time_point {});

    SECTION("Events are processed once more than the number of simulation steps") {
        // Arrange
        presenter::InterpreterPresenter presenter { model, view, timeGeneratorFunction };

        // Act
        presenter.run();

        // Assert
        CHECK(processEventsCounter == steps + 1);
    }

    SECTION("Simulation steps are processed with the right time") {
        // Arrange
        using time_point = steady_clock::time_point;

        sequence seq;
        std::array timeOffsets = { time_point { 0ms }, time_point { 7ms }, time_point { 20ms } };

        // Require

        // Forbid any call of some methods except the ones under test
        FORBID_CALL(timeGenerator, getTimePoint());
        FORBID_CALL(model, simulateFor(_));

        // The first time query should be done right on the spot
        REQUIRE_CALL(timeGenerator, getTimePoint()).IN_SEQUENCE(seq).LR_RETURN(timeOffsets[0]);

        // Then the second query should be done the moment the run is executed, and the difference with the previous
        // time should be used for the simulation.
        REQUIRE_CALL(timeGenerator, getTimePoint()).IN_SEQUENCE(seq).LR_RETURN(timeOffsets[1]);
        REQUIRE_CALL(model, simulateFor(timeOffsets[1] - timeOffsets[0])).IN_SEQUENCE(seq);

        // Even the third query should decide the time used for the simulation.
        REQUIRE_CALL(timeGenerator, getTimePoint()).IN_SEQUENCE(seq).LR_RETURN(timeOffsets[2]);
        REQUIRE_CALL(model, simulateFor(timeOffsets[2] - timeOffsets[1])).IN_SEQUENCE(seq);

        presenter::InterpreterPresenter presenter { model, view, timeGeneratorFunction };

        presenter.run();
    }

    SECTION("The simulation receives the state of the currently pressed keys") {
        // Arrange
        sequence seq;
        presenter::InterpreterPresenter presenter { model, view, timeGeneratorFunction };

        std::array pressedKeys { std::vector { Key::Zero }, std::vector { Key::Eight, Key::A } };
        size_t pressedKeysIndex = 0;

        auto isKeyPressed = [&](const Key key) {
            auto& keys = pressedKeys[pressedKeysIndex];
            return std::ranges::find(keys, key) != std::end(keys);
        };

        // Require

        // The view returns the currently pressed keys
        ALLOW_CALL(view, isKeyPressed(_)).LR_RETURN(isKeyPressed(_1));

        // Forbid any call of setKey except the ones under test
        FORBID_CALL(model, setKey(_, _));

        // First step: process events, propagate the keys pressed, then simulate.
        REQUIRE_CALL(view, processEvents()).IN_SEQUENCE(seq).LR_RETURN(true);
        REQUIRE_CALL(model, setKey(_, _)).IN_SEQUENCE(seq).TIMES(16).WITH(_2 == isKeyPressed(_1));
        REQUIRE_CALL(model, simulateFor(_)).IN_SEQUENCE(seq);

        // Second step: the same sequence, with different keys pressed.
        REQUIRE_CALL(view, processEvents()).IN_SEQUENCE(seq).LR_RETURN(true).LR_SIDE_EFFECT(pressedKeysIndex++);
        REQUIRE_CALL(model, setKey(_, _)).IN_SEQUENCE(seq).TIMES(16).WITH(_2 == isKeyPressed(_1));
        REQUIRE_CALL(model, simulateFor(_)).IN_SEQUENCE(seq);

        // The event processing signals that there are no more steps.
        REQUIRE_CALL(view, processEvents()).IN_SEQUENCE(seq).LR_RETURN(false);

        // Act
        presenter.run();
    }

    SECTION("The audio is played accordingly to the interpreter state") {
        // Arrange
        sequence seq;
        presenter::InterpreterPresenter presenter { model, view, timeGeneratorFunction };

        bool isPlayingSound = false;

        // Require

        // The model returns the current audio state.
        ALLOW_CALL(model, isPlayingSound()).LR_RETURN(isPlayingSound);

        // First step: process events, simulate, then propagate the audio state.
        REQUIRE_CALL(view, processEvents()).IN_SEQUENCE(seq).LR_RETURN(true);
        REQUIRE_CALL(model, simulateFor(_)).IN_SEQUENCE(seq);
        REQUIRE_CALL(view, setSoundState(_)).IN_SEQUENCE(seq).WITH(_1 == false);

        // Second step: the same sequence, with different audio state.
        REQUIRE_CALL(view, processEvents()).IN_SEQUENCE(seq).LR_RETURN(true);
        REQUIRE_CALL(model, simulateFor(_)).IN_SEQUENCE(seq).LR_SIDE_EFFECT(isPlayingSound = true);
        REQUIRE_CALL(view, setSoundState(_)).IN_SEQUENCE(seq).WITH(_1 == true);

        // The event processing signals that there are no more steps.
        REQUIRE_CALL(view, processEvents()).IN_SEQUENCE(seq).LR_RETURN(false);

        // Act
        presenter.run();
    }

    SECTION("The screen is updated as last thing in a step with the interpreter state") {
        // Arrange
        sequence seq;
        presenter::InterpreterPresenter presenter { model, view, timeGeneratorFunction };

        std::array screenData = { std::array { false, true }, std::array { false, false } };
        size_t screenDataIndex = 0;

        auto getScreenData = [&] -> auto& {
            return screenData[screenDataIndex];
        };

        // Require

        // The model returns the currently selected screen data.
        ALLOW_CALL(model, getScreenData()).LR_RETURN(getScreenData());

        // Forbid any call of setImage except the ones under test
        FORBID_CALL(view, setImage(_));

        // First step: process events, set other outputs (the sound state), then update the screen
        REQUIRE_CALL(view, processEvents()).IN_SEQUENCE(seq).LR_RETURN(true);
        REQUIRE_CALL(view, setSoundState(_)).IN_SEQUENCE(seq);
        REQUIRE_CALL(view, setImage(_)).IN_SEQUENCE(seq).WITH(_1[0] != _1[1]);

        // Second step: the same sequence, with different screen data
        REQUIRE_CALL(view, processEvents()).IN_SEQUENCE(seq).LR_RETURN(true).LR_SIDE_EFFECT(screenDataIndex++);
        REQUIRE_CALL(view, setSoundState(_)).IN_SEQUENCE(seq);
        REQUIRE_CALL(view, setImage(_)).IN_SEQUENCE(seq).WITH(_1[0] == _1[1]);

        // The event processing signals that there are no more steps.
        REQUIRE_CALL(view, processEvents()).IN_SEQUENCE(seq).LR_RETURN(false);

        // Act
        presenter.run();
    }
}
