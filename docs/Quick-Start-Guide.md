---
title: AD9959 DDS Module Quick Start Guide
product: AD9959 DDS Module
doc_id: OSSDRLAB-AD9959-DDS-Module-QSG
version: 1.0
date: 2026-11-28
repo: https://github.com/OpenSourceSDRLab/AD9959-DDS-Module
---

<!-- ossl:header -->
<p><a href="https://www.opensourcesdrlab.com"><img src="../images/OpenSourceSDRLab-banner.jpg" alt="OpenSourceSDRLab" width="100%"></a></p>

# AD9959 DDS Module Quick Start Guide

| Product | Document | Version | Date |
|---|---|---|---|
| AD9959 DDS Module V7.0 | OSSDRLAB-AD9959-DDS-Module-QSG | 1.0 | 2026-11-28 |
<!-- /ossl:header -->

## 1. Overview

The module is built around the Analog Devices AD9959, a four-channel direct digital synthesizer (DDS) with one 10-bit DAC per channel and a 500 MSPS system clock. Frequency, phase and amplitude are set per channel. Because the channels share one clock they are inherently synchronous. The chip supports single-tone output, 2/4/8/16-level FSK, PSK and ASK modulation, and linear sweeps of frequency, phase or amplitude.

Each output has its own RF transformer and a 7th-order passive low-pass filter. Version 7.0 adds an SMA connector for an external reference clock; otherwise it is used in the same way as version 5.0.

| Parameter | Typical value |
|---|---|
| Output frequency | up to 200 MHz; at least 50 kHz recommended (the outputs are transformer coupled, so there is no DC output and the level falls at low frequency) |
| Output bandwidth | about 130 MHz (-1 dB), about 180 MHz (-3 dB) |
| Low-pass filter cut-off | about 195 MHz, 50 Ω |
| Output level, 50 Ω load | about 300 mVpp maximum |
| Output level, no load | about 800 mVpp maximum; flatness is much worse without a 50 Ω load |
| Supply | 3.5 V to 5.5 V; about 0.8 W |
| Size | 60 mm × 50 mm |

## 2. What you need

| Item | Notes |
|---|---|
| AD9959 DDS Module | |
| 5 V DC supply | 1 A supply recommended (at least 0.2 A) |
| Microcontroller board | STM32F103 (example written for an STM32F103VC) or 8051 with at least 12 KB of program memory |
| 1602 character LCD and four push buttons | used by the example firmware |
| Jumper wires | |
| Oscilloscope or spectrum analyser | use 50 Ω inputs; SMA cables |
| PC with Keil MDK-ARM or Keil C51 | to build the examples |
| Programmer | ST-Link or a compatible SWD/JTAG probe for STM32; the programmer for your 8051 part |
| `AD9959-DDS-Module_8051_prebuilt.zip` | optional, from the [Releases](../../../releases) page |

## 3. Board connectors

![AD9959 DDS Module connectors](../images/AD9959-DDS-Module-connectors.jpg)

| Connector | Function |
|---|---|
| IOUT0, IOUT1, IOUT2, IOUT3 (SMA) | outputs of AD9959 channels 0 to 3 (called "output channel 1" to "4" in the picture and in some firmware comments) |
| REF_CLK (SMA) | external reference clock input, AC coupled with a 50 Ω series resistor |
| Clock jumper (J5) | **1-2**: on-board 25 MHz oscillator; **2-3**: external clock from REF_CLK |
| DC jack, power switch | 5 V input and on/off switch |
| 2 × 9 pin header (J3) | 5 V, ground and control signals |
| GND holes | ground points for probes |

<p align="center"><img src="../images/AD9959-DDS-Module-back.jpg" alt="Back of the module with the clock jumper legend" width="45%"></p>

### Control header

| Pin | Signal | Pin | Signal | Function |
|---|---|---|---|---|
| 1 | +5V | 2 | +5V | supply |
| 3 | GND | 4 | GND | ground |
| 5 | PDN | 6 | RST | power-down control (keep low) / master reset (active high) |
| 7 | SD3 | 8 | SD2 | serial data |
| 9 | SD1 | 10 | SD0 | serial data |
| 11 | SCK | 12 | CS | serial clock / chip select |
| 13 | IU | 14 | NC | I/O update (active high) / not connected |
| 15 | P2 | 16 | P3 | modulation and sweep control |
| 17 | P0 | 18 | P1 | modulation and sweep control |

> **Warning:** the digital interface of the AD9959 runs at 3.3 V and its inputs are rated for no more than 4 V. The 100 Ω series resistors on the module are **not** level shifters. Use a 3.3 V microcontroller, or add level shifting between a 5 V microcontroller and the module.

> **Note:** according to the schematic, the header pins labelled P0, P1, P2 and P3 are wired to the AD9959 pins P3, P2, P1 and P0. Check this against the AD9959 data sheet before writing your own modulation or sweep code.

## 4. Wiring for the examples

Do not share the microcontroller pins used below with other peripherals.

| Module | STM32F103 | 8051 |
|---|---|---|
| SCK | PC0 | P1.2 |
| CS | PC1 | P1.3 |
| IU | PC2 | P2.1 |
| SD0 | PC3 | P1.4 |
| SD1 | PA8 | P1.5 |
| SD2 | PA9 | P1.6 |
| SD3 | PA10 | P1.7 |
| P0 | PC4 | P2.7 |
| P1 | PC5 | P2.6 |
| P2 | PC6 | P2.4 |
| P3 | PC7 | P2.2 |
| PDN | PA11 | GND |
| RST | PA12 | P3.2 |
| NC | not connected | P2.0 (defined in the code, not needed) |
| GND | GND | GND |

LCD and buttons:

| Signal | STM32F103 | 8051 |
|---|---|---|
| LCD RS | PD0 | P1.0 |
| LCD RW | PD1 | P1.1 |
| LCD E | PA8 (as coded in `CharLCD.h`) | P2.5 |
| LCD data | D4–D7 on PD4–PD7 | P0 |
| Buttons K1–K4 | PE0–PE3 | P3.4–P3.7 |

> **Note:** in the STM32 example PA8 is used both for SD1 and for the LCD enable signal. A comment table in `CharLCD.c` lists PD2 for E, but the code drives PA8.

## 5. First signals

1. Wire the module as in section 4 and fit the clock jumper in position **1-2**. The examples assume a 25 MHz reference multiplied by 20, which gives a 500 MHz system clock.
2. Load the firmware (section 6).
3. Connect an SMA output to an oscilloscope input set to 50 Ω.
4. Connect the 5 V supply and press the power switch. The red LED lights.
5. Follow the menu on the LCD:

| Key (from the mode menu) | Mode | Then |
|---|---|---|
| K1 | single tone | K1 steps through frequency, phase and amplitude examples |
| K2 | modulation | K1: 2-level, K2: 4-level, K3: 8-level, K4: 16-level; repeated presses step through FSK, PSK and ASK |
| K3 | linear sweep | K1 steps through frequency, phase and amplitude sweeps |

Modulation needs changing levels on P0–P3. The 8051 example drives them itself from a timer. The STM32 example generates square waves on other pins which you wire to P0–P3; the comments in `User/main.c` give the wiring for each case (for example PE4–PE7 for 2-level modulation and sweeps, PA0–PA3 for 4-, 8- and 16-level modulation).

> **Tip:** if there is no output, check that the supply can deliver enough current, that none of the control pins is shared with another device, and that the clock jumper matches your reference clock.

## 6. Firmware

| Folder | Target | Project file |
|---|---|---|
| `firmware/stm32f103/` | STM32F103VC, STM32F10x Standard Peripheral Library V3.5.0 | `Project/AD9959_STM32F103.uvproj` (Keil MDK-ARM, µVision4 format) |
| `firmware/8051/` | 8051 | `Project/AD9959.uvproj` (Keil C51) |

- **STM32:** open the project, build it, and download it with your debug probe.
- **8051:** the program needs about 11 KB of program memory. The project file selects an AT89C52, which has only 8 KB, so use a compatible device with at least 12 KB and select it in the project. The source comments assume an 11.0592 MHz crystal. A prebuilt `AD9959.hex` is in the release package.
- **External clock:** if you use REF_CLK instead of the 25 MHz oscillator, change the PLL multiplier (register FR1) and the system clock constant (`system_clk` / `SYSTEM_CLK`) to match. See the AD9959 data sheet for the permitted input level and frequency range: <https://www.analog.com/en/products/ad9959.html>

## 7. Support

- Email: support@opensourcesdrlab.com
- Forum: <https://forum.opensourcesdrlab.com>
- Discord: <https://discord.gg/nnxY6DkmvT>
- Blog and user manuals: <https://blog.opensourcesdrlab.com>

<!-- ossl:footer -->
---
<sub>© 2026 OpenSourceSDRLab. All rights reserved. · <a href="https://www.opensourcesdrlab.com">www.opensourcesdrlab.com</a></sub>
<!-- /ossl:footer -->
