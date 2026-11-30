# Structural Patterns

Structural patterns are design patterns that deal with **class and object 
composition** or the relationships between entities to form larger structures. 

These patterns focus on **how classes and objects are composed to form 
larger structures** while keeping these structures flexible and efficient.

Overview of some key structural patterns described by the GoF:

* [**Proxy**](proxy/): 
  This pattern provides a surrogate or placeholder for another object 
  to control access to it. It is used to create a representative object that 
  controls access to another, possibly more complex, object.

* [**Decorator**](decorator/):
  This pattern adds additional responsibilities to an object dynamically.
  Decorators provide a flexible alternative to subclassing for extending
  functionality.

* [**Adapter**](adapter/):
  This pattern allows incompatible interfaces to work together. It acts 
  as a bridge between two incompatible interfaces by converting one interface 
  to another that a client expects.

* **Bridge**: 
  This pattern decouples an abstraction from its implementation so that 
  the two can vary independently. It involves an interface, and the implementation 
  of this interface is selected at runtime.

* [**Facade**](facade/): 
  This pattern provides a simplified interface to a complex subsystem, making 
  it easier to use. It defines a higher-level interface that makes the subsystem
  easier to use.

* [**Composite**](composite/): 
  This pattern allows you to compose objects into tree structures to represent
  part-whole hierarchies. It lets clients treat individual objects and compositions
  of objects uniformly.

* **Flyweight**: 
  This pattern reduces the cost of creating and manipulating a large number 
  of similar objects. It involves sharing objects to support large numbers 
  of fine-grained objects efficiently.

Each of these structural patterns addresses different aspects of composing 
objects and classes. By leveraging these patterns, developers can create 
flexible and reusable object-oriented designs. 

They help manage dependencies and can **improve the overall structure** and 
maintainability of the system.


## Discussion of Structural Patterns

All five described patterns place one object **in front of** or **around** other
objects and delegate calls to them. They differ in their **intent**:

| Pattern   | Interface to the client          | Intent                    |
|-----------|----------------------------------|---------------------------|
| Proxy     | Same as the wrapped object       | **Control access**        |
| Decorator | Same as the wrapped object       | **Add responsibilities**  |
| Adapter   | Different from the wrapped one   | **Convert an interface**  |
| Facade    | New, simpler interface           | **Hide complexity**       |
| Composite | Same for leaves and containers   | **Build tree structures** |

### Proxy

* **Focus**: A surrogate with the **same interface** as the real object
    that **controls access** to it. The behavior of the real object is
    not changed.

* **Use Cases**:
    - Protection proxy: check parameters or permissions before the call
        is delegated (see [file-service](proxy/file-service/) and
        [user_table](proxy/user_table/)).
    - Virtual proxy: create an expensive object only when it is needed
        (lazy initialization).
    - Remote proxy: hide the communication with an object in another
        process or on another device.

### Decorator

* **Focus**: A wrapper with the **same interface** as the wrapped object
    that **adds responsibilities** before or after the delegation.
    Decorators can be stacked at runtime.

* **Use Cases**:
    - Logging, metrics, or tracing of method calls
        (see [user-table-logger](decorator/user-table-logger/)).
    - Modifying the input or output of a call
        (see [file-service](decorator/file-service/)).
    - Compression, encryption, or retry logic, combined as needed
        instead of creating a subclass for each combination.

### Adapter

* **Focus**: A wrapper that **converts the interface** of an existing
    class into the interface a client expects. The functionality itself
    stays the same.

* **Use Cases**:
    - Using a hardware driver or a third-party library whose interface
        does not match the application
        (see [uart-service](adapter/uart-service/)).
    - Reusing legacy code that cannot be modified.
    - Making the application independent of a specific vendor API.

### Facade

* **Focus**: A **new, simplified interface** to a whole subsystem of
    classes or functions. The subsystem is still accessible, but most
    clients only need the facade.

* **Use Cases**:
    - Hiding a C library behind an object-oriented C++ interface
        (see [calculator-wrapper](facade/calculator-wrapper/)).
    - Offering one entry point for a task that needs several subsystem
        classes, e.g. validation, calculation, and logging
        (see [calculator-service](facade/calculator-service/)).
    - Defining the entry point to a layer in a layered architecture.

### Composite

* **Focus**: Objects are composed into **tree structures**. Leaves and
    containers share a common interface, so clients treat single objects
    and groups of objects **uniformly**.

* **Use Cases**:
    - File systems with files and directories
        (see [file-system](composite/file-system/)).
    - Calculations over nested structures, e.g. the total weight of
        boxes that contain articles and other boxes
        (see [packaging](composite/packaging/)).
    - Menus, GUI elements, or device trees with nested components.

### Differences

* **Proxy vs. Decorator**: Both have the same structure (same interface
    plus a wrapped object). A **Proxy controls access** and does not
    change the result, a **Decorator adds behavior**. Ask: "If I remove
    the wrapper, does a valid call still behave the same?" If yes, it is
    a Proxy; if no, it is a Decorator.

* **Decorator vs. Adapter**: A Decorator **keeps the interface** and
    changes the behavior. An Adapter **changes the interface** and keeps
    the behavior.

* **Adapter vs. Facade**: An Adapter wraps **one** object and makes it
    fit an **existing** interface the client expects. A Facade wraps a
    **whole subsystem** and defines a **new**, simpler interface.

* **Decorator vs. Composite**: Both use recursive composition. A
    Decorator wraps **exactly one** object to add behavior, a Composite
    holds **many** children to build a part-whole hierarchy.

* **Number of wrapped objects**: Proxy, Decorator, and Adapter usually
    wrap a single object. A Facade uses several objects of a subsystem,
    and a Composite contains any number of child nodes.


## References
* [Structural Patterns in Core Java](https://www.baeldung.com/java-core-structural-patterns)
* E. Gamma, R. Helm, R. Johnson, J. Vlissides. **Design Patterns, Elements of Reusable Object-Oriented Software**. Addison-Wesley, 1995
  * Chapter 4: Structural Patterns 
* Joshua Kerievsky. **Refactoring to Patterns**. Addison-Wesley, 2005

*Egon Teiniker, 2024-2026, GPL v3.0*
