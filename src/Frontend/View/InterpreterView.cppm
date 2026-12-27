module;
#include <chrono>
#include <concepts>
#include <cstdint>
#include <functional>
#include <random>
#include <ranges>
export module InterpreterView;
import Interpreter;
import UI;

/** @brief Owns a CHIP-8 interpreter and its framebuffer window. */
export class InterpreterView {
    public:
        /**
         * @brief Creates a view and copies a ROM into the interpreter's program memory.
         *
         * @throw std::length_error if the rom is too large for the interpreter
         */
        explicit InterpreterView(std::ranges::input_range auto&& rom)
            requires std::same_as<std::ranges::range_value_t<decltype(rom)>, uint8_t> : m_interpreter {
            std::chrono::duration_cast<chip8::Interpreter::Duration>(std::chrono::milliseconds { 1 }),
            [this] { return generateRandomNumber(); }
        } {
            auto data = m_interpreter.getDataRange();

            if (rom.size() > data.size()) {
                throw std::length_error("the ROM is too large for the interpreter");
            }

            std::ranges::copy(rom, data.begin());
        }

        /** @brief Run the interpreter view */
        void run() noexcept {
            using namespace chip8;
            using namespace ui;

            while (m_app.processEvents()) {
                auto& frameBuffer = m_window.frameBuffer();

                m_interpreter.simulateFor(std::chrono::duration_cast<Interpreter::Duration>(m_window.getDeltaTime()));

                std::ranges::copy(m_interpreter.getScreenData() | std::views::transform([](auto value) {
                    return value ? Color::White : Color::Black;
                }), frameBuffer.begin());

                m_window.Update();
            }
        }

    private:
        uint8_t generateRandomNumber() {
            return m_distribution(m_generator);
        }

        static constexpr size_t initialPixelSize = 16;
        std::mt19937 m_generator { std::random_device { }() };
        std::uniform_int_distribution<> m_distribution { 0, 0xFF };
        ui::Application m_app { };
        ui::FramebufferWindow m_window = m_app.createFramebufferWindow(
                "chip8", ui::Size { chip8::Screen::width, chip8::Screen::height }, initialPixelSize);
        chip8::Interpreter m_interpreter;
};
