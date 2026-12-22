# BNO055

STM32F1 serisi (HAL kütüphanesi) için BNO055 IMU sensör sürücüsü ve yardımcı kontrol modülleri.

## Yapı

- `Inc/`, `Src/` — STM32F1xx HAL çevre birimleri (`i2c`, `spi`, `adc`, `tim`, `usart`, `gpio`)
- `Inc/External/`, `Src/External/` — `bno055`, `pid`, `servo`, `rgb` ve `debug_monitor` modülleri
- Kök dizinde doğrudan kullanım için `bno055.c/.h`, `i2c.c/.h`, `gpio.c/.h`, `debug_monitor.c/.h` dosyaları

## Kullanım

Projenin STM32CubeIDE / HAL yapısına `Inc/External/bno055.h` ve `Src/External/bno055.c` dosyalarını dahil edip I2C bağlantısı üzerinden sensör verilerini okuyabilirsin.
