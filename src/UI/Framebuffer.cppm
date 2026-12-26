module;
#include <array>
#include <mdspan>
#include <memory>
#include <SDL3/SDL.h>
export module UI:Framebuffer;
import :Color;

namespace ui {
    export template <size_t FrameBufferWidth, size_t FrameBufferHeight>
    class FramebufferWindow;

    /** @brief Stores a fixed-size framebuffer. */
    export template <size_t Width, size_t Height>
    class Framebuffer final : std::array<Color, Width * Height> {
        friend class FramebufferWindow<Width, Height>;

        using base = std::array<Color, Width * Height>;

        public:
            /** @brief The pixel type stored in the framebuffer. */
            using value_type = base::value_type;
            /** @brief The type used to represent indices and sizes. */
            using size_type = base::size_type;
            /** @brief A mutable reference to a pixel. */
            using reference = base::reference;
            /** @brief A read-only reference to a pixel. */
            using const_reference = base::const_reference;
            /** @brief A mutable iterator over the pixels. */
            using iterator = base::iterator;
            /** @brief A read-only iterator over the pixels. */
            using const_iterator = base::const_iterator;

            /** @brief The fixed two-dimensional pixel extents. */
            using extents_type = std::extents<size_type, Width, Height>;
            /** @brief A mutable two-dimensional view of the pixels. */
            using view_type = std::mdspan<value_type, extents_type, std::layout_left>;
            /** @brief A read-only two-dimensional view of the pixels. */
            using const_view_type = std::mdspan<const value_type, extents_type, std::layout_left>;

            /** @brief The width of the framebuffer in pixels. */
            static constexpr size_type width = extents_type::static_extent(0);
            /** @brief The height of the framebuffer in pixels. */
            static constexpr size_type height = extents_type::static_extent(1);

            /** @brief Provides bounds-checked access to a pixel. */
            using base::at;
            /** @brief Provides unchecked access to a pixel. */
            using base::operator[];
            /** @brief Returns an iterator to the first pixel. */
            using base::begin;
            /** @brief Returns an iterator past the last pixel. */
            using base::end;
            /** @brief Returns a read-only iterator to the first pixel. */
            using base::cbegin;
            /** @brief Returns a read-only iterator past the last pixel. */
            using base::cend;
            /** @brief Returns the number of pixels in the framebuffer. */
            using base::size;
            /** @brief Checks whether the framebuffer contains no pixels. */
            using base::empty;
            /** @brief Fills every pixel with the given value. */
            using base::fill;

            /** @brief Returns a mutable two-dimensional view of the image pixels. */
            [[nodiscard]] view_type view2D() noexcept {
                return view_type { base::data() };
            }

            /** @brief Returns a read-only two-dimensional view of the image pixels. */
            [[nodiscard]] const_view_type view() const noexcept {
                return const_view_type { base::data() };
            }

            /** @brief Exchanges the pixel contents with another framebuffer. */
            void swap(Framebuffer& other) noexcept {
                base::swap(other);
            }

            /** @brief Exchanges the contents of two framebuffers. */
            friend void swap(Framebuffer& lhs, Framebuffer& rhs) noexcept {
                lhs.swap(rhs);
            }

        private:
            explicit Framebuffer(SDL_Renderer& renderer) :
                m_texture {
                    SDL_CreateTexture(&renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING,
                                      static_cast<int>(Width), static_cast<int>(Height)),
                    &SDL_DestroyTexture
                }, m_renderer { renderer } {
                SDL_SetTextureScaleMode(m_texture.get(), SDL_SCALEMODE_NEAREST);
                Render();
            }

            void Render() {
                SDL_UpdateTexture(m_texture.get(), nullptr, reinterpret_cast<const uint8_t*>(base::data()),
                                  Width * sizeof(Color));
                SDL_RenderTexture(&m_renderer, m_texture.get(), nullptr, nullptr);
                SDL_RenderPresent(&m_renderer);
            }

            std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)> m_texture;
            SDL_Renderer& m_renderer;
    };
}
