#include "sensor_hub.h"
#include <map>
#include <string>

// Simulated sensor data storage for native builds
static std::map<uint32_t, sensor_data_t> simulatedStorage;
static uint32_t storageIndex = 0;

SensorHub::SensorHub() 
    : currentState(STATE_INIT),
      bleConnected(false),
      sensorsInitialized(false),
      displayInitialized(false),
      storageInitialized(false) {
    currentData.temperature = 0.0f;
    currentData.humidity = 0.0f;
    currentData.pressure = 0.0f;
    currentData.valid = false;
}

SensorHub::~SensorHub() {
    // Cleanup resources
}

void SensorHub::begin() {
    currentState = STATE_INIT;
    initSensors();
    initDisplay();
    initBLE();
    initStorage();
    currentState = STATE_IDLE;
}

void SensorHub::initSensors() {
    #ifndef NATIVE_BUILD
    // ESP32 hardware initialization would go here
    // BME280/BME680 I2C setup
    #else
    // Native build simulation - sensors are initialized
    sensorsInitialized = true;
    #endif
}

void SensorHub::initDisplay() {
    #ifndef NATIVE_BUILD
    // SSD1306 OLED display initialization
    #else
    displayInitialized = true;
    #endif
}

void SensorHub::initBLE() {
    #ifndef NATIVE_BUILD
    // BLE initialization for ESP32-S3
    #else
    bleConnected = true;  // Simulate BLE connected for native builds
    #endif
}

void SensorHub::initStorage() {
    #ifndef NATIVE_BUILD
    // NVS initialization for persistent storage
    #else
    storageInitialized = true;
    #endif
}

void SensorHub::run() {
    switch (currentState) {
        case STATE_INIT:
            // Already initialized in begin()
            break;
            
        case STATE_SENSOR_READING:
            currentData = readSensorData();
            if (isSensorDataValid(currentData)) {
                currentState = STATE_DATA_PROCESSING;
            } else {
                currentState = STATE_IDLE;
            }
            break;
            
        case STATE_DATA_PROCESSING:
            // Process sensor data (filtering, calibration)
            currentState = STATE_BLE_TRANSMISSION;
            break;
            
        case STATE_BLE_TRANSMISSION:
            if (bleConnected) {
                broadcastData(currentData);
                currentState = STATE_STORAGE;
            } else {
                currentState = STATE_IDLE;
            }
            break;
            
        case STATE_STORAGE:
            saveToStorage(currentData);
            currentState = STATE_IDLE;
            break;
            
        case STATE_IDLE:
            // Wait for next cycle
            break;
            
        default:
            currentState = STATE_IDLE;
            break;
    }
}

state_t SensorHub::getState() {
    return currentState;
}

void SensorHub::setState(state_t newState) {
    currentState = newState;
}

sensor_data_t SensorHub::readSensorData() {
    sensor_data_t data;
    
    #ifndef NATIVE_BUILD
    // Real sensor reading from BME280/BME680
    // data.temperature = bme280.readTemperature();
    // data.humidity = bme280.readHumidity();
    // data.pressure = bme280.readPressure();
    #else
    // Simulated sensor data for native builds
    data.temperature = 23.5f + (rand() % 100) / 100.0f;  // 23.5-24.5°C
    data.humidity = 45.0f + (rand() % 200) / 100.0f;     // 45-47%
    data.pressure = 1013.25f + (rand() % 500) / 100.0f;  // 1013-1018 hPa
    data.valid = true;
    #endif
    
    data.timestamp = millis();
    return data;
}

bool SensorHub::isSensorDataValid(const sensor_data_t& data) {
    // Validate sensor readings within expected ranges
    if (!data.valid) return false;
    
    // Temperature range: -40°C to 85°C for BME280
    if (data.temperature < -40.0f || data.temperature > 85.0f) return false;
    
    // Humidity range: 0-100% RH
    if (data.humidity < 0.0f || data.humidity > 100.0f) return false;
    
    // Pressure range: 300-1100 hPa
    if (data.pressure < 300.0f || data.pressure > 1100.0f) return false;
    
    return true;
}

void SensorHub::broadcastData(const sensor_data_t& data) {
    #ifndef NATIVE_BUILD
    // BLE advertisement with sensor data
    // bleService.setValue(data);
    // bleService.notify();
    #else
    // Simulated BLE broadcast
    #endif
}

bool SensorHub::isBLEConnected() {
    return bleConnected;
}

void SensorHub::saveToStorage(const sensor_data_t& data) {
    #ifndef NATIVE_BUILD
    // NVS storage for ESP32
    // nvs_set_u32(handle, "index", index);
    // nvs_set_float(handle, "temp", data.temperature);
    #else
    // Simulated storage for native builds
    simulatedStorage[storageIndex] = data;
    storageIndex++;
    #endif
}

sensor_data_t SensorHub::loadFromStorage(uint32_t index) {
    sensor_data_t data;
    data.valid = false;
    
    #ifndef NATIVE_BUILD
    // NVS retrieval
    // nvs_get_u32(handle, "index", &index);
    #else
    // Simulated retrieval for native builds
    auto it = simulatedStorage.find(index);
    if (it != simulatedStorage.end()) {
        data = it->second;
        data.valid = true;
    }
    #endif
    
    return data;
}

void SensorHub::updateDisplay(const sensor_data_t& data) {
    #ifndef NATIVE_BUILD
    // SSD1306 OLED display update
    // display.clearDisplay();
    // display.printf("Temp: %.1f°C\n", data.temperature);
    // display.printf("Hum: %.1f%%\n", data.humidity);
    // display.printf("Press: %.1fhPa\n", data.pressure);
    // display.display();
    #else
    // Simulated display update
    #endif
}
