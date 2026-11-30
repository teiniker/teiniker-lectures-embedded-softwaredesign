# Creational Patterns

The classic way of object instantiation has some limitations and 
disadvantages:

* [Replace Constructor with Creation Method](replace-constructor/).

Creational patterns are design patterns that focus on the process of 
object creation. They **abstract the instantiation process** and help 
make a system independent of how its objects are created, composed, 
and represented. 

The main goal of creational patterns is to ensure that an application 
is flexible in terms of the types of objects it creates, how they are 
created, and how they are configured.

Overview of the key creational patterns described by the GoF:

* [**Singleton**](singleton/): 
  This pattern ensures that a class has only one instance and provides a global 
  point of access to it. It is useful when exactly one object is needed to 
  coordinate actions across a system.

* [**Builder**](builder/): 
  This pattern separates the construction of a complex object from its 
  representation, allowing the same construction process to create different
  representations. 
  It is particularly useful for creating objects with many optional parameters 
  or parts.

* [**Factory Method**](factory-method/): 
  This pattern defines an interface for creating an object but lets subclasses 
  alter the type of objects that will be created. It encapsulates the object 
  creation process and delegates it to subclasses.

* **Abstract Factory**: 
  This pattern provides an interface for creating families of related or dependent 
  objects without specifying their concrete classes. It allows a system to use 
  multiple factories interchangeably, each producing objects of a different family.

* **Prototype**: 
  This pattern involves creating new objects by copying an existing object, 
  known as the prototype. It is used when the cost of creating a new instance 
  of a class is prohibitively expensive or complex.

* [**Dependency Injection**](dependency-injection/): 
  Dependency Injection (DI) is a pattern where an object’s required components 
  are provided to it from the outside rather than created internally, making 
  the code more flexible, testable, and decoupled.

Each of these creational patterns addresses a specific problem related to 
object creation, providing flexibility and control over the instantiation 
process. 

By using these patterns, developers can create systems that are easier to extend, 
modify, and maintain, ensuring that object creation is centralized and managed 
in a consistent manner.


## Discussion of Creational Patterns

All four described patterns deal with object creation, but each one answers a
different question:

| Pattern              | Question it answers                          |
|----------------------|----------------------------------------------|
| Singleton            | **How many** instances are created?          |
| Builder              | **How** is a complex object put together?    |
| Factory Method       | **Which** concrete class is instantiated?    |
| Dependency Injection | **Who** creates and connects the objects?    |

### Singleton

* **Focus**: Controls the **number of instances**. There is exactly one
    object, and it is reachable through a global access point.

* **Use Cases**:
    - A single hardware resource, e.g. a display, a UART, or a sensor
        bus (see [display](singleton/display/)).
    - Shared services such as a logger (see [logger](singleton/logger/)).
    - Central configuration data.

* **Watch out**: A Singleton is global state. Classes that call
    `getInstance()` directly are tightly coupled to the concrete class and
    are hard to test.

### Builder

* **Focus**: Controls the **construction process**. A complex object is
    created **step by step**, and the same steps can produce different
    representations.

* **Use Cases**:
    - Objects with many optional parameters, where constructors with long
        parameter lists become unreadable
        (see [url-builder](builder/url-builder/)).
    - The same data has to be produced in different formats, e.g. JSON
        or XML (see [list-builder](builder/list-builder/)).
    - Objects that must be complete and valid before they are used.

### Factory Method

* **Focus**: Controls the **type** of the created object. A base class
    defines the creation method, and subclasses decide which concrete
    class is instantiated.

* **Use Cases**:
    - A class cannot know in advance which concrete class it must create
        (see [file-service](factory-method/file-service/)).
    - A framework should be extended by subclasses without changing the
        existing code (Open/Closed Principle).
    - Creating objects based on configuration or runtime conditions
        (see [list-serializer](factory-method/list-serializer/)).

### Dependency Injection

* **Focus**: Controls the **wiring** of objects. A class does not create
    its dependencies; they are created outside (by an assembler) and
    passed in, typically through the constructor.

* **Use Cases**:
    - Replacing a hardware driver by a mock object in unit tests
        (see [mcu-lcd](dependency-injection/mcu-lcd/)).
    - Switching implementations without changing the client code,
        e.g. different display types for the same microcontroller logic.
    - Reducing coupling between the layers of an architecture.

### Differences

* **Class level vs. system level**: Singleton, Builder, and Factory Method
    are implemented **inside a class hierarchy**. Dependency Injection is a
    decision about the **structure of the whole system**: which part of
    the program creates the objects and connects them.

* **Number of objects**: Singleton restricts the number of instances to
    one. Builder, Factory Method, and Dependency Injection do not limit the
    number of objects.

* **Knowledge of the concrete class**: With Builder and Singleton the
    client usually knows the concrete class. With Factory Method and
    Dependency Injection the client only works with an **abstraction**
    (interface or base class).

* **Testability**: Dependency Injection makes testing easy because test
    doubles can be injected. A Singleton makes testing harder because the
    global instance cannot be replaced easily.


## References
* [Introduction to Creational Design Patterns](https://www.baeldung.com/creational-design-patterns)

* E. Gamma, R. Helm, R. Johnson, J. Vlissides. **Design Patterns, Elements of Reusable Object-Oriented Software**. Addison-Wesley, 1995
  * Chapter 3: Creational Patterns 

* Joshua Kerievsky. **Refactoring to Patterns**. Addison-Wesley, 2005

*Egon Teiniker, 2024-2026, GPL v3.0*
