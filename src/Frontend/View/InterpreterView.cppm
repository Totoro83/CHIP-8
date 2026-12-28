module;
#include <chrono>
#include <concepts>
#include <functional>
#include <random>
#include <ranges>
#include <SDL3/SDL.h>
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
            requires std::same_as<std::ranges::range_value_t<decltype(rom)>, uint8_t> :
            m_audioSineWave { m_application.createSineWave(4000) },
            m_interpreter {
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

            while (m_application.processEvents()) {
                auto *keys = SDL_GetKeyboardState(nullptr);
                m_interpreter.setKey(Key::Zero, keys[SDL_SCANCODE_X]);
                m_interpreter.setKey(Key::One, keys[SDL_SCANCODE_1]);
                m_interpreter.setKey(Key::Two, keys[SDL_SCANCODE_2]);
                m_interpreter.setKey(Key::Three, keys[SDL_SCANCODE_3]);
                m_interpreter.setKey(Key::Four, keys[SDL_SCANCODE_Q]);
                m_interpreter.setKey(Key::Five, keys[SDL_SCANCODE_W]);
                m_interpreter.setKey(Key::Six, keys[SDL_SCANCODE_E]);
                m_interpreter.setKey(Key::Seven, keys[SDL_SCANCODE_A]);
                m_interpreter.setKey(Key::Eight, keys[SDL_SCANCODE_S]);
                m_interpreter.setKey(Key::Nine, keys[SDL_SCANCODE_D]);
                m_interpreter.setKey(Key::A, keys[SDL_SCANCODE_Z]);
                m_interpreter.setKey(Key::B, keys[SDL_SCANCODE_C]);
                m_interpreter.setKey(Key::C, keys[SDL_SCANCODE_4]);
                m_interpreter.setKey(Key::D, keys[SDL_SCANCODE_R]);
                m_interpreter.setKey(Key::E, keys[SDL_SCANCODE_F]);
                m_interpreter.setKey(Key::F, keys[SDL_SCANCODE_V]);

                auto& frameBuffer = m_window.frameBuffer();

                m_interpreter.simulateFor(std::chrono::duration_cast<Interpreter::Duration>(m_window.getDeltaTime()));

                m_audioSineWave.setPlaying(m_interpreter.isPlayingSound());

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
        ui::Application m_application { };
        ui::AudioSineWave m_audioSineWave;
        ui::FramebufferWindow m_window = m_application.createFramebufferWindow(
                "Chip-8", ui::Size { chip8::Screen::width, chip8::Screen::height }, initialPixelSize);
        chip8::Interpreter m_interpreter;
};
