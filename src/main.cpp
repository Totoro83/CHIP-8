import Interpreter;
import UI;

int main() {
    using namespace chip8;
    using namespace ui;

    constexpr size_t initialPixelSize = 16;
    Application app;
    auto window = app.createFramebufferWindow<Screen::width, Screen::height>("chip8", Screen::width * initialPixelSize,
                                                                             Screen::height * initialPixelSize);
    auto& frameBuffer = window.frameBuffer();
    const auto frameBuffer2D = frameBuffer.view2D();
    for (int x = 0; x < Screen::width; ++x) {
        for (int y = 0; y < Screen::height; ++y) {
            frameBuffer2D[x, y] = (x + y) % 2 == 0 ? Color::White : Color::Black;
        }
    }
    while (app.processEvents()) {
        window.Update();
    }
}
