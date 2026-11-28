<p><a href="https://www.opensourcesdrlab.com"><img src="images/OpenSourceSDRLab-banner.jpg" alt="OpenSourceSDRLab" width="100%"></a></p>

# AD9959-DDS-Module

Schematic, example firmware and a quick start guide for the **OpenSourceSDRLab AD9959 DDS Module (V7.0)**, a four-channel direct digital synthesizer signal source with RF-transformer coupled outputs.

<p align="center">
  <img src="images/AD9959-DDS-Module-main.jpg" alt="AD9959 DDS Module" width="45%">
  <img src="images/AD9959-DDS-Module-angle.jpg" alt="AD9959 DDS Module, angled view" width="45%">
</p>

## Product link

<https://opensourcesdrlab.com/products/opensourcesdrlab-ad9959-module,-high-speed-dds-module,-four-channels,-200m-with-4-rf-transformers,-signal-generator>

## About the board

- DDS: Analog Devices **AD9959**, four channels, 500 MSPS system clock, 10-bit DACs, with independent frequency, phase and amplitude control per channel
- Modes: single tone, 2/4/8/16-level FSK, PSK and ASK, and linear frequency, phase and amplitude sweeps
- Outputs: four SMA connectors, each with its own RF transformer and a 7th-order passive low-pass filter, 50 Ω; sine output up to 200 MHz
- Reference clock: on-board 25 MHz oscillator, or an external clock on the REF_CLK SMA connector (selected with a jumper; this connector is new in V7.0)
- Control: serial interface and profile pins on a 2 × 9 pin header, **3.3 V logic**
- Power: 5 V DC (DC jack or header), power switch and reverse-polarity protection
- Size: 60 mm × 50 mm
- Example firmware: STM32F103 (Keil MDK-ARM) and 8051 (Keil C51)

## Quick start

1. Wire the control header to your microcontroller board and set the clock jumper to **1-2** (on-board 25 MHz).
2. Build and load one of the examples in `firmware/` (a prebuilt 8051 `.hex` is on the [Releases](../../releases) page).
3. Power the module from 5 V, switch it on and view the outputs on an oscilloscope with 50 Ω inputs.

The full steps are in the **[Quick Start Guide](docs/Quick-Start-Guide.md)** ([PDF](docs/Quick-Start-Guide.pdf)).

## Repository layout

| Path | Contents |
|---|---|
| `hardware/` | Board schematic (PDF) |
| `firmware/stm32f103/` | Keil MDK-ARM project and sources for an STM32F103 board |
| `firmware/8051/` | Keil C51 project and sources for an 8051 board |
| `docs/` | Quick Start Guide (Markdown and PDF) |
| `images/` | Product photos |

## Downloads (Releases)

| File | Contents |
|---|---|
| `AD9959-DDS-Module_8051_prebuilt.zip` | Prebuilt 8051 example (`AD9959.hex`, about 11 KB of program memory) |
| `SHA256SUMS.txt` | SHA-256 checksum of the file above |

Check a download with `shasum -a 256 -c SHA256SUMS.txt` (macOS / Linux) or `certutil -hashfile <file> SHA256` (Windows).

## Licence

Files created by OpenSourceSDRLab are released under the [Apache License 2.0](LICENSE). The STM32 Standard Peripheral Library and CMSIS files come from STMicroelectronics and Arm and remain under their own terms; see [NOTICE.md](NOTICE.md).

## Support

- Email: support@opensourcesdrlab.com
- Forum: <https://forum.opensourcesdrlab.com>
- Discord: <https://discord.gg/nnxY6DkmvT>
- Blog and user manuals: <https://blog.opensourcesdrlab.com>

---
<sub>© 2026 OpenSourceSDRLab. All rights reserved. · <a href="https://www.opensourcesdrlab.com">www.opensourcesdrlab.com</a></sub>
