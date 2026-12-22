module;
#include <chrono>
export module Interpreter:Timers;

namespace chip8 {
    export enum class Timer {
        Delay,
    };

    class Timers final {
        public:
            using Duration = std::chrono::duration<uintmax_t, std::ratio<1, 3'000'000'000>>;

            decltype(auto) timer(Timer timer) noexcept {
                return (m_delayTimer);
            }

            void advanceBy(const Duration duration) noexcept {
                if (m_delayTimer <= duration) {
                    m_delayTimer = Duration::zero();
                } else {
                    m_delayTimer -= duration;
                }
            }

        private:
            Duration m_delayTimer { };
    };
}
