#pragma once

#include <display.h>

class Microcontroller
{
private:
    Display& _display;     // Injected dependency (abstraction)

public:
    // Constructor Injection: the Display is created outside
    explicit Microcontroller(Display& display) : _display{display} {}

    // Default destructor (the Microcontroller does not own the Display)
    ~Microcontroller() = default;

    // Methods
    void setup();
    void loop();
};
