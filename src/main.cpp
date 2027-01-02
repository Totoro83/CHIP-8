#include <cstdlib>
#include <exception>
#include <iostream>
import Interpreter;
import UI;
import InterpreterPresenter;
import SDLView;
import Chip8Model;
import ParseCLI;

int main(int argc, char *argv[]) {
    try {
        auto configuration = cli::parseArguments(argc, argv);

        model::Chip8Model model { model::Random8bitGenerator { }, configuration.quirks };
        view::SDLView view { ui::Size { chip8::Screen::width, chip8::Screen::height } };
        presenter::InterpreterPresenter interpreterPresenter { model, view };

        interpreterPresenter.loadROM(configuration.rom);
        interpreterPresenter.run();
    } catch (const cli::parseError& e) {
        return e.exit_code;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
