# Pocket Frequency Meter

A portable frequency-measurement device built around an 8051-compatible
microcontroller. The project combines C51 firmware, signal-counting logic,
four-digit display output, circuit design, simulation, and PCB layout in one
compact embedded system.

[![License](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Status](https://img.shields.io/badge/Status-Complete-success.svg)](#project-status)
[![Firmware](https://img.shields.io/badge/Firmware-C51-informational.svg)](#firmware)
[![MCU](https://img.shields.io/badge/MCU-8051-orange.svg)](#hardware)
[![Design](https://img.shields.io/badge/Design-PCB%20%2B%20Simulation-blueviolet.svg)](#project-structure)

## Overview

Pocket Frequency Meter is a complete embedded measurement project spanning
firmware and physical product design. An external pulse source is counted with
Timer 0, a one-second measurement gate is generated with Timer 2, and the
calculated frequency is refreshed on a multiplexed four-digit seven-segment
display.

The repository also preserves the schematic, PCB, and circuit-simulation sources
required to understand the engineering workflow.

## Features

- External pulse counting with a 16-bit timer and overflow tracking.
- One-second measurement interval derived from a periodic timer interrupt.
- Four-digit multiplexed seven-segment display.
- Integrated schematic, PCB, simulation, and firmware design.
- Compact design intended for portable measurement demonstrations.

## Hardware

- 8051-compatible MCU using the `REGX52.H` device definitions.
- Four-digit common-cathode seven-segment display.
- External signal input connected to the timer counter.
- 12 MHz oscillator assumed by the firmware timing configuration.

## Firmware

The firmware is implemented in C51 and located at:

```text
software/main.c
```

It uses:

- Timer 0 as the external event counter;
- Timer 2 to define the measurement window;
- interrupt-driven overflow accumulation;
- multiplexed display refresh in the main loop.

## Requirements

- Keil µVision with C51 support
- Compatible 8051 target or simulator
- Proteus or a compatible circuit-simulation environment
- Altium Designer or compatible tools for the hardware design sources

Exact tool compatibility depends on support for the included native project
formats.

## Project Structure

```text
.
├── hardware/
│   ├── pcb/
│   ├── schematics/
│   └── simulation/
├── software/
│   ├── Project.uvproj
│   ├── Project.uvopt
│   └── main.c
├── LICENSE
└── README.md
```

## Usage

1. Open the firmware project in Keil µVision.
2. Review the target oscillator and MCU configuration.
3. Build and flash the firmware, or load the result into the circuit simulator.
4. Apply a pulse signal to the configured counter input.
5. Read the measured frequency from the four-digit display.

## Project Status

Complete. The repository is retained as a finished embedded-systems and product
design project rather than an actively developed measurement instrument.

## License

Copyright 2025 Yixuan Huang

Distributed under the [MIT License](LICENSE).

## Contact

For questions or collaboration, use the contact details below or consult the
website for the latest information.

- Website: [yixuanhuang.com](https://yixuanhuang.com)
- Email: [yixnhuang@gmail.com](mailto:yixnhuang@gmail.com)
