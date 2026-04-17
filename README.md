# c-debug-tools

> Tiny, header-only debugging tools for C — visualize execution and memory.

---

##  Overview

`c-debug-tools` is a minimal, educational toolkit that helps you **understand how your C programs behave internally**.

It includes:

*  **`trace.h`** → visualize function calls (call stack)
*  **`memviz.h`** → inspect memory addresses (stack, heap, globals)

Designed for:

* Students learning C
* Debugging tricky logic
* Understanding memory & execution flow

---

## What's Inside

### 🔹 trace.h

Visualizes function calls with indentation.

```text
→ main()
  → funcA()
    → funcB()
    ← funcB()
  ← funcA()
← main()
```

---

### 🔹 memviz.h

Prints memory addresses with labels.

```text
0x7ffee3c... : stack variable
0x600000...  : heap variable
0x100003...  : global variable
```

---

## Features

* Single-header libraries (drop-in)
* No dependencies
* Great for teaching & debugging
* Toggleable (enable/disable)
* Works with GCC / Clang

---

## Installation

Just copy headers into your project:

```c
#include "trace.h"
#include "memviz.h"
```

---

## Usage

###  Function Tracing (`trace.h`)

```c
#include "trace.h"

void funcB() {
    TRACE_SCOPE();
}

void funcA() {
    TRACE_SCOPE();
    funcB();
}

int main() {
    TRACE_SCOPE();
    funcA();
}
```

---

###  Memory Visualization (`memviz.h`)

```c
#include <stdlib.h>
#include "memviz.h"

int global_var = 5;

int main() {
    int local = 10;
    int *heap = malloc(sizeof(int));

    MEMVIZ_PRINT(&global_var, "global");
    MEMVIZ_PRINT(&local, "stack");
    MEMVIZ_PRINT(heap, "heap");

    memviz_dump();
}
```

---

## Configuration

### Disable tracing

```c
#define TRACE_ENABLE 0
#include "trace.h"
```

---

##  Notes

* `TRACE_SCOPE()` uses GCC/Clang extensions (`__attribute__((cleanup))`)
* Falls back to basic tracing if unsupported
* `memviz.h` is for learning/debugging (not production memory tracking)

---

## Project Structure

```
include/
├── trace.h
└── memviz.h

examples/
├── trace_example.c
└── memviz_example.c
```

---

## Why this project?

Most beginners:

* struggle to understand function flow
* don’t “see” memory layout

This toolkit makes both **visible**.

---

##  Roadmap

* [ ] Colored output
* [ ] ASCII memory layout
* [ ] Thread-aware tracing
* [ ] File logging

---

##  Contributing

Pull requests welcome!
Keep it simple, portable, and educational.

---

## License

MIT License
