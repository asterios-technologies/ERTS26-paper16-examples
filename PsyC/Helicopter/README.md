# Parallel Synchronous C (PsyC) – Compiler & Usage Guide

This directory contains a **Parallel Synchronous C (PsyC)** program compiled using the **compiler (`K21-EB1`)**.

## Files Structure

The file tree structure of this example is as follows:

```
.
├── ADFilter.psy
├── Controller.psy
├── build.sh
├── config
│   └── compiler.json5
│   └── partition.json5
├── include
│   └── project.psyh
├── project.json5
└── README.md
```

This example is composed of two Agents communicating through a
Temporal Variable (temporal_filter).

    The first Agent, called ADFilter (defined in the ADFilter.psy file),
	writes to the temporal_filter periodically.
    The Agent Controller (defined in the Controller.psy file) reads the
	latest temporal_filter value and writes to the temporal_data_update and 
	temporal_control_update variables.

Two different behaviors can be observed in this Agent, characterizing two execution modes. These modes execute two different tasks depending on a specific switch condition.

## Compilation and Execution

``kbuildgen`` configuration file is called ``project.json5``.

To generate Ninja script, call:

```bash
kbuildgen -b build_dir generate -K 'Path/to/your/Asterios Engine' --cleanup -f ./project.json5
```

To compile:

```bash
kbuildgen -b build_dir build
```

All the steps detailed below above are collated into a single shell script
(`build.sh`) that may come handy. You may need to edit this script to insert
the directory where ASTERIOS Engine is installed. Note that the `kbuildgen`
program must be accessible through your `PATH` environment variable.


Execution:

```bash
./build_dir/app.exe -t 40 -u ms
```

Expected output:

```bash
Mode control OFF flag=0 
EXEC control OFF flag=0 
Mode control OFF flag=0 
switch IN control OFF -> ON flag=1 
EXEC control OFF flag=1 
Mode control ON 
Mode control OFF flag=0 
switch IN control OFF -> ON flag=1 
EXEC control OFF flag=1 
Mode control ON 
Mode control OFF flag=0 
switch IN control OFF -> ON flag=1 
EXEC control OFF flag=1 
Mode control ON 
Mode control OFF flag=0 
switch IN control OFF -> ON flag=1 
EXEC control OFF flag=1 
Mode control ON 

```
