module;
#include <chrono>
#include <ranges>
module InterpreterPresenter;

namespace presenter {
    void InterpreterPresenter::run() {
        using namespace chip8;
        using namespace ui;

        while (m_view.processEvents()) {
            for (int i = 0; i < 16; ++i) {
                const auto key = static_cast<Key>(i);
                m_model.setKey(key, m_view.isKeyPressed(key));
            }

            auto newTimePoint = m_getCurrentTimePoint();
            auto timePassed = newTimePoint - m_lastTimePoint;
            m_model.simulateFor(std::chrono::duration_cast<Interpreter::Duration>(timePassed));
            m_lastTimePoint = newTimePoint;

            m_view.setSoundState(m_model.isPlayingSound());

            std::vector<Color> pixels = m_model.getScreenData()
                    | std::views::transform([](auto value) { return value ? Color::White : Color::Black; })
                    | std::ranges::to<std::vector<Color>>();
            m_view.setImage(pixels);
        }
    }
}
