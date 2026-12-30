# Bare-Metal STM32F446RE Telemetry Hub

Minimal-HAL, bare-metal embedded telemetry on the STM32F446RE (ARM Cortex-M4F).

# Table of Contents
- [Specifications](#specifications)
- [Hardware](#hardware)
- [Architecture](#architecture)
- [Logic Analyzing](#logic-analyzer-screenshots)
- [Sample Telemetry](#sample-output)
- [Build and Flash](#installation)
- [Active Development](#active-development)
  
# Specifications
- 180 MHz SYSCLK
- built with raw CMSIS register access
- custom linker script and startup C file
- hardware FPU enabled for floating-point arithmetic
- SysTick/DWT timing
- interrupt-driven `USART2` TX path backed by lock-free SPSC ring buffer
- bare-metal `I2C1` driver (100 kHz Standard Mode, `PB8`/`PB9`)
- bare-metal `SPI1` driver (Mode 3, 5.625 MHz, `PA5`/`PA6`/`PA7` + `PB6` CS)

# Hardware
* **MCU**: [STM32F446RE](https://www.st.com/en/microcontrollers-microprocessors/stm32f446re.html) (Nucleo, 180 MHz SYSCLK)
* **IMU**: [Adafruit LSM6DSOX](https://www.adafruit.com/product/4438) on SPI1 (`PA5`/`PA6`/`PA7` + `PB6` CS, Mode 3)
* **Barometer**: [Adafruit LPS22HB](https://www.adafruit.com/product/4633) on I2C1 (`PB8`/`PB9`, 100 kHz)
* **Console / Telemetry:** USART2 (`PA2`/`PA3` ST-LINK VCP, 10 Hz CSV stream)

# Architecture
```
                             ┌── I2C1 (100 kHz) ─┐
                             │                   │
                             │   ┌───────────┐   │              ┌───────────┐
                 ┌───────────┼───┤ PB8 (SCL) ├───┼──────────────┤  LPS22HB  │
                 │           │   └───────────┘   │              │ Barometer │
                 │           │                   │          ┌───┤           │
                 │           │                   │          │   └───────────┘
                 │           │                   │          │
                 │           │   ┌───────────┐   │          │
                 │┌──────────┼───┤ PB9 (SDA) ├───┼──────────┘
                 ││          │   └───────────┘   │
                 ││          │                   │
                 ││          └───────────────────┘
                 ││
                 ││
                 ││
                 ││         ┌ USART2 (ST-LINK VCP) ┐
                 ││         │                      │
                 ││         │     ┌──────────┐     │            ┌──────────────┐
                 ││┌────────┼─────┤ PA2 (TX) ├─────┼────────────┤ Host Console │
                 │││        │     └──────────┘     │            │  (picocom)   │
                 │││        │                      │        ┌───┤              │
┌─────────────┐  │││        │                      │        │   └──────────────┘
│             ├──┘││        │                      │        │
│             │   ││        │     ┌──────────┐     │        │
│             ├───┘│┌───────┼─────┤ PA3 (RX) ├─────┼────────┘
│             │    ││       │     └──────────┘     │
│             ├────┘│       │                      │
│             │     │       └──────────────────────┘
│ STM32F446RE ├─────┘
│   180 MHz   │
│             ├─────┐
│             │     │ ┌ SPI1 (5.625 MHz, CPOL=1, CPHA=1) ┐
│             ├────┐│ │                                  │
│             │    ││ │          ┌───────────┐           │
│             ├───┐│└─┼──────────┤ PA5 (SCK) ├───────────┼──┐
│             │   ││  │          └───────────┘           │  │
│             ├──┐││  │                                  │  │   ┌──────────────┐
└─────────────┘  │││  │                                  │  │   │              │
                 │││  │                                  │  └───┤              │
                 │││  │          ┌────────────┐          │      │   LSM6DSOX   │
                 ││└──┼──────────┤ PA6 (MISO) ├──────────┼──────┤     IMU      │
                 ││   │          └────────────┘          │      │              │
                 ││   │                                  │  ┌───┤              │
                 ││   │                                  │  │ ┌─┤              │
                 ││   │                                  │  │ │ └──────────────┘
                 ││   │          ┌────────────┐          │  │ │
                 │└───┼──────────┤ PA7 (MOSI) ├──────────┼──┘ │
                 │    │          └────────────┘          │    │
                 │    │                                  │    │
                 │    │                                  │    │
                 │    │                                  │    │
                 │    │           ┌──────────┐           │    │
                 └────┼───────────┤ PB6 (CS) ├───────────┼────┘
                      │           └──────────┘           │
                      │                                  │
                      └──────────────────────────────────┘
```
(ASCII image created with [Mermaid](https://mermaid.js.org/))

### Setup Photo
![Setup Photo](docs/setup_photo.png)

# Logic Analyzer Screenshots
Logic Analyzing was performed on the [8-Channel 24 MHZ Lonely Binary Logic Analyzer](https://lonelybinary.com/en-us/products/logic-analyzer-kit-8-channel-24mhz-usb), viewed on the [Saleae Logic 2 Desktop Application](https://www.saleae.com/downloads).

1. validating barometer `WHO_AM_I` register and adjusting settings
![Validating Barometer WHO_AM_I Register](docs/i2c_lps22hb_whoami.png)

2. barometer 5-byte burst read
![Barometer 5-Byte Burst Read](docs/i2c_lps22hb_sensor_read.png)

3. validating IMU `WHO_AM_I` register
![Validating IMU WHO_AM_I Register](docs/spi_lsm6dsox_whoami.png)


# Sample Telemetry
See [sample telemetry output captured via `picocom`](docs/telemetry_log.txt). This log covers the first 20 seconds after boot.

# Installation

### Prerequisites
- `arm-none-eabi-gcc` toolchain
- `make`
- `openocd` (or preferred ST-LINK flashing utility)
- `picocom` (to view serial telemetry stream)

### 0. Setup [Hardware](#hardware) as Defined in [Architecture](#architecture)

### 1. Clone Repository
```bash
git clone https://github.com/elwo-boop/stm32f446-baremetal-telemetry-hub.git
cd stm32f446-baremetal-telemetry-hub
```

### 2. Build Firmware
```
make
```

### 3. Flash STM32F446RE
```
sudo -E make flash
```

### 4. View Telemetry
```
picocom -b 115200 /dev/ttyACM0
```
(replace `/dev/ttyACM0` and `115200` if your system or UART baud rate differs)

# Active Development
- Interrupt Driven Scheduling: Move the 10 Hz sampling loop to a hardware timer interrupt with a task flag in `main`.
- Sensor Filtering: Evaluate a complementary or Madgwick filter for orientation estimates, and build a hardware-in-the-loop (HIL) test harness to validate the filter.
- DMA-Backed `USART2` TX: Offload serial CSV streaming from the ring buffer to `DMA1` to eliminate TX interrupts every byte.
