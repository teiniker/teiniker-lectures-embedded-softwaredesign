#pragma once

#include <memory>
#include <display.h>

class Microcontroller
{
private:
    std::shared_ptr<Display> _display;  // Injected dependency (abstraction)

public:
    // Constructor Injection: the Display is created outside
    explicit Microcontroller(std::shared_ptr<Display> display)
        : _display{std::move(display)}
    {
    }

    // Default destructor (the Display is shared with the caller)
    ~Microcontroller() = default;

    // Methods
    void setup();
    void loop();
};
