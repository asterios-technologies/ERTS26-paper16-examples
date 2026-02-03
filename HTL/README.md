# HTL Compiler – Usage Guide

This directory contains HTL programs and the **Hierarchical HTL Compiler (TSLC 0.1)**.

The compiler checks the well-formedness, timing correctness, and schedulability of an HTL program, then generates **E code** (Embedded machine code) to be executed by the E machine (Embedded machine).

---

## Requirements

* **Operating System:** Linux / Windows / macOS
* **Java:** Java 8 (recommended)

---

## Files Structure

The file tree structure of this example is as follows:

```
.
├── src
│   └── helicopter.htl
├── functionality
│   └── helicopter.c
└── README.md
```

---

## How to Compile an HTL Program

From the HTL directory, run the following command:

```bash
java -jar hierarchical-htlc.jar helicopter.htl

```

### Expected Output (Successful Compilation)

> -- Generating code for helicopter.htl in /path/to/directory
> -- Disregard annotations
> Symbol Table... **OK**
> Inherit Table... **OK**
> Host Table... **OK**
> Type Checker... **OK**
> Dependency Table... **OK**
> Frequency Checker... **OK**
> Schedulability Checker... **OK**
> Function Table... **OK**
> E Code... **OK**
> Generate host table... **OK**
> **Complete.**

---

## What the Compiler Checks

The HTL compiler performs a series of rigorous checks to ensure real-time determinism:

| Phase | Description |
| --- | --- |
| **Symbol Table** | Verifies all identifiers (tasks, modes, communicators). |
| **Inherit Table** | Checks hierarchical program structure. |
| **Host Table** | Verifies host-related information (single-host or distributed). |
| **Type Checker** | Ensures communicator and task I/O types match. |
| **Dependency Table** | Ensures no illegal data dependencies. |
| **Frequency Checker** | Checks that task and mode periods are compatible. |
| **Schedulability Checker** | Verifies that all tasks fit within their execution windows. |
| **Function Table** | Ensures referenced C functions are declared. |
| **E Code Generation** | Generates executable E-machine code. |
