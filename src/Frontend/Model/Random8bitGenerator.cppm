module;
#include <cstdint>
#include <random>
export module Chip8Model:RandomNumberGenerator;

namespace model {
    /** @brief Generates uniformly distributed pseudorandom 8-bit values. */
    export class Random8bitGenerator {
        public:
            explicit Random8bitGenerator(const unsigned seed = std::random_device { }()) : m_generator { seed } { }

            /** @brief Generates a value in the inclusive range [0, 255]. */
            [[nodiscard]] uint8_t operator()() noexcept {
                return m_distribution(m_generator);
            }

        private:
            std::mt19937 m_generator;
            std::uniform_int_distribution<> m_distribution { 0, 0xFF };
    };
}
