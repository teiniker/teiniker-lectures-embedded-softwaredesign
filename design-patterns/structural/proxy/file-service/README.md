# Example: File Service

The `FileServiceProxy` is a **Proxy** for a `FileService`: it implements
the same interface as the real subject `FileServiceImpl`, validates the
filename, and only then forwards the request.

## Class Diagram

```mermaid
classDiagram
    direction TB

    class ProxyTest {
        -impl:shared_ptr~FileService~
        -service:shared_ptr~FileService~
        +SetUp() void
    }

    class FileService {
        <<interface>>
        +readFile(filename:const string&)* string
    }

    class FileServiceProxy {
        -service:shared_ptr~FileService~
        +FileServiceProxy(service:shared_ptr~FileService~)$
        +readFile(filename:const string&) string
        -endsWith(s:const string&, suffix:const string&) bool
    }

    class FileServiceImpl {
        +readFile(filename:const string&) string
    }

    ProxyTest --> "1" FileService : service
    FileService <|.. FileServiceProxy
    FileService <|.. FileServiceImpl
    FileServiceProxy --> "1" FileService : service
```

The roles of the Proxy pattern are:

* **Client**: The test fixture `ProxyTest` calls `readFile()` through the
    `FileService` interface and does not know that it talks to a proxy.

* **Subject**: `FileService` declares the common interface of the proxy
    and the real subject.

* **Proxy**: `FileServiceProxy` holds a reference to a `FileService` and
    checks that the filename ends with `.data`. Otherwise it throws an
    `std::invalid_argument` exception.

* **Real Subject**: `FileServiceImpl` reads the file and returns its
    content. If the file does not exist, it throws `FileNotFound`.

## Object Diagram

At runtime, the client, the proxy, and the real subject are linked
through the `FileService` interface:

```mermaid
classDiagram
    direction LR

    class client["<u>:ProxyTest</u>"]
    class proxy["<u>:FileServiceProxy</u>"]
    class impl["<u>:FileServiceImpl</u>"]

    client --> proxy : FileService
    proxy --> impl : FileService
```

## Sequence Diagram

A call to `readFile()` passes through the proxy before it reaches the
real subject:

```mermaid
%%{init: {"sequence": {"mirrorActors": false}}}%%
sequenceDiagram
    participant client as :̲P̲r̲o̲x̲y̲T̲e̲s̲t̲
    participant proxy as :̲F̲i̲l̲e̲S̲e̲r̲v̲i̲c̲e̲P̲r̲o̲x̲y̲
    participant impl as :̲F̲i̲l̲e̲S̲e̲r̲v̲i̲c̲e̲I̲m̲p̲l̲

    client ->> proxy : readFile(filename)
    proxy ->> proxy : endsWith(filename, ".data")
    proxy ->> impl : readFile(filename)
    impl ->> impl : read file content
    impl -->> proxy : content
    proxy -->> client : content
```

Because the proxy and the real subject share the same interface, the
client code does not change when the proxy is added or removed:

```c++
impl = make_shared<FileServiceImpl>();
service = make_shared<FileServiceProxy>(impl);

string data = service->readFile(FILE_NAME);
```

*Egon Teiniker, 2025-2026, GPL v3.0*
