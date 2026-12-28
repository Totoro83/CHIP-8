module;
#include <chrono>
#include <concepts>
#include <functional>
#include <random>
#include <ranges>
export module InterpreterPresenter;
import Interpreter;
import UI;
import MVPInterfaces;

namespace presenter {
    /** @brief Coordinates the interpreter model and view. */
    export class InterpreterPresenter {
        public:
            explicit InterpreterPresenter(model::Model& model, view::View& view,
                                          std::function<std::chrono::steady_clock::time_point()> getCurrentTimePoint =
                                                  std::chrono::steady_clock::now) :
                m_model { model }, m_view { view },
                m_getCurrentTimePoint { std::move(getCurrentTimePoint) },
                m_lastTimePoint { m_getCurrentTimePoint() } { }

            void loadROM(const std::span<const uint8_t> rom) const {
                m_model.loadROM(rom);
            }

            /** @brief Process events and update the model and view until the view stops. */
            void run();

        private:
            model::Model& m_model;
            view::View& m_view;
            std::function<std::chrono::steady_clock::time_point()> m_getCurrentTimePoint;
            std::chrono::steady_clock::time_point m_lastTimePoint;
    };
}
