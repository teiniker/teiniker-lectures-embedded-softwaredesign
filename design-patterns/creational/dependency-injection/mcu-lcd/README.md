# Example: Microcontroller with LCD

A `Microcontroller` uses a `Display` to show text. It does not create the
display itself. Instead, a concrete `LCD` object is created outside and
injected through the constructor (**Constructor Injection**).

```mermaid
classDiagram
    direction LR

    class Microcontroller {
        -display:shared_ptr~Display~
        +Microcontroller(display:shared_ptr~Display~)$
        +setup() void
        +loop() void
    }

    class Display {
        <<interface>>
        +clear() void
        +print(c:char) void
        +print(c_ptr:const char*) void
    }

    class LCD {
        -cols:size_t
        -rows:size_t
        -index:size_t
        -buffer:char*
        +LCD(cols:size_t, rows:size_t)$
        +buffer() char*
        +clear() void
        +print(c:char) void
        +print(c_ptr:const char*) void
    }

    class Test {
        <<Assembler>>
        +SetupTest() void
        +LoopTest() void
    }

    Test ..> LCD : creates
    Test ..> Microcontroller : creates and injects LCD
    Microcontroller --> "1" Display : display
    LCD ..|> Display : implements
```

The roles of the Dependency Injection pattern are:

* **Client**: `Microcontroller` depends only on the `Display` abstraction.

* **Service**: `Display` is the interface, `LCD` the implementation.

* **Assembler**: The test cases in `test.cpp` create the `LCD` and pass it
    to the `Microcontroller`.

```c++
auto lcd = std::make_shared<LCD>(8, 2);
Microcontroller mcu(lcd);   // Dependency Injection
mcu.setup();
mcu.loop();
```

Because the `Microcontroller` only knows the `Display` interface, the
`LCD` can be replaced by another implementation (e.g. a mock object for
testing) without changing the `Microcontroller` class.

*Egon Teiniker, 2025-2026, GPL v3.0*
