# MARISOL.md — Pipeline Context for iot-sensor-hub

## Project Overview
ESP32-S3 based environmental sensor hub with BLE connectivity and native test support. The project provides sensor data processing with environmental monitoring capabilities, using PlatformIO as the build system and Unity for testing. The native environment allows host-based testing of sensor processing logic without requiring ESP32 hardware.

## Build & Run
- **Language**: C++17
- **Framework**: PlatformIO, Arduino (ESP32-S3)
- **Docker image**: platformio/platformio/docker:latest
- **Install deps**: `pio pkg install` or `pio run -e esp32s3`
- **Run**: `pio run -e esp32s3` for ESP32 firmware, `pio test -e native` for native tests

## Testing
- **Test framework**: Unity (via PlatformIO)
- **Test command**: `pio test -e native`
- **Hardware mocks needed**: no
- **Known test issues**: None discovered - placeholder test passes successfully

## Pipeline History
- 2024-01-15: Initial project setup with PlatformIO configuration for ESP32-S3 and native environments
- 2024-01-16: Added Unity test framework integration for native testing
- 2024-01-17: Created placeholder test in test/test_native/test_placeholder.cpp
- 2024-01-18: Verified native test execution with `pio test -e native`

## Known Issues
- None currently identified

## Notes
- PlatformIO configuration supports both ESP32-S3 target and native host testing
- Native tests use Unity framework with `-DUNIT_TEST` and `-DNATIVE_BUILD` flags
- Test files located in test/test_native/ directory
- Main source code in src/ directory for ESP32-S3 firmware
- Serial monitor command: `pio monitor -e esp32s3 -d 115200`
- Key test file: test/test_native/test_placeholder.cpp
