# Architecture

## Purpose and status

This document describes the current architecture of the CHIP-8 interpreter. The project has reached the MVP (Minimum
Viable Product) status defined at the outset: it provides a complete CHIP-8 implementation that works fully according
to the chosen specifications, without quirks or configurability. For more information about the initial goals, read the
[project overview](PROJECT.md).

As described in [ADR-0001](ADRs/ADR-0001%20-%20Separate%20Interpreter%20Core%20into%20a%20Static%20Library.md), the
interpreter and frontend have been separated, and the interpreter is completely independent of concerns unrelated to
CHIP-8.

## Overview

```mermaid
flowchart LR
    classDef dashed fill:none stroke-dasharray:5 5

    ROM([ROM])

    subgraph Application[Application]
        App["CHIP-8<br/>startup and ROM loading"]
    end

    subgraph Libraries[Project libraries]
        Frontend
        Interpreter
        Common["Common<br/>shared types"]
    end

    subgraph External[External dependencies]
        SDL3{{SDL3}}
    end

    ROM -->|bytes| App
    App --> Frontend
    App --> Interpreter
    Frontend --> Interpreter
    Frontend --> Common
    Interpreter --> Common
    Frontend --> SDL3

    class External dashed
```

The project consists of a small executable and several libraries:

| Target        | Responsibilities                                                                                         | Main dependencies                        |
|---------------|----------------------------------------------------------------------------------------------------------|------------------------------------------|
| `CHIP-8`      | Application entry point; loads the ROM and wires together the frontend and interpreter components.       | `Frontend`, `Interpreter`                |
| `Common`      | Defines types shared across project components.                                                          | —                                        |
| `Interpreter` | Implements the CHIP-8 virtual machine, independently of the frontend and SDL.                            | `Common`                                 |
| `Frontend`    | Implements the Model–View–Presenter (MVP) frontend, including the CHIP-8 model and the SDL3-backed view. | `Interpreter`, `Common`; SDL3 (external) |

## Components

### Application startup

`src/main.cpp` is the entry point. It reads the ROM path from a command-line argument, creates the model, view, and
presenter, and starts the simulation. This part of the application is currently quite simple; some of it could be
moved elsewhere later, especially the code that parses command-line arguments and loads the ROM.

### Frontend architecture

```mermaid
flowchart LR
    classDef dashed fill:none, stroke-dasharray:5 5

    ROM([ROM])
    SDL3{{SDL3}}

    subgraph Application[Application]
        App["Orchestrator (main.cpp)"]
    end

    subgraph Frontend[Frontend]
        Presenter[InterpreterPresenter]

        subgraph ModelImplementation[Model]
            ModelInterface["Model interface"]
            Chip8Model
        end

        subgraph ViewImplementation[View]
            ViewInterface["View interface"]
            SDLView
        end

        UI
    end

    Interpreter
    Common["Common<br/>shared types"]

    ROM -->|bytes| App
    App -->|creates and starts| Presenter
    App -.->|creates and injects| Chip8Model
    App -.->|creates and injects| SDLView
    App -->|loads ROM into| Chip8Model
    Presenter -->|uses| ModelInterface
    Presenter -->|uses| ViewInterface
    Chip8Model -.->|implements| ModelInterface
    SDLView -.->|implements| ViewInterface
    SDLView --> UI
    UI --> SDL3
    Chip8Model --> Interpreter
    Chip8Model --> Common
    SDLView --> Common

    class ROM,SDL3 dashed
```

The frontend follows the Model-View-Presenter (MVP) pattern. The `model::Model` and `view::View` interfaces decouple the
presenter from their implementations: the model loads and executes the ROM, while the view handles the UI event cycle.
Both provide methods for keeping their state in sync.

- `presenter::InterpreterPresenter` coordinates the loop, synchronizing Model and View together.
- `model::Chip8Model` implements the model interface and wraps `chip8::Interpreter`.
- `view::SDLView` implements the view interface using SDL3-based UI utilities from the `UI` module, which essentially
  wraps the SDL3 APIs, while adding some useful functionalities.

### Interpreter architecture

```mermaid
flowchart LR
    Interpreter
    InstructionExecutors[Instruction executors]
    InstructionDecoder[Instruction decoding]

    subgraph Hardware[Hardware]
        Registers
        Memory
        Stack
        Timers
        Audio
        Keys
        Screen
    end

    Common["Common<br/>shared types"]

    Interpreter -->|owns| Hardware
    Interpreter -->|delegates execution to| InstructionExecutors
    InstructionExecutors -->|uses| InstructionDecoder
    InstructionExecutors -->|reads and updates| Hardware
    Interpreter --> Common
```

`chip8::Interpreter` is the class that simulates CHIP-8. It owns the virtual `chip8::Hardware` and exposes some of its
functionality through a facade. It also owns the `chip8::InstructionExecutor` and allows execution to advance for a
specified duration, processing multiple instructions at a time. It coordinates the hardware during instruction
execution.

Currently, `Interpreter` probably exposes an excessively large interface, and some refactoring may be needed in future
iterations.

The main responsibility of `InstructionExecutor` is to execute instructions. It uses several other
`InstructionExecutor` classes to handle specific sets of opcodes.

`Hardware` exposes the classes that represent the hardware components in the CHIP-8 virtual machine. There is one for
each real hardware component in CHIP-8, except for the CPU.

## Execution flow

```mermaid
---
config:
  themeVariables:
    noteBkgColor: "#888888"
    noteTextColor: "#ffffff"
    noteBorderColor: "#aaaaaa"
---
sequenceDiagram
    participant Main as main
    participant Presenter as InterpreterPresenter
    participant View as SDLView
    participant Model as Chip8Model
    participant Interpreter as Interpreter

    Main ->> Model: loadROM(ROM bytes)
    Main ->> Presenter: run()

    loop while the view requests to continue
        Presenter ->> View: processEvents()

        rect rgba(128, 128, 128, 0.12)
          Note over Presenter,Interpreter: Send keys to the interpreter
          Presenter ->> View: isKeyPressed(CHIP-8 keys)
          View -->> Presenter: key states
          Presenter ->> Model: setKey(key states)
          Model ->> Interpreter: setKey(key states)
        end

        rect rgba(128, 128, 128, 0.12)
          Note over Presenter,Interpreter: Advance the interpreter
          Presenter ->> Model: simulateFor(elapsed time)
          Model ->> Interpreter: simulateFor(duration)
          Interpreter ->> Interpreter: fetch and execute due instructions
        end

        rect rgba(128, 128, 128, 0.12)
          Note over Presenter,Interpreter: Update the view
          Presenter ->> Model: isPlayingSound(), getScreenData()
          Model ->> Interpreter: isPlayingSound(), getScreenData()
          Interpreter -->> Model: sound state, screen data
          Model -->> Presenter: sound state, screen data
          Presenter ->> View: setSoundState(), setImage()
        end
    end
```

`processEvents` is responsible for handling events that require an update or action by the view. For example, the
interpreter window could be closed, signaling that the application should quit, or the pressed-key state could change
(in the current implementation, key states are polled separately after event processing). It also returns a boolean
indicating whether the application should quit.

The loop then proceeds through three steps. First, input (represented by the pressed keys) is sent to the interpreter.
Next, instructions are executed. Finally, the view is updated with the interpreter's output. This means that most input
is sampled only once per frame rather than continuously.

## Tests

I chose to develop the core using TDD. I made exceptions in a few places, for example in some collections (such as
`chip8::Screen` or `chip8::Stack`), because their methods were often extremely simple and necessary for an idiomatic
collection contract, rather than for the interpreter specifications. In my opinion, writing the corresponding tests
would have required too much effort for the limited benefit they would have provided.

For the frontend, I chose to test only selected parts, and wrote those tests after implementation. I haven't written
automated tests for anything related to SDL3. I also haven't written many automated integration tests. They would have
taken too much time, especially since I would first have had to build the infrastructure needed to run them.
Instead, I used the [Timendus CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite) to run some manual
integration tests.

## Other related resources

- [ADRs](ADRs/README.md)
- [Project overview](PROJECT.md)