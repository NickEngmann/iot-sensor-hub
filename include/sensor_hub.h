#ifndef SENSOR_HUB_H
#define SENSOR_HUB_H

#include <stdint.h>
#include <stdbool.h>

// Sensor types supported
typedef enum {
    SENSOR_TYPE_NONE = 0,
    SENSOR_TYPE_TEMP_HUMID_PRESS = 1,  // BME280/BME680
    SENSOR_TYPE_OLED_DISPLAY = 2,
    SENSOR_TYPE_BLE = 3,
    SENSOR_TYPE_NVS_STORAGE = 4
} sensor_type_t;

// Sensor data structure
typedef struct {
    float temperature;
    float humidity;
    float pressure;
    uint32_t timestamp;
    bool valid;
} sensor_data_t;

// State machine states
typedef enum {
    STATE_INIT = 0,
    STATE_SENSOR_READING,
    STATE_DATA_PROCESSING,
    STATE_BLE_TRANSMISSION,
    STATE_STORAGE,
    STATE_IDLE
} state_t;

// Sensor Hub class interface
class SensorHub {
public:
    SensorHub();
    ~SensorHub();
    
    // Initialization
    void begin();
    void initSensors();
    void initDisplay();
    void initBLE();
    void initStorage();
    
    // State machine
    void run();
    state_t getState();
    void setState(state_t newState);
    
    // Sensor operations
    sensor_data_t readSensorData();
    bool isSensorDataValid(const sensor_data_t& data);
    
    // BLE operations
    void broadcastData(const sensor_data_t& data);
    bool isBLEConnected();
    
    // Storage operations
    void saveToStorage(const sensor_data_t& data);
    sensor_data_t loadFromStorage(uint32_t index);
    
    // Display operations
    void updateDisplay(const sensor_data_t& data);
    
private:
    state_t currentState;
    sensor_data_t currentData;
    bool bleConnected;
    bool sensorsInitialized;
    bool displayInitialized;
    bool storageInitialized;
};

#endif // SENSOR_HUB_H
