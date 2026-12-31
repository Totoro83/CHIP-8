# CHIP-8

This is yet another CHIP-8 interpreter. Why another one? First of all, why not! And second, I wanted to refresh my C++
and explore modern C++ with a project simple enough to finish in a reasonable amount of time.

The implementation is working, supporting the whole standard CHIP-8 instruction set, timers, graphics, buzzer and
keyboard input. It is still quite simple, and it is possible I'll add some features in the future. Some notable things
missing are quirks (yep, some ROMs could not work because of this), supports only one type of rom (CH8), and there is no
way to configure it.

It currently only support the MSVC toolkit, so, while the code is portable, it is possible to build it for Windows only.

For a more detailed description of the components and their status, see the [project overview](docs/PROJECT.md) and the
[architecture document](docs/ARCHITECTURE.md).

## Requirements

- A version of the Microsoft Visual C++ (MSVC) toolchain for Windows that supports C++23 and C++ modules (tested with
  version 19.51.36260)
- CMake 3.28 or later.
- An internet connection for the first build if SDL3 (or the test dependencies) is not already fetched.

SDL3 is required (and automatically fetched) for the frontend. Catch2 and Trompeloeil are required (and automatically
fetched) by the tests.

## Build

From the repository root, configure and build the project:

```powershell
cmake -S . -B build
cmake --build build --config Release
```

`--config Release` works with multi-config generators such as Visual Studio. With single-config generators such as
Ninja, you can set the configuration when generating the build files, for example with `-DCMAKE_BUILD_TYPE=Release`.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

To run the tests:

```powershell
ctest --test-dir build -C Release --output-on-failure
```

or, with ninja:

```powershell
ctest --test-dir build --output-on-failure
```

## Run

Pass the path to a CHIP-8 ROM as the first argument. The Timendus ROMs are included as a git submodule, and they have
their corresponding license (GPL-3), check the submodule for more information. Other ROMs are not included in this
repository; make sure you have the right to use any ROM you obtain.

For example, with the Visual Studio generator and a ROM in the `roms` directory, you can start the interpreter this way:

```powershell
.\build\Release\CHIP-8.exe .\roms\example.ch8
```

With a single-config generator, the executable is usually located at `build\CHIP-8.exe` rather than
`build\Release\CHIP-8.exe`.

The default keyboard mapping is:

| CHIP-8 keypad | Corresponding PC keyboard |
|:-------------:|:-------------------------:|
|   `1 2 3 C`   |         `1 2 3 4`         |
|   `4 5 6 D`   |         `Q W E R`         |
|   `7 8 9 E`   |         `A S D F`         |
|   `A 0 B F`   |         `Z X C V`         |

To exit the interpreter, close the window.

## Documentation

- [Project overview and goals](docs/PROJECT.md)
- [Architecture and tests](docs/ARCHITECTURE.md)
- [Architecture Decision Records (ADR) index](docs/ADRs/Index.md)
- [Project license](LICENSE)
- [Third-party notices](THIRD_PARTY_NOTICES.md)