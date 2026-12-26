# BNO055

BNO055 IMU sensor driver and auxiliary control modules for the STM32F1 series (HAL library).

## Structure

- `Inc/`, `Src/` — STM32F1xx HAL peripherals (`i2c`, `spi`, `adc`, `tim`, `usart`, `gpio`)
- `Inc/External/`, `Src/External/` — `bno055`, `pid`, `servo`, `rgb`, and `debug_monitor` modules
- Root directory files `bno055.c/.h`, `i2c.c/.h`, `gpio.c/.h`, and `debug_monitor.c/.h` for direct standalone use

## Usage

Include `Inc/External/bno055.h` and `Src/External/bno055.c` in your STM32CubeIDE / HAL project to read IMU sensor data over I2C.
