module;
#include <array>
#include <stdexcept>
#include <SDL3/SDL.h>
export module UI:KeyboardInput;
export import Chip8Key;

namespace ui {
    /** @brief Reads CHIP-8 key states from the keyboard through SDL. */
    export class KeyboardInput {
        public:
            /**
             * @brief Returns whether the given CHIP-8 key is pressed.
             *
             * @throws std::out_of_range if the key is invalid.
             */
            [[nodiscard]] bool isPressed(const chip8::Key key) const {
                const auto *keys = SDL_GetKeyboardState(nullptr);
                constexpr std::array scancodes = {
                    SDL_SCANCODE_X, SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3,
                    SDL_SCANCODE_Q, SDL_SCANCODE_W, SDL_SCANCODE_E, SDL_SCANCODE_A,
                    SDL_SCANCODE_S, SDL_SCANCODE_D, SDL_SCANCODE_Z, SDL_SCANCODE_C,
                    SDL_SCANCODE_4, SDL_SCANCODE_R, SDL_SCANCODE_F, SDL_SCANCODE_V
                };
                if (static_cast<int>(key) >= scancodes.size() || static_cast<int>(key) < 0) {
                    throw std::out_of_range("Invalid key");
                }
                return keys[scancodes[static_cast<int>(key)]];
            }
    };
}
