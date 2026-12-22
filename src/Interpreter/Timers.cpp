module;
#include <chrono>
module Interpreter;
import :Timers;

namespace chip8 {
    void Timers::decrementBy(const Duration duration) noexcept {
        advanceBy(m_delayTimer, duration);
        advanceBy(m_soundTimer, duration);
    }

    void Timers::advanceBy(Duration& timer, const Duration duration) noexcept {
        if (timer <= duration) {
            timer = Duration::zero();
        } else {
            timer -= duration;
        }
    }
}
