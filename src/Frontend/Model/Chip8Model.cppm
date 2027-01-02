module;
#include <chrono>
#include <functional>
#include <random>
#include <span>
export module Chip8Model;
import MVPInterfaces;
import Interpreter;
export import :RandomNumberGenerator;

namespace model {
    /** @brief CHIP-8 implementation of the interpreter Model */
    export class Chip8Model : public Model {
        public:
            explicit Chip8Model(std::function<uint8_t()> randomNumberGenerator,
                                const chip8::Quirks quirks = chip8::Quirks::None) :
                m_interpreter {
                    std::chrono::milliseconds { 1 }, quirks, std::move(randomNumberGenerator)
                } { }

            void simulateFor(const std::chrono::duration<double> duration) noexcept override {
                m_interpreter.simulateFor(std::chrono::duration_cast<chip8::Interpreter::Duration>(duration));
            }

            [[nodiscard]] bool isPlayingSound() const noexcept override {
                return m_interpreter.isPlayingSound();
            }

            void setKey(const chip8::Key key, const bool set) override {
                m_interpreter.setKey(key, set);
            }

            [[nodiscard]] std::span<const bool> getScreenData() noexcept override {
                return m_interpreter.getScreenData();
            }

            void loadROM(const std::span<const uint8_t> rom) override {
                auto data = m_interpreter.getDataRange();

                if (rom.size() > data.size()) {
                    throw std::length_error("the ROM is too large for the interpreter");
                }

                std::ranges::copy(rom, data.begin());
            }

        private:
            chip8::Interpreter m_interpreter;
    };
}
