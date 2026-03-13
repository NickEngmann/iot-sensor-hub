# MARISOL.md — Pipeline Context for iot-sensor-hub

## Project Overview
ESP32-S3 based environmental sensor hub with BLE connectivity and native test support. Uses PlatformIO with Arduino framework for ESP32-S3 and Unity for native desktop testing.

## Build & Run
- **Language**: C++ (Arduino framework for ESP32-S3, native C++ for desktop)
- **Framework**: PlatformIO (espressif32 platform, Arduino framework)
- **Docker image**: gcc:14
- **Install deps**: `pio pkg install` or `platformio pkg install`
- **Run ESP32-S3**: `pio run -e esp32s3` then `pio monitor -e esp32s3`
- **Run native tests**: `pio test -e native`

## Testing
- **Test framework**: Unity (via PlatformIO native environment)
- **Test command**: `pio test -e native`
- **Hardware mocks needed**: No (native environment runs on desktop)
- **Known test issues**: Test placeholder only - sensor_hub implementation incomplete

## Pipeline History
- *2026-03-13* — Implement: Initial project setup with PlatformIO configuration for ESP32-S3 and native environments
- *2026-03-13* — Implement: Improve: sensor_hub.h, sensor_hub.cpp, test_sensor_hub.c — attempted implementation but tests failed after changes

## Known Issues
- sensor_hub module implementation incomplete
- Native tests failing after implementation attempts
- BLE and sensor HAL interfaces not yet implemented
- Main state machine in loop() not implemented
- OLED display integration pending
- Power management with deep sleep support not yet implemented

## Notes
- PlatformIO dual build systems: esp32s3 (hardware) and native (desktop testing)
- Unity test framework configured in native environment via platformio.ini
- Build flags include -DUNIT_TEST and -DNATIVE_BUILD for conditional compilation
- Main entry point in src/main.cpp uses #ifndef NATIVE_BUILD for Arduino-specific code
- Test files located in test/test_native/ directory
- README.md mentions include/, lib/ directories as planned but they do not exist yet
- Monitor speed set to 115200 for serial output
- Board has PSRAM support enabled via -DBOARD_HAS_PSRAM flag
- Current implementation status: skeleton code with TODOs, features listed as planned in README are not yet implemented
