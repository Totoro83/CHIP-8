module;
#include <bitset>
#include <cstdint>
#include <stdexcept>
export module Interpreter:Keys;

namespace chip8 {
    /** @brief Keys accessible by the interpreter */
    export enum class Key {
        Zero = 0x0,
        One = 0x1,
        Two = 0x2,
        Three = 0x3,
        Four = 0x4,
        Five = 0x5,
        Six = 0x6,
        Seven = 0x7,
        Eight = 0x8,
        Nine = 0x9,
        A = 0xA,
        B = 0xB,
        C = 0xC,
        D = 0xD,
        E = 0xE,
        F = 0xF,
    };

    class Keys {
        public:
            void setKey(const Key key, const bool isPressed) {
                m_keys[getKeyIndex(key)] = isPressed;
            }

            [[nodiscard]] bool isKeySet(const Key key) const {
                return m_keys[getKeyIndex(key)];
            }

            [[nodiscard]] bool wasKeySet(const Key key) const {
                return m_previousKeys[getKeyIndex(key)];
            }

            void updatePreviousKeys() noexcept {
                m_previousKeys = m_keys;
            }

        private:
            std::bitset<16> m_keys { };
            std::bitset<16> m_previousKeys { };

            [[nodiscard]] uint8_t getKeyIndex(Key key) const;
    };
}
