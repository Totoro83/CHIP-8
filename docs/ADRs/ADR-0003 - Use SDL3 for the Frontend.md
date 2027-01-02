# ADR-0003: Use SDL3 for the Frontend

## Date

2026-12-25

## Status

Implemented

## Context

For the frontend, some features are needed, included:

- Show a framebuffer
- Play a buzzer
- Receive keyboard input

Some other features are not needed now, but it could be added in the future. For this, it is desirable to have the
following characteristics in whatever solution is chosen:

- Portability, including platforms like web browsers
- Some support (direct or through other libraries) to easily write UI
- Support for other input devices

## Decision

Use [SDL3](https://www.libsdl.org/) as the library for the frontend.

SDL is cross-platform, provides easy to use 2D rendering, audio support, and various input devices support. It also
supports web browsers through [Emscripten](https://emscripten.org/), and there exist libraries like
[Dear ImGui](https://github.com/ocornut/imgui) for UI development.

It's ease of use and the complete coverage of all the required and desirable features makes it a perfect choice
for the frontend.

## Alternatives considered

- [SDL2](https://wiki.libsdl.org/SDL2/FrontPage)
    - Still quite supported and very mature
    - Supports all the required and optional features
    - Official support for WebAssembly
    - It is probably better to use SDL3 for a new project
    - There are features in SDL3, like `SDL_LOGICAL_PRESENTATION_INTEGER_SCALE`, that can be useful to simplify the
      frontend logic.
- [raylib](https://www.raylib.com/)
    - Even simpler than SDL3
    - Supports all the required and optional features
    - Support for WebAssembly
    - There are various possibilities for UI, but they are worse than SDL3
        - Dear ImGui is supported, but the integration is less standardized than SDL3
        - [raygui](https://github.com/raysan5/raygui) is a perfectly integrated UI library, but it is less powerful than
          SDL3
- [SFML](https://www.sfml-dev.org/)
    - Even simpler than SDL3
    - C++ (not C) library
    - There is no WebAssembly official support
- [Allegro](https://liballeg.org/)
    - Support for most of the features
    - Worse support for UI libraries than SDL3
    - Even if there is some support for WebAssembly, I'm not sure if it is official, and it is not as mature as with
      SDL3
- [Qt](https://www.qt.io/)
    - Support for all the required and optional features
    - Probably too much for a chip8 interpreter
    - Not ideal for an in-game UI
    - While it is possible to use it with a project that uses MIT license, the licensing is more complex compared to
      other options
    - Official support for WebAssembly, but not every module is supported
- Native or low level APIs
    - Maximum flexibility and control
    - Requires more effort to implement and maintain
    - Every supported platform would probably require specific effort to support

## Consequences

- The frontend can use SDL3 for any of the features it provides, like windowing, 2D rendering, audio, and input.
- SDL3 is an external dependency, that requires additional effort to integrate and manage.
- The project could support optional features, like UI or support for additional platforms, even if this could require
  some additional work and other libraries. However, these features won't be supported in the MVP, and will be
  reevaluated later.
