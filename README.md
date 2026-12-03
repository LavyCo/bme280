# BME280 – I2C Temperature Sensor

## Overview

This project demonstrates communication with the BME280 sensor using the Linux I2C interface on Raspberry Pi 5.

## Implementation

- Read and verify the BME280 Chip ID.
- Read temperature calibration coefficients.
- Configure the sensor in Forced Mode.
- Read raw temperature data using Burst Read.
- Calculate temperature using the Bosch compensation formula.
- Display temperature in degrees Celsius.

## Build

```bash
make
```

The programs are cross-compiled using the Buildroot AArch64 toolchain.

## Run on Raspberry Pi

```bash
./bme280_id
./bme280_temp
```

## Test Results

- I2C bus: `/dev/i2c-1`
- Sensor address: `0x76`
- Chip ID: `0x60`
- Initial temperature: 22.45°C
- Maximum temperature during heating: 29.34°C
- Temperature during cooling: 27.72°C

Both programs were successfully tested on Raspberry Pi 5. The sensor responded to physical temperature changes.

## Clean

```bash
make clean
```
