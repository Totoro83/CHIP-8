module;
#include <compare>
#include <cstdint>
export module Color;

namespace ui {
    /** @brief An RGBA color with 8-bit channels and an opaque default alpha. */
    export struct Color {
        /** @brief The red channel. Initialized to 0. */
        uint8_t r { };
        /** @brief The green channel. Initialized to 0. */
        uint8_t g { };
        /** @brief The blue channel. Initialized to 0. */
        uint8_t b { };
        /** @brief The alpha channel, initialized to fully opaque. */
        uint8_t a { 0xFF };

        /** @brief Compares all RGBA channels for equality. */
        constexpr bool operator==(const Color&) const = default;

        static const Color Black;
        static const Color White;
    };

    inline const Color Color::Black { .r = 0x00, .g = 0x00, .b = 0x00, .a = 0xFF };
    inline const Color Color::White { .r = 0xFF, .g = 0xFF, .b = 0xFF, .a = 0xFF };
}
