# Third-party notices

This repository and its release files contain work by OpenSourceSDRLab together with third-party software. The Apache License 2.0 in [LICENSE](LICENSE) applies **only** to the files created by OpenSourceSDRLab:

- `README.md`, `docs/`, `hardware/`, `images/`
- `firmware/8051/` (`Application/`, `Drive/`, `Project/AD9959.uvproj`)
- `firmware/stm32f103/Project/AD9959_STM32F103.uvproj`
- in `firmware/stm32f103/User/`: `AD9959.C`, `AD9959.h`, `AD9959_Outset.c`, `AD9959_Outset.h`, `CharLCD.c`, `CharLCD.h`, `Delay.c`, `Delay.h`, `key.c`, `key.h`, `LED.c`, `LED.h`, `main.c`, `PeripheralInit.c`, `PeripheralInit.h`, `TIM_TimeBase.c`, `TIM_TimeBase.h`

All other files keep their original copyright notices and terms, which have not been changed:

| Component | Files | Owner | Terms |
|---|---|---|---|
| STM32F10x Standard Peripheral Library V3.5.0 | `firmware/stm32f103/STM32F10x_StdPeriph_Driver/` | STMicroelectronics | as stated in each file header |
| STM32F10x device support, startup code and project template files | `firmware/stm32f103/CMSIS/DeviceSupport/`, `firmware/stm32f103/User/stm32f10x_it.c`, `stm32f10x_it.h` | STMicroelectronics | as stated in each file header |
| CMSIS Cortex-M3 core support | `firmware/stm32f103/CMSIS/CoreSupport/` | Arm Limited | as stated in each file header |
| C runtime library code linked into the prebuilt 8051 `.hex` | Releases only | Arm Limited (Keil C51) | Keil C51 licence terms |

Not included: the AD9959 data sheet (download it from Analog Devices: <https://www.analog.com/en/products/ad9959.html>) and the Keil development tools.

"Analog Devices", "AD9959", "STMicroelectronics", "STM32", "Arm" and "Keil" are trademarks of their respective owners. They are used here only to describe compatibility and do not imply endorsement.
