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

            decltype(auto) timer(Timer timer) {
                return (m_delayTimer);
            }

        private:
            Duration m_delayTimer { };
    };
}
