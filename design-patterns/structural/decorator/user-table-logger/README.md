# Example: User Table Logger

The `UserTableLogger` is a **Decorator** for a `UserTable`: it writes a
log message to `std::cout` for every call and then forwards the request
to the decorated table.

Unlike the `file-service` example, the decorator is split into an
abstract base class `UserTableDecorator`, which only delegates, and a
concrete decorator `UserTableLogger`, which adds the logging.

## Class Diagram

```mermaid
classDiagram
    direction TB

    class DecoratorTestGroup {
        -impl:shared_ptr~UserTable~
        -table:shared_ptr~UserTable~
        +SetUp() void
    }

    class UserTable {
        <<interface>>
        +insert(user:shared_ptr~User~)* void
        +findUserById(id:int)* shared_ptr~User~
    }

    class UserTableImpl {
        -table:vector~shared_ptr~User~~
        +insert(user:shared_ptr~User~) void
        +findUserById(id:int) shared_ptr~User~
    }

    class UserTableDecorator {
        <<abstract>>
        -table:shared_ptr~UserTable~
        +UserTableDecorator(table:shared_ptr~UserTable~)$
        +insert(user:shared_ptr~User~) void
        +findUserById(id:int) shared_ptr~User~
    }

    class UserTableLogger {
        +UserTableLogger(table:shared_ptr~UserTable~)$
        +insert(user:shared_ptr~User~) void
        +findUserById(id:int) shared_ptr~User~
    }

    class User {
        -id:int
        -username:string
        -password:string
        +User(id:int, username:const string&, password:const string&)$
        +id() int
        +username() string
        +password() string
    }

    DecoratorTestGroup --> "1" UserTable : table
    UserTable <|.. UserTableImpl
    UserTable <|.. UserTableDecorator
    UserTableDecorator <|-- UserTableLogger
    UserTableDecorator --> "1" UserTable : -table
    UserTableImpl --> "*" User : -table
```

The roles of the Decorator pattern are:

* **Client**: The test fixture `DecoratorTestGroup` uses the
    `UserTable` interface.

* **Component**: `UserTable` declares the operations `insert()` and
    `findUserById()`.

* **Concrete Component**: `UserTableImpl` stores the `User` objects in a
    `std::vector`.

* **Decorator**: `UserTableDecorator` holds a reference to a `UserTable`
    and delegates every call to it without adding behavior.

* **Concrete Decorator**: `UserTableLogger` overrides the operations,
    logs the call, and delegates to its base class.

## Object Diagram

The `SetUp()` method of the test fixture creates the following object
structure:

```mermaid
classDiagram
    direction LR

    class test["<u>:DecoratorTestGroup</u>"]
    class table["<u>table : UserTableLogger</u>"]
    class impl["<u>impl : UserTableImpl</u>"]

    test --> table : table
    table --> impl : table
```

```c++
impl = make_shared<UserTableImpl>();
table = make_shared<UserTableLogger>(impl); // Constructor injection
```

## Sequence Diagram

A call to `insert()` is logged by the decorator before it reaches the
`UserTableImpl`:

```mermaid
%%{init: {"sequence": {"mirrorActors": false}}}%%
sequenceDiagram
    participant test as :̲D̲e̲c̲o̲r̲a̲t̲o̲r̲T̲e̲s̲t̲G̲r̲o̲u̲p̲
    participant table as t̲a̲b̲l̲e̲:̲U̲s̲e̲r̲T̲a̲b̲l̲e̲L̲o̲g̲g̲e̲r̲
    participant impl as i̲m̲p̲l̲:̲U̲s̲e̲r̲T̲a̲b̲l̲e̲I̲m̲p̲l̲

    test ->> table : insert(user)
    table ->> table : log insert(user)
    table ->> impl : insert(user)
    impl ->> impl : push_back(user)
    impl -->> table : return
    table -->> test : return
```

## Delegation

The concrete decorator calls the implementation of its base class,
which forwards the request to the decorated `UserTable`:

```c++
void UserTableLogger::insert(shared_ptr<User> user)
{
    // Pre-Processing
    cout << "UserTableLogger::insert(" << user->id() << ", "
         << user->username() << ")" << endl;

    // Delegation to the base class
    UserTableDecorator::insert(user);

    // Post-Processing
}
```

New decorators, e.g. for caching or access control, can be derived from
`UserTableDecorator` and only need to override the operations they
change.

*Egon Teiniker, 2025-2026, GPL v3.0*
