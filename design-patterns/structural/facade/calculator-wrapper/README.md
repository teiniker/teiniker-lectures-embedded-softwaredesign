# Example: Calculator Wrapper

The `Evaluator` class is a **Wrapper Facade**: it provides a simple,
object-oriented C++ interface to a set of plain C functions.

The C library (`evaluator_functions.c`) works with a pointer to an array
of `double` values and its size. The `Evaluator` stores the data in a
`std::vector<double>` and passes `data()` and `size()` to the C functions,
so the client never deals with raw pointers.

```mermaid
classDiagram
    direction LR

    class WrapperTest {
        -data:vector~double~
        -evaluator:shared_ptr~Evaluator~
        +SetUp() void
    }

    class Evaluator {
        -data:vector~double~
        +Evaluator(data:const vector~double~&)$
        +min() double
        +max() double
        +mean() double
        +sum() double
    }

    class evaluator_functions {
        <<C library>>
        +eval_min(data:const double*, size:size_t)$ double
        +eval_max(data:const double*, size:size_t)$ double
        +eval_mean(data:const double*, size:size_t)$ double
        +eval_sum(data:const double*, size:size_t)$ double
    }

    WrapperTest --> "1" Evaluator : evaluator
    Evaluator ..> evaluator_functions : calls
```

The roles of the Facade pattern are:

* **Client**: The test fixture `WrapperTest` uses only the `Evaluator`.

* **Facade**: `Evaluator` offers the methods `min()`, `max()`, `mean()`,
    and `sum()` and delegates each call to the C library.

* **Subsystem**: The C functions `eval_min()`, `eval_max()`, `eval_mean()`,
    and `eval_sum()`, declared in `evaluator_functions.h`.


## Integrating C and C++

C++ compilers encode parameter types into function names (**name
mangling**), C compilers do not. To let C++ code call functions compiled
by a C compiler, the header declares them with **C linkage**:

```c
#ifdef __cplusplus
extern "C"
{
#endif

double eval_min(const double* data, size_t size);
double eval_max(const double* data, size_t size);
double eval_mean(const double* data, size_t size);
double eval_sum(const double* data, size_t size);

#ifdef __cplusplus
}
#endif
```

The `__cplusplus` macro is only defined by a C++ compiler, so the same
header can be included from both C and C++ source files. Without
`extern "C"`, the linker reports an **undefined reference** to the
mangled function names.

The `Evaluator` converts between the C++ and the C data types:

```c++
double Evaluator::min(void)
{
    return eval_min(_data.data(), _data.size());
}
```

*Egon Teiniker, 2025-2026, GPL v3.0*
