module;
#include <chrono>
export module Interpreter:Timers;

namespace chip8 {
    export enum class Timer {
        Delay,
        Sound,
    };

    class Timers final {
        public:
            using Duration = std::chrono::duration<uintmax_t, std::ratio<1, 3'000'000'000>>;

            decltype(auto) timer(this auto&& self, const Timer timer) noexcept {
                switch (timer) {
                    case Timer::Sound:
                        return (self.m_soundTimer);
                    case Timer::Delay:
                    default:
                        return (self.m_delayTimer);
                }
            }

            void decrementBy(Duration duration) noexcept;

        private:
            static void advanceBy(Duration& timer, Duration duration) noexcept;

            Duration m_delayTimer { };
            Duration m_soundTimer { };
    };
}
