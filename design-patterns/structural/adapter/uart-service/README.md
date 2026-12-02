# Example: UART Service

The `UartAdapter` is an **Adapter**: it implements the interface
`UartService`, which the client expects, by using the existing class
`UartDevice`, which has an incompatible interface.

The two interfaces differ in several ways:

* `UartService` uses the type-safe enums `BaudRate`, `DataBits`,
    `Parity`, and `StopBits`, while `UartDevice` uses plain integer
    values.

* `UartService` sends and receives `std::string` objects, while
    `UartDevice` works with C strings (`char*`).

* `UartService` sets all parameters with a single `init()` call, while
    `UartDevice` offers a separate setter for each parameter.

## Class Diagram

```mermaid
classDiagram
    direction TB

    class UartServiceTest {
        <<test>>
    }

    class UartService {
        <<interface>>
        +init(baudRate:BaudRate, dataBits:DataBits, parity:Parity, stopBits:StopBits)* void
        +send(data:const string&)* void
        +receive()* string
        +baudRate()* uint32_t
        +dataBits()* uint8_t
        +parity()* uint8_t
        +stopBits()* uint8_t
    }

    class UartAdapter {
        -uartDevice:shared_ptr~UartDevice~
        +UartAdapter(uartDevice:shared_ptr~UartDevice~)$
        +init(baudRate:BaudRate, dataBits:DataBits, parity:Parity, stopBits:StopBits) void
        +send(data:const string&) void
        +receive() string
        +baudRate() uint32_t
        +dataBits() uint8_t
        +parity() uint8_t
        +stopBits() uint8_t
    }

    class UartDevice {
        -baudRate:uint32_t
        -dataBits:uint8_t
        -parity:uint8_t
        -stopBits:uint8_t
        +baudRate(br:uint32_t) void
        +baudRate() uint32_t
        +dataBits(db:uint8_t) void
        +dataBits() uint8_t
        +parity(p:uint8_t) void
        +parity() uint8_t
        +stopBits(sb:uint8_t) void
        +stopBits() uint8_t
        +send(data:char*) void
        +receive() char*
    }

    UartServiceTest ..> UartService : uses
    UartService <|.. UartAdapter
    UartAdapter --> "1" UartDevice : -uartDevice

    class BaudRate {
        <<enumeration>>
        BR_9600
        BR_19200
        BR_38400
        BR_57600
        BR_115200
    }

    class DataBits {
        <<enumeration>>
        FIVE
        SIX
        SEVEN
        EIGHT
    }

    class Parity {
        <<enumeration>>
        NONE
        EVEN
        ODD
    }

    class StopBits {
        <<enumeration>>
        ONE
        TWO
    }

    UartService ..> BaudRate
    UartService ..> DataBits
    UartService ..> Parity
    UartService ..> StopBits
```

The parameter types of `init()` are defined as enum classes. Since
`UartService` only uses them as parameter types, the relationships are
**dependencies**.

The roles of the Adapter pattern are:

* **Client**: The test cases in `UartServiceTest` use only the
    `UartService` interface.

* **Target**: `UartService` defines the interface the client expects.

* **Adaptee**: `UartDevice` is the existing class with the interface
    that needs adapting. It simulates the hardware with a static buffer.

* **Adapter**: `UartAdapter` implements `UartService` and translates
    each call into calls to `UartDevice`. Since it holds a reference to
    the adaptee, this is an **object adapter**.

## Object Diagram

The assembler function `assemble()` creates the following object
structure:

```mermaid
classDiagram
    direction LR

    class test["<u>:UartServiceTest</u>"]
    class service["<u>service : UartAdapter</u>"]
    class uartDevice["<u>uartDevice : UartDevice</u>"]

    test --> service : UartService
    service --> uartDevice : uartDevice
```

```c++
std::shared_ptr<UartService> assemble(void)
{
    auto uartDevice = std::make_shared<UartDevice>();
    return std::make_shared<UartAdapter>(uartDevice);
}
```

## Sequence Diagram

A single call to `init()` is translated into four calls to the
`UartDevice`:

```mermaid
%%{init: {"sequence": {"mirrorActors": false}}}%%
sequenceDiagram
    participant test as :̲U̲a̲r̲t̲S̲e̲r̲v̲i̲c̲e̲T̲e̲s̲t̲
    participant service as s̲e̲r̲v̲i̲c̲e̲:̲U̲a̲r̲t̲A̲d̲a̲p̲t̲e̲r̲
    participant uartDevice as u̲a̲r̲t̲D̲e̲v̲i̲c̲e̲:̲U̲a̲r̲t̲D̲e̲v̲i̲c̲e̲

    test ->> service : init(BR_115200, EIGHT, NONE, ONE)
    service ->> uartDevice : baudRate(115200)
    service ->> uartDevice : dataBits(8)
    service ->> uartDevice : parity(0)
    service ->> uartDevice : stopBits(1)
    service -->> test : return
```

## Type Conversion

The adapter converts the enum values into integers and the
`std::string` objects into C strings and back:

```c++
void UartAdapter::init(const BaudRate baudRate, DataBits dataBits,
    Parity parity, StopBits stopBits)
{
    _uartDevice->baudRate(static_cast<uint32_t>(baudRate));
    _uartDevice->dataBits(static_cast<uint8_t>(dataBits));
    _uartDevice->parity(static_cast<uint8_t>(parity));
    _uartDevice->stopBits(static_cast<uint8_t>(stopBits));
}

void UartAdapter::send(const std::string &data)
{
    _uartDevice->send((char*)data.c_str());
}

std::string UartAdapter::receive(void)
{
    return std::string(_uartDevice->receive());
}
```

*Egon Teiniker, 2025-2026, GPL v3.0*
