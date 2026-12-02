# Example: File Service

The `FileServiceDecorator` is a **Decorator** for a `FileService`: it
implements the same interface as `FileServiceImpl`, adds the file
extension `.data` to the filename, and then forwards the request.

The client gets the decorated service from the assembler function
`assemble()` and only knows the `FileService` interface:

```c++
shared_ptr<FileService> assemble(void)
{
    auto impl = make_shared<FileServiceImpl>();
    return make_shared<FileServiceDecorator>(impl);
}
```

## Class Diagram

```mermaid
classDiagram
    direction TB

    class FileServiceTest {
        <<test>>
    }

    class FileService {
        <<interface>>
        +readFile(filename:string&)* string
    }

    class FileServiceDecorator {
        -service:shared_ptr~FileService~
        +FileServiceDecorator(service:shared_ptr~FileService~)$
        +readFile(filename:string&) string
    }

    class FileServiceImpl {
        +readFile(filename:string&) string
    }

    FileServiceTest ..> FileService : uses
    FileService <|.. FileServiceDecorator
    FileService <|.. FileServiceImpl
    FileServiceDecorator --> "1" FileService : service
```

The roles of the Decorator pattern are:

* **Client**: The test cases in `FileServiceTest` call `readFile()`
    through the `FileService` interface.

* **Component**: `FileService` declares the interface for objects that
    can have responsibilities added to them dynamically.

* **Concrete Component**: `FileServiceImpl` reads the file and returns
    its content. If the file does not exist, it throws `FileNotFound`.

* **Decorator**: `FileServiceDecorator` holds a reference to a
    `FileService` and adds behavior before delegating the call. In this
    small example, the abstract and the concrete decorator are combined
    in one class.

## Object Diagram

At runtime, `assemble()` creates the following object structure:

```mermaid
classDiagram
    direction LR

    class service["<u>service : FileServiceDecorator</u>"]
    class impl["<u>impl : FileServiceImpl</u>"]

    service --> impl : service
```

Since the decorator references a `FileService` and not a
`FileServiceImpl`, decorators can be chained: another decorator could
be placed between `service` and `impl` without changing the client.

## Delegation

```c++
string FileServiceDecorator::readFile(string& filename)
{
    // Pre-Processing
    filename += ".data";

    // Delegation
    string content = service_->readFile(filename);

    // Post-Processing
    return content;
}
```

The test passes the filename `"../test/test"`, and the decorator turns it
into `"../test/test.data"` before `FileServiceImpl` opens the file.
Note that `filename` is passed as a non-const reference, so the caller's
variable is changed as well.

*Egon Teiniker, 2025-2026, GPL v3.0*
