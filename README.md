# IoT Sensor Hub

ESP32-S3 based environmental sensor hub with BLE connectivity and Android companion app.

## Overview

This project provides a comprehensive environmental monitoring solution using the ESP32-S3 microcontroller. It collects sensor data (temperature, humidity, pressure) and streams it via Bluetooth Low Energy (BLE) to companion mobile applications. The firmware includes power management features for battery operation and non-volatile storage for configuration persistence.

## Features (Planned)
- Temperature, humidity, pressure readings (BME280/BME680)
- OLED display (SSD1306 128x64)
- BLE GATT server for data streaming
- NVS configuration storage
- Power management with deep sleep

## Building

```bash
# Compile firmware
pio run

# Run native tests
pio test -e native

# Upload to device
pio run -t upload
```

## Project Structure
```
src/        - Main firmware source
include/    - Header files
lib/        - Project-specific libraries
test/       - Unity test files
  test_native/ - Tests that run on desktop (pio test -e native)
```

## Prerequisites

- PlatformIO Core (install via `pip3 install platformio` or VS Code extension)
- ESP32-S3 development board
- USB-C cable for programming and debugging
- BME280/BME680 sensor module (I2C interface)
- SSD1306 OLED display (I2C interface, optional)

## Installation

1. Clone the repository:
```bash
git clone https://github.com/NickEngmann/iot-sensor-hub.git
cd iot-sensor-hub
```

2. Install dependencies:
```bash
pio lib install
```

3. Verify the build:
```bash
pio run
```

## Usage

### Firmware Compilation

Compile the firmware for the ESP32-S3 target:
```bash
pio run
```

This will build the firmware and output an ELF file and binary for flashing.

### Native Testing

Run unit tests on the host system:
```bash
pio test -e native
```

Tests are located in `test/test_native/` and use the Unity testing framework.

### Flashing to Device

Upload firmware to the ESP32-S3:
```bash
pio run -t upload
```

Or manually:
```bash
pio run -t buildupload
```

### Serial Monitor

Open a serial monitor for debugging:
```bash
pio device monitor
```

Set the baud rate (default 115200):
```bash
pio device monitor -b 115200
```
```

## Testing

### Unit Tests

The project uses the Unity testing framework for unit tests. Native tests run on the host system:

```bash
pio test -e native
```

### Test Coverage

Tests verify:
- Battery management logic
- Sensor data processing
- BLE data formatting
- Power state transitions

### Running Individual Tests

To run specific test files:
```bash
pio test -e native -t test_battery_manager
pio test -e native -t test_sensor_processor
```

## Configuration

### Sensor Configuration

Edit `include/config/sensor_config.h` to configure:
- I2C bus settings
- Sensor addresses
- Sampling rates
- Power modes

### BLE Configuration

Edit `include/config/ble_config.h` to configure:
- Device name
- Service UUIDs
- Characteristic UUIDs
- Connection parameters

### Power Configuration

Edit `include/config/power_config.h` to configure:
- Deep sleep duration
- Wake sources
- Power saving modes

## Dependencies

### PlatformIO Libraries

- `espressif/esp32 ble`: BLE stack
- `bblanchon/ArduinoJson`: JSON parsing
- `olikraus/U8g2`: OLED display driver
- `adafruit/Adafruit BME280`: Temperature/humidity/pressure sensor
- `adafruit/Adafruit SSD1306`: OLED display driver

### Unity Testing Framework

The Unity test framework is included via PlatformIO's lib dependencies.

## Hardware Requirements

### Required

- ESP32-S3 development board (e.g., ESP32-S3-DevKitC-1)
- USB-C cable
- Breadboard and jumper wires

### Optional

- BME280 or BME680 sensor module
- SSD1306 OLED display (128x64)
- External battery (3.7V LiPo)
- Power management circuit

## Troubleshooting

### Build Failures

If `pio run` fails:
1. Ensure PlatformIO is installed: `pip3 install platformio`
2. Update PlatformIO: `pio upgrade`
3. Clean build: `pio run -t clean`

### Flash Failures

If upload fails:
1. Check USB cable and port
2. Verify board is in bootloader mode
3. Check COM port settings in `platformio.ini`

### Test Failures

If `pio test -e native` fails:
1. Ensure Unity framework is installed
2. Check test file syntax
3. Verify platformio.ini native environment configuration

## Contributing

### Code Style

- Follow existing code conventions
- Use meaningful variable and function names
- Add comments for complex logic
- Include unit tests for new features

### Pull Request Process

1. Fork the repository
2. Create a feature branch
3. Make changes and add tests
4. Run `pio test -e native` to verify tests pass
5. Submit pull request

### Issues

Report bugs or feature requests via GitHub Issues. Include:
- Description of the issue
- Steps to reproduce
- Expected vs actual behavior
- Environment details (board, PlatformIO version)

## Architecture

### Sensor Data Pipeline

1. **Data Collection**: Sensors read via I2C interface
2. **Data Processing**: Raw values converted to engineering units
3. **Data Formatting**: Structured into BLE GATT characteristics
4. **Data Transmission**: Sent to connected BLE client

### Power Management

- **Active Mode**: Full sensor sampling and BLE advertising
- **Sleep Mode**: Reduced sampling rate
- **Deep Sleep**: Minimal power consumption, wake on timer or external interrupt

### BLE GATT Server

- **Service UUID**: Custom service for sensor data
- **Characteristics**:
  - Temperature
  - Humidity
  - Pressure
  - Battery level
- **Notifications**: Real-time data updates to connected devices

## License

MIT License - see LICENSE file for details.

## Acknowledgments

- Espressif Systems for ESP32-S3 SDK
- PlatformIO for build system
- Unity testing framework
- Community contributors

## Contact

For questions or support, please open an issue on GitHub or contact the maintainers.

