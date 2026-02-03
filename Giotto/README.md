## Giotto – Compiler & Simulator Usage Guide

This directory contains Giotto programs, the Giotto compiler (**giottoc v0.4**), and optionally the Giotto Development Kit (**GDK**) GUI.

Giotto is a **time-triggered** programming language for real-time embedded systems. It follows the logical-time execution model, ensuring deterministic behavior.

---

## Requirements

* **Operating System:** Windows / Linux / macOS
* **Java:** Java 8 (recommended for compatibility)
* **C Compiler:** (Optional) Required for compiling generated C stubs

**Check your Java version:**

```bash
java -version

```

---

## Giotto Development Kit (GDK) – GUI & Simulator

The GDK provides a graphical interface for editing, compiling, and simulating Giotto programs.

### Launching the GUI

From a terminal, navigate to the GDK installation directory and run:

```bash
java -jar gdk.jar

```

The **Giotto Compiler & Simulator** console will open.

---

## Files Structure

The file tree structure of this example is as follows:

```
.
├── src
│   └── helicopter.giotto
├── functionality
│   └── helicopter.c
└── README.md
```

---

## Workflow in the GUI

Pour compiler et simuler correctement, suivez cet ordre précis :

1. **Load Program:** Open your `.giotto` source file.
2. **Provide Functionality:** C implementation (e.g., `helicopter.c`) in: `functionality/`
3. **Select Target Language:**
* **Java:** Use if functionality is written in Java.
* **C:** Select **"make C"** if providing C task implementations.


4. **Compile:** Click the **Compile** button.

### Generated Outputs

Une fois la compilation réussie, le système génère :

* **E-code:** The instruction set for the Embedded Machine.
* **Target Artifacts:** Specific C or Java files.
* **Simulation Files:** Ready-to-run files for the GDK simulator.