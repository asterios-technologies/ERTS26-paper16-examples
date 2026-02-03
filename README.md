# Comparison of Logical Execution Time Programming Languages  
## ERTS 2026 – Artifact Repository

**Paper:** *Comparison of Logical Execution Time Programming Languages*  
**Conference:** ERTS 2026  
**Authors:** Sid Ahmed Issolah, Marc Boyer, Damien Chabrol, and Guillaume Phavorin  
**Affiliation / Owner:** Asterios Technologies  

---

## Purpose of This Repository

This repository contains the **reference implementation artifacts** used in the ERTS 2026 paper:

> **“Comparison of Logical Execution Time Programming Languages”**

The objective of this repository is to provide **reproducible models** illustrating how the same real-time control architecture can be expressed using different **Logical Execution Time (LET)**–based and time-triggered programming languages.

The focus of this repository is on:
- expressiveness,
- determinism,
- timing semantics,
- and implementation workflow,

rather than on application-specific functionality.

---

## Case Study: Flying Model Helicopter Controller

The case study used in this repository is based on a **flying model helicopter controller** originally developed at **ETH Zürich**.  
The original system is a **centralized, time-triggered autopilot** executing on a single **StrongARM-based CPU**.

### Original Architecture

The controller follows a **multi-rate, multi-mode architecture**:

- **Fast periodic task (200 Hz / 5 ms):**  
  Responsible for filtering and stabilization.

- **Slow periodic task (40 Hz / 25 ms):**  
  Performs navigation and control functions.

- **Deterministic communication:**  
  All interactions between components are time-triggered and deterministic.

- **Operational modes:**  
  The original controller supports several modes (initialization, idle, take-off, manual flight, autonomous flight).  
  These modes determine how the slow control component interprets the filtered data.

---

## Simplified Reference Model

For the purpose of language comparison, the full controller is simplified to retain only the elements required to express **Logical Execution Time (LET)** concepts consistently across languages.

### Model Components

- **Fast periodic task (5 ms):**  
  `ADFilter` produces a filtered value representing the output of the stabilization stage.

- **Slow periodic task (25 ms):**  
  Computes control and data outputs based on the most recent filtered value.

- **Two functional modes:**  
  - `ControlOff`: manual-like behavior implemented by `NavPilot`  
  - `ControlOn`: autonomous behavior implemented by `NavControl`

- **Deterministic mode switching:**  
  Mode transitions are driven by a Boolean flag (`flagControl`) and evaluated at well-defined slow-task boundaries.

- **Internal communication only:**  
  The model excludes sensors, actuators, and physical dynamics.  
  All interactions are internal to the controller and purely logical.

This simplified model preserves the **key architectural properties** of the original system—multi-rate execution, deterministic communication, and mode-dependent behavior—while remaining small enough to enable **consistent re-implementation across languages**.

---

## Implemented Languages

The same logical model is implemented in the following programming languages:

| Language | Year |
|--------|------|
| **PsyC** | 1998 |
| **Giotto** | 2001 |
| **HTL (Hierarchical Timing Language)** | 2002 |
| **TDL** | 2003 |
| **Lingua Franca (LF)** | 2020 |

---

## Licensing and Availability

This project is distributed under the **Apache License, Version 2.0** (see `LICENSE.md`),  
**except for files for which a different license is explicitly stated**.

---

## Repository Structure

.
├── HGiotto/ # Giotto / HGiotto implementation
├── HTL/ # HTL implementation
├── LF/ # Lingua Franca implementation
├── PsyC/ # PsyC implementation
├── TDL/ # TDL implementation


