# Example: File System

A file system is a typical tree structure: a directory contains files
and other directories. The **Composite** pattern lets clients treat
single files and whole directory trees in the same way.

## Class Diagram

```mermaid
classDiagram
    direction TB

    class Node {
        <<abstract>>
        -name:string
        +Node(name:const string&)$
        +name() string
        +addNode(node:shared_ptr~Node~) void
        +numberOfFiles()* int
        +numberOfBytes()* size_t
    }

    class File {
        -size:size_t
        +File(name:const string&, size:size_t)$
        +numberOfFiles() int
        +numberOfBytes() size_t
    }

    class Directory {
        +Directory(name:const string&)$
        +addNode(node:shared_ptr~Node~) void
        +numberOfFiles() int
        +numberOfBytes() size_t
    }

    Node <|-- File
    Node <|-- Directory
    Directory --> "*" Node : -nodes
```

The roles of the Composite pattern are:

* **Component**: `Node` declares the common interface for all objects in
    the tree. `addNode()` has an empty default implementation, so it can
    be called on every node.

* **Leaf**: `File` has no children. It returns `1` for `numberOfFiles()`
    and its own size for `numberOfBytes()`.

* **Composite**: `Directory` stores its children in a
    `std::vector<std::shared_ptr<Node>>` and implements the operations
    by forwarding them to all children and summing up the results.

## Object Diagram

The test case `FileSystemTest` builds the following tree:

```mermaid
classDiagram
    direction TB

    class root["<u>root : Directory</u>"] {
        name = "/"
    }

    class home["<u>home : Directory</u>"] {
        name = "home"
    }

    class teini["<u>teini : Directory</u>"] {
        name = "teini"
    }

    class bashrc["<u>bashrc : File</u>"] {
        name = ".bashrc"
        size = 1024
    }

    class todo["<u>todo : File</u>"] {
        name = "TODO.txt"
        size = 2048
    }

    class server["<u>server : Directory</u>"] {
        name = "www"
    }

    class bashrc2["<u>bashrc2 : File</u>"] {
        name = ".bashrc"
        size = 512
    }

    root --> home
    root --> server
    home --> teini
    teini --> bashrc
    teini --> todo
    server --> bashrc2
```

Calling `numberOfBytes()` on `root` traverses the whole tree and returns
`1024 + 2048 + 512` bytes; `numberOfFiles()` returns `3`.

*Egon Teiniker, 2025-2026, GPL v3.0*
