# Pocket Frequency Meter

A four-digit frequency counter built on an 8051-compatible microcontroller.
The repository holds the complete project: C51 firmware, the Proteus circuit
simulation, the Altium schematic, and the PCB layout.

[![License](https://img.shields.io/badge/License-AGPL--3.0--or--later-blue.svg)](LICENSE)
[![Status](https://img.shields.io/badge/Status-Complete-success.svg)](#project-status)
[![Firmware](https://img.shields.io/badge/Firmware-C51-informational.svg)](#documentation)
[![MCU](https://img.shields.io/badge/MCU-STC89C52RC-orange.svg)](#documentation)
[![Design](https://img.shields.io/badge/Design-Schematic%20%2B%20PCB%20%2B%20Sim-blueviolet.svg)](#repository-layout)

## Overview

The instrument implements the classic **direct-count** method: count the rising
edges of the input signal for a fixed gate of one second, and the count *is* the
frequency in hertz.

Two hardware timers divide the work. Timer 0 runs as an external event counter
in 16-bit mode, with an interrupt on each overflow so counts beyond 65,535 keep
accumulating. Timer 2 runs in auto-reload mode and interrupts every
62.5 ms; sixteen of those interrupts close the one-second gate, at which point
the counter is read, converted, and reset. The main loop does nothing but refresh
the multiplexed display.

The whole firmware is 120 lines: the measurement principle is visible on one
screen.

## Repository layout

```text
.
├── software/
│   ├── main.c            # the entire firmware
│   ├── Project.uvproj    # Keil µVision project
│   └── Project.uvopt     # Keil µVision workspace options
├── hardware/
│   ├── schematics/freq-meter.schdoc   # Altium schematic
│   ├── pcb/PCB.pcbdoc                 # Altium PCB layout
│   └── simulation/freq-meter.pdsprj   # Proteus simulation project
├── LICENSE
└── README.md
```

## Requirements

- **Keil µVision** with the C51 toolchain, to build `software/main.c`.
- **Proteus** 8 or later, to open `hardware/simulation/freq-meter.pdsprj` and
  run the design without hardware.
- **Altium Designer**, to open the `.schdoc` and `.pcbdoc` sources.
- An 8051-compatible target with **Timer 2** — the firmware needs `RCAP2H`,
  `RCAP2L` and interrupt vector 5, so a plain 8051/8031 without Timer 2 will not
  do. The device header is `REGX52.H` (STC89C52 / AT89S52 class).
- An **11.0592 MHz** crystal, which the schematic fits and the Timer 2 reload
  constant is derived from. On a 12 MHz board, set the reload to `65536-62500`.

## Quick start

1. Open `software/Project.uvproj` in Keil µVision.
2. Confirm the target device and that the crystal is 11.0592 MHz.
3. Build. Flash the hex to the target, **or** open the Proteus project and point
   its MCU at the generated hex to run the whole thing in simulation.
4. Apply a logic-level square wave to the Timer 0 counter input (P3.4 / T0).
5. Read the frequency from the four-digit display.

## Timebase

The Timer 2 reload is **57,600** machine cycles. At 11.0592 MHz that is
62.500 ms exactly, with no rounding, so sixteen ticks close a one-second gate
and the count is the frequency in hertz.

The display is four digits, so the instrument reads up to 9,999 Hz.

## Project Status

Complete. A finished embedded project covering firmware through PCB.

## License

Copyright 2025 Yixuan Huang

This project is open source under the [GNU Affero General Public License,
version 3 or any later version](LICENSE). You may use, change, and share it.
Whoever passes on a changed version, or lets others use one over a network, has
to offer its source under the same license.

The Keil, Proteus and Altium file formats are their vendors'; opening the design
sources requires those tools.

## Contact

- Website: [yixuanhuang.com](https://yixuanhuang.com)
- Email: [yixuan@yixuanhuang.com](mailto:yixuan@yixuanhuang.com)
