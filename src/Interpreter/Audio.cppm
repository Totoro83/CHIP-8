export module Interpreter:Audio;

namespace chip8 {
    class Audio final {
        public:
            [[nodiscard]] decltype(auto) isPlayingSound(this auto&& self) noexcept {
                return (self.m_isPlayingSound);
            }

        private:
            bool m_isPlayingSound { };
    };
}
