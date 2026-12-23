module;
#include <stdexcept>
module Interpreter;

namespace chip8 {
    uint8_t Keys::getKeyIndex(const Key key) const {
        const auto keyIndex = static_cast<uint8_t>(key);
        if (keyIndex >= m_keys.size()) {
            throw std::out_of_range("Key index out of range");
        }
        return keyIndex;
    }
}
