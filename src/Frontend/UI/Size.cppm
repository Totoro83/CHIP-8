export module UI:Size;

namespace ui {
    /** @brief Represents immutable two-dimensional dimensions. */
    export struct Size {
        /** @brief The width. */
        const size_t width;
        /** @brief The height. */
        const size_t height;

        /** @brief Creates a size with the given dimensions. */
        Size(const size_t width, const size_t height) : width(width), height(height) { }
    };
}
