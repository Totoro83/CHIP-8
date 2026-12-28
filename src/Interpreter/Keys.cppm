module;
#include <bitset>
#include <cstdint>
export module Interpreter:Keys;
export import Chip8Key;

namespace chip8 {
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
