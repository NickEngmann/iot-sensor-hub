# IoT Sensor Hub

ESP32-S3 based environmental sensor hub with BLE connectivity and Android companion app.

## Overview

This project implements an IoT sensor hub using the ESP32-S3 microcontroller. The hub collects data from environmental sensors (BME280/BME680), displays readings on an OLED screen, and transmits data via BLE to an Android companion app.

**Current Status**: This is a work-in-progress project. The core framework is set up with PlatformIO, but the main implementation is incomplete. See the [Implementation Status](#implementation-status) section for details.

## Features

### Implemented
- PlatformIO project configuration for ESP32-S3 and native testing
- Basic project structure with main.cpp entry point
- Unity test framework setup for native builds

### Planned
- BME280/BME680 sensor driver integration
- OLED display driver for local readings
- BLE GATT server for Android app communication
- State machine for sensor data collection and transmission
- Android companion app for data visualization

## Implementation Status

**Current State**: The project has a minimal skeleton implementation in `src/main.cpp` with TODO placeholders for the main functionality. The following components are planned but not yet implemented:

- `sensor_hub.cpp` - Sensor data collection logic
- `ble_server.cpp` - BLE GATT server implementation
- `state_machine.cpp` - State machine for operation modes
- `include/` directory with header files
- `lib/` directory with external dependencies
- `test/` directory with comprehensive test suite

## Prerequisites

- [PlatformIO](https://platformio.org/) (v6.0+)
- [ESP32-S3 Development Board](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/hw-reference/esp32s3/user-guide-devkitc-1.html)
- [BME280/BME680 Sensor Module](https://www.bosch-sensortec.com/products/environmental-sensors/)
- [OLED Display Module](https://www.adafruit.com/product/3651)
- [Android Device](https://developer.android.com/) with BLE support

## Installation

1. **Clone the repository**:
   ```bash
   git clone <repository-url>
   cd iot-sensor-hub
   ```

2. **Install PlatformIO dependencies**:
   ```bash
   pio pkg install
   ```

3. **Install platform dependencies**:
   ```bash
   pio pkg install --platform espressif32
   ```

4. **Install platform dependencies**:
   ```bash
   pio pkg install --platform espressif32
   ```

## Build & Run

### ESP32-S3 Build
```bash
pio run -t build
```

### ESP32-S3 Flash
```bash
pio run -t upload
```

### ESP32-S3 Monitor
```bash
pio device monitor
```

### Native Build (for testing)
```bash
pio run -e native -t build
```

### Native Test
```bash
pio test -e native
```

### Run specific test file
```bash
pio test -e native --test-file test/test_native/test_placeholder.cpp
```

## Testing

### Test Structure

- **test/test_native/** - Unity test files for desktop execution
- **test/test_esp32/** - ESP32-specific integration tests (planned)

### Running Tests

```bash
# Run all native tests
pio test -e native

# Run specific test file
pio test -e native --test-file test/test_native/test_placeholder.cpp
```

### Test Configuration

- **Test Framework**: Unity Test Framework (via PlatformIO)
- **Test Environment**: Native build (desktop) and ESP32-S3
- **Mock Hardware**: Sensor mocks available for native testing
- **Known Issues**: Current test suite contains placeholder tests only

## Project Structure

```
iot-sensor-hub/
├── src/
│   └── main.cpp          # Main entry point (placeholder implementation)
├── test/
│   └── test_native/      # Native unit tests (placeholder)
├── platformio.ini        # PlatformIO configuration
└── README.md             # This file
```

**Planned Directories** (not yet implemented):
- `include/` - Header files for sensor_hub, ble_server, state_machine
- `lib/` - External library dependencies (BME280 driver, OLED display driver)
- `test/` - Additional test files for sensor_hub and BLE integration
- `android-app/` - Android companion app for BLE data visualization

## Hardware Configuration

### ESP32-S3 Pinout

| Component | ESP32-S3 Pin | Description |
|-----------|--------------|-------------|
| SDA | GPIO 6 | I2C Data Line |
| SCL | GPIO 7 | I2C Clock Line |
| OLED_CS | GPIO 5 | OLED Chip Select |
| OLED_DC | GPIO 4 | OLED Data/Command |
| OLED_RST | GPIO 18 | OLED Reset |
| BLE_ANT | GPIO 21 | BLE Antenna |

### Sensor Connections

- **BME280/BME680**: Connected via I2C to GPIO 6 (SDA) and GPIO 7 (SCL)
- **OLED Display**: Connected via SPI to GPIO 5, 4, 18

## BLE Configuration

### GATT Service UUIDs

- **Service UUID**: `00001810-0000-1000-8000-00805f9b34fb`
- **Characteristics**:
  - Temperature: `00002a6e-0000-1000-8000-00805f9b34fb`
  - Humidity: `00002a6f-0000-1000-8000-00805f9b34fb`
  - Pressure: `00002a02-0000-1000-8000-00805f9b34fb`

### Android App Requirements

- Android 5.0 (API 21) or higher
- BLE support
- Location permissions for BLE scanning

## Troubleshooting

### Common Issues

1. **Build fails on ESP32-S3**
   - Ensure PlatformIO is updated to latest version
   - Check that ESP32-S3 board is selected in platformio.ini
   - Verify all dependencies are installed

2. **Native tests fail**
   - Ensure Unity framework is properly configured
   - Check that test files are in the correct directory
   - Verify platformio.ini has native build environment

3. **BLE connection fails**
   - Ensure Android app has location permissions
   - Check that ESP32-S3 is in BLE advertising mode
   - Verify BLE service UUIDs match between device and app

## References

- [ESP32-S3 Datasheet](https://www.espressif.com/en/products/socs/esp32-s3)
- [PlatformIO Documentation](https://docs.platformio.org/)
- [Unity Test Framework](https://unity-test-framework.readthedocs.io/)
- [BME280 Datasheet](https://www.bosch-sensortec.com/products/environmental-sensors/)
- [BLE GATT Specification](https://www.bluetooth.com/specifications/gatt/)

## License

MIT License - See LICENSE file for details

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

## Contact

For questions or issues, please open an issue on the GitHub repository.
