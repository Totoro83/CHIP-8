module;
#include <array>
#include <mdspan>
export module Interpreter:Screen;

namespace chip8 {
    inline constexpr auto screen_width = 0x40;
    inline constexpr auto screen_height = 0x20;

    export class Screen final : std::array<bool, screen_width * screen_height> {
        /** @brief The base array type storing the screen pixels. */
        using base = std::array<bool, screen_width * screen_height>;

        public:
            /** @brief The type of values stored for screen pixels. */
            using value_type = value_type;
            /** @brief The type used to represent the number of pixels. */
            using size_type = size_type;
            /** @brief The type of references to screen pixels. */
            using reference = reference;
            /** @brief The type of const references to screen pixels. */
            using const_reference = const_reference;
            /** @brief The type of iterators over screen pixels. */
            using iterator = iterator;
            /** @brief The type of const iterators over screen pixels. */
            using const_iterator = const_iterator;

            /** @brief The extents describing the screen's width and height. */
            using extents_type = std::extents<size_type, screen_width, screen_height>;
            /** @brief The width of the screen in pixels. */
            static constexpr size_type width = extents_type::static_extent(0);
            /** @brief The height of the screen in pixels. */
            static constexpr size_type height = extents_type::static_extent(1);
            /** @brief The type of a mutable two-dimensional view of the screen pixels. */
            using view_type = std::mdspan<value_type, extents_type, std::layout_right>;
            /** @brief The type of a read-only two-dimensional view of the screen pixels. */
            using const_view_type = std::mdspan<const value_type, extents_type, std::layout_right>;

            /** @brief Provides checked access to a screen pixel. */
            using base::at;
            /** @brief Provides unchecked access to a screen pixel. */
            using base::operator[];
            /** @brief Returns an iterator to the first screen pixel. */
            using base::begin;
            /** @brief Returns an iterator past the last screen pixel. */
            using base::end;
            /** @brief Returns a const iterator to the first screen pixel. */
            using base::cbegin;
            /** @brief Returns a const iterator past the last screen pixel. */
            using base::cend;
            /** @brief Returns the number of screen pixels. */
            using base::size;
            /** @brief Checks whether the screen contains no pixels. */
            using base::empty;
            /** @brief Fills the screen pixels with the specified value. */
            using base::fill;

            /** @brief Returns a two-dimensional view of the screen pixels. */
            [[nodiscard]] view_type view2D() noexcept {
                return view_type { data() };
            }

            /** @brief Returns a read-only two-dimensional view of the screen pixels. */
            [[nodiscard]] const_view_type view() const noexcept {
                return const_view_type { data() };
            }

            /** @brief Exchanges the contents with another screen. */
            void swap(Screen& other) noexcept {
                base::swap(other);
            }

            /** @brief Exchanges the contents of two screens. */
            friend void swap(Screen& lhs, Screen& rhs) noexcept {
                lhs.swap(rhs);
            }
    };
}
