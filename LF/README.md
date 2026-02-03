# Lingua Franca (LF) – Compiler & Tooling Usage Guide

This directory contains a **Lingua Franca (LF)** program compiled using the **LF compiler (`lfc 0.11.0`)** with the **C target**.

The LF toolchain provides:

* **Static checks** (syntax, typing, dependencies)
* **Deterministic code generation**
* **Automatic build system generation** (CMake)
* **Optional tracing and diagram generation**

---

## Requirements

### Operating System

* Linux / Windows / macOS

### Mandatory Software

* **Java 17 or later**: Required by the Lingua Franca compiler and language server.
* **Lingua Franca compiler (`lfc`)**: Must be available in your `PATH`.
* **C toolchain** (for C target):
* `cmake`
* `make`
* `gcc` or `clang`



**Check your installation:**

```bash
java --version
lfc --version
cmake --version
gcc --version

```

> [!IMPORTANT]
> **If the LF target were Java instead of C:**
> * No C compiler would be required.
> * All functional implementations must be written in Java.
> * The generated project would be a Java project instead of C/CMake.
> 
> 

---

## Files in This Directory

.
├── src
│   └── Helicopter.lf (``Lingua Franca model file.``)
│   └── controlImplementation.c (``Functional implementations for the reactions``)
│   └── add_sources.cmake (``CMake file used to include user-defined C sources.``)
├── bin (``generated after compilation``)
│   └── Helicopter.exe
├── main_0.json (``trace generated using LF API see below``)
└── README.md

### Functional Implementations (C target)

Because this project uses the C target, all referenced functionality must be implemented in C. Typical required functions include:

* `ADFilterImplementation`
* `NavPilotImplementation`
* `NavControlImplementation`

---

## Model Concretization and Diagram Generation

When the LF file is opened or compiled:

1. The model is directly constructed (**concretized**) by the LF tooling.
2. A **structural diagram** of the model is automatically generated.
3. You can export this diagram (e.g., `Helicopter.svg`) to visualize:
* **Reactors** (the components)
* **Timers & Ports**
* **Connections & Modes**

---

## How to Compile and Build

### 1. Compile the LF Model

From the project directory, run:

```bash
lfc Helicopter.lf

```

**Result:** This generates a `src-gen/` directory containing the fully generated C project and runtime support.

### 2. Build the Generated Code

Navigate to the generated path and use CMake:

```bash
cd src-gen/Helicopter
cmake -S . -B build
cmake --build build

```
### 3. Generated Directory Structure

| Directory | Description |
| --- | --- |
| **src-gen/** | Generated C source code, runtime, and CMakeLists.txt. |
| **include/** | Generated and user headers. |
| **bin/** | Final executable binary. |

---

## Tracing and Execution Analysis

LF provides a tracing API that allows execution traces to be extracted for performance and determinism analysis.

### Trace Extraction

Using LF trace utilities, traces can be exported via:

* `trace_to_csv`: For spreadsheets or post-processing.
* `trace_to_chrome`: For visual timeline analysis.

### Chrome Trace Viewer

JSON traces can be opened directly in the Chrome browser for a high-resolution Gantt-chart style view of task execution:

1. Open Chrome.
2. In the address bar, type: `chrome://tracing`
3. Drag and drop your generated `.json` trace file into the window.