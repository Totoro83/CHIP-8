module;
#include <algorithm>
#include <mdspan>
#include <memory>
#include <stdexcept>
#include <vector>
#include <SDL3/SDL.h>
export module UI:Framebuffer;
import :Color;
import :Size;

namespace ui {
    class FramebufferWindow;

    /** @brief Stores a framebuffer with runtime dimensions. */
    export class Framebuffer final : std::vector<Color> {
        friend class FramebufferWindow;

        using base = std::vector<Color>;

        public:
            /** @brief The pixel type stored in the framebuffer. */
            using value_type = value_type;
            /** @brief The type used to represent indices and sizes. */
            using size_type = size_type;
            /** @brief A mutable reference to a pixel. */
            using reference = reference;
            /** @brief A read-only reference to a pixel. */
            using const_reference = const_reference;
            /** @brief A mutable iterator over the pixels. */
            using iterator = iterator;
            /** @brief A read-only iterator over the pixels. */
            using const_iterator = const_iterator;

            /** @brief The two-dimensional pixel extents. */
            using extents_type = std::dextents<size_type, 2>;
            /** @brief A mutable two-dimensional view of the pixels. */
            using view_type = std::mdspan<value_type, extents_type>;
            /** @brief A read-only two-dimensional view of the pixels. */
            using const_view_type = std::mdspan<const value_type, extents_type>;

            /** @brief The width of the framebuffer in pixels. */
            const size_type m_width;
            /** @brief The height of the framebuffer in pixels. */
            const size_type m_height;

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
            void fill(const value_type& value) {
                std::fill(begin(), end(), value);
            }

            /** @brief Returns a mutable two-dimensional view of the image pixels. */
            [[nodiscard]] view_type view2D() noexcept {
                return view_type { data(), m_width, m_height };
            }

            /** @brief Returns a read-only two-dimensional view of the image pixels. */
            [[nodiscard]] const_view_type view() const noexcept {
                return const_view_type { data(), m_width, m_height };
            }

            /** @brief Exchanges the pixel contents with another framebuffer. */
            void swap(Framebuffer& other) {
                if (m_width != other.m_width || m_height != other.m_height)
                    throw std::invalid_argument("Framebuffer dimensions must match");
                base::swap(other);
            }

            /** @brief Exchanges the contents of two framebuffers. */
            friend void swap(Framebuffer& lhs, Framebuffer& rhs) {
                lhs.swap(rhs);
            }

        private:
            explicit Framebuffer(SDL_Renderer& renderer, Size size) :
                base(size.width * size.height), m_width { size.width }, m_height { size.height },
                m_texture {
                    SDL_CreateTexture(&renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING,
                                      static_cast<int>(m_width), static_cast<int>(m_height)),
                    &SDL_DestroyTexture
                }, m_renderer { renderer } {
                SDL_SetTextureScaleMode(m_texture.get(), SDL_SCALEMODE_NEAREST);
                Render();
            }

            void Render() {
                // It would be possible to lock the texture and change the pixels directly in the SDL allocated buffer.
                // Another optimization would be to use a different representation in Screen.
                // These optimizations are probably unnecessary, though, since there aren't many pixels to copy, and I
                // prefer to keep things simple and avoid direct pointer manipulation unless profiling data shows that a
                // change is needed.
                std::vector<Color> m_renderBuffer { m_width * m_height };

                for (size_type y = 0; y < m_height; ++y) {
                    for (size_type x = 0; x < m_width; ++x) {
                        m_renderBuffer[y * m_width + x] = view2D()[x, y];
                    }
                }

                SDL_UpdateTexture(m_texture.get(), nullptr, m_renderBuffer.data(),
                                  static_cast<int>(m_width * sizeof(Color)));
                SDL_RenderTexture(&m_renderer, m_texture.get(), nullptr, nullptr);
                SDL_RenderPresent(&m_renderer);
            }

            std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)> m_texture;
            SDL_Renderer& m_renderer;
    };
}
