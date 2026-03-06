# IoT Sensor Hub

ESP32-S3 based environmental sensor hub with BLE connectivity and Android companion app.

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
