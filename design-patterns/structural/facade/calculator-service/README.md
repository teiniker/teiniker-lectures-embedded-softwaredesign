# Example: Calculator Service

The `CalculatorService` class is a **Facade**: it provides a single,
coarse-grained operation `calculateMeanValue()` and hides the classes
`Validator`, `Logger`, and `Evaluator` that do the actual work.

Without the facade, a client would have to create the three subsystem
objects, call them in the right order, and handle invalid input itself.
With the facade, the client only calls one method.

```mermaid
classDiagram
    direction LR

    class FacadeTest {
        -data:vector~double~
        -calculator:shared_ptr~CalculatorService~
        +SetUp() void
    }

    class CalculatorService {
        -validator:Validator*
        -evaluator:Evaluator*
        -logger:Logger*
        +CalculatorService()$
        +~CalculatorService()
        +calculateMeanValue(data:const vector~double~&) double
        +getLog() vector~string~
    }

    class Validator {
        +isInRange(data:const vector~double~&, min:double, max:double) bool
        +isValid(data:const vector~double~&) bool
    }

    class Evaluator {
        +min(data:const vector~double~&) double
        +max(data:const vector~double~&) double
        +mean(data:const vector~double~&) double
        +sum(data:const vector~double~&) double
    }

    class Logger {
        -log:vector~string~
        +Logger()$
        +debug(message:const string&) void
        +debug(data:const vector~double~&) void
        +info(message:const string&) void
        +error(message:const string&) void
        +getLog() vector~string~
    }

    FacadeTest --> "1" CalculatorService : calculator
    CalculatorService *--> "1" Validator : validator
    CalculatorService *--> "1" Evaluator : evaluator
    CalculatorService *--> "1" Logger : logger
```

The roles of the Facade pattern are:

* **Client**: The test fixture `FacadeTest` uses only the
    `CalculatorService`.

* **Facade**: `CalculatorService` creates the subsystem objects in its
    constructor, deletes them in its destructor, and delegates client
    requests to them.

* **Subsystem**: The classes `Validator`, `Evaluator`, and `Logger`.
    They implement the functionality and have no knowledge of the facade.


## Delegation

A single call to `calculateMeanValue()` is translated into a sequence of
calls to the subsystem objects:

```c++
double CalculatorService::calculateMeanValue(const vector<double>& data)
{
    // Validate data
    if (!_validator->isValid(data))
        throw invalid_argument("Invalid data");

    // Log data
    _logger->debug(data);

    // Calculate mean value
    double mean = _evaluator->mean(data);
    return mean;
}
```

1. `Validator::isValid()` checks the input. Empty data leads to an
    `std::invalid_argument` exception.
2. `Logger::debug()` writes the input values to the log.
3. `Evaluator::mean()` calculates the result.

The facade also offers `getLog()`, which simply forwards to the `Logger`,
so the client can inspect the log without accessing the subsystem.

*Egon Teiniker, 2025-2026, GPL v3.0*
