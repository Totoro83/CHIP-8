import Interpreter;
import UI;

int main() {
    using namespace chip8;
    using namespace ui;

    constexpr size_t initialPixelSize = 16;
    Application app;
    auto window = app.createWindow("chip8", Screen::width * initialPixelSize, Screen::height * initialPixelSize);
    while (app.waitForNextFrame()) { }
}
