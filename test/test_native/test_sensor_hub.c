#include "unity.h"
#include "sensor_hub.h"
#include <string.h>

void setUp(void) {
    // Initialize sensor hub for each test
    sensor_hub_init();
}

void tearDown(void) {
    // Cleanup if needed
}

void test_sensor_hub_initialization(void) {
    // Test that sensor hub initializes correctly
    TEST_ASSERT_EQUAL(SensorHubState_IDLE, sensor_hub_get_state());
    TEST_ASSERT_EQUAL(0, sensor_hub_get_temperature());
    TEST_ASSERT_EQUAL(0, sensor_hub_get_humidity());
    TEST_ASSERT_EQUAL(0, sensor_hub_get_pressure());
    TEST_ASSERT_EQUAL(0, sensor_hub_get_gas_resistance());
}

void test_sensor_data_parsing_bme280(void) {
    // Test parsing BME280 sensor data
    const char* bme280_data = "BME280:25.5C:60.2%:1013.25hPa:450kOhm";
    
    TEST_ASSERT_TRUE(sensor_hub_parse_sensor_data(bme280_data));
    TEST_ASSERT_EQUAL(25.5, sensor_hub_get_temperature(), 0.1);
    TEST_ASSERT_EQUAL(60.2, sensor_hub_get_humidity(), 0.1);
    TEST_ASSERT_EQUAL(1013.25, sensor_hub_get_pressure(), 0.1);
    TEST_ASSERT_EQUAL(450, sensor_hub_get_gas_resistance(), 10);
}

void test_sensor_data_parsing_bme680(void) {
    // Test parsing BME680 sensor data
    const char* bme680_data = "BME680:28.3C:55.8%:1015.0hPa:320kOhm";
    
    TEST_ASSERT_TRUE(sensor_hub_parse_sensor_data(bme680_data));
    TEST_ASSERT_EQUAL(28.3, sensor_hub_get_temperature(), 0.1);
    TEST_ASSERT_EQUAL(55.8, sensor_hub_get_humidity(), 0.1);
    TEST_ASSERT_EQUAL(1015.0, sensor_hub_get_pressure(), 0.1);
    TEST_ASSERT_EQUAL(320, sensor_hub_get_gas_resistance(), 10);
}

void test_sensor_data_parsing_invalid(void) {
    // Test parsing invalid sensor data
    const char* invalid_data = "INVALID:25.5C:60.2%";
    
    TEST_ASSERT_FALSE(sensor_hub_parse_sensor_data(invalid_data));
}

void test_sensor_data_parsing_empty(void) {
    // Test parsing empty sensor data
    const char* empty_data = "";
    
    TEST_ASSERT_FALSE(sensor_hub_parse_sensor_data(empty_data));
}

void test_state_machine_idle_to_reading(void) {
    // Test state transition from IDLE to READING
    sensor_hub_set_state(SensorHubState_READING);
    TEST_ASSERT_EQUAL(SensorHubState_READING, sensor_hub_get_state());
}

void test_state_machine_reading_to_idle(void) {
    // Test state transition from READING to IDLE
    sensor_hub_set_state(SensorHubState_READING);
    sensor_hub_set_state(SensorHubState_IDLE);
    TEST_ASSERT_EQUAL(SensorHubState_IDLE, sensor_hub_get_state());
}

void test_state_machine_all_states(void) {
    // Test all valid state transitions
    sensor_hub_set_state(SensorHubState_IDLE);
    TEST_ASSERT_EQUAL(SensorHubState_IDLE, sensor_hub_get_state());
    
    sensor_hub_set_state(SensorHubState_READING);
    TEST_ASSERT_EQUAL(SensorHubState_READING, sensor_hub_get_state());
    
    sensor_hub_set_state(SensorHubState_BLE_CONNECTING);
    TEST_ASSERT_EQUAL(SensorHubState_BLE_CONNECTING, sensor_hub_get_state());
    
    sensor_hub_set_state(SensorHubState_BLE_CONNECTED);
    TEST_ASSERT_EQUAL(SensorHubState_BLE_CONNECTED, sensor_hub_get_state());
    
    sensor_hub_set_state(SensorHubState_ERROR);
    TEST_ASSERT_EQUAL(SensorHubState_ERROR, sensor_hub_get_state());
}

void test_sensor_data_with_missing_values(void) {
    // Test parsing sensor data with missing optional values
    const char* partial_data = "BME280:25.5C:60.2%:1013.25hPa";
    
    TEST_ASSERT_TRUE(sensor_hub_parse_sensor_data(partial_data));
    TEST_ASSERT_EQUAL(25.5, sensor_hub_get_temperature(), 0.1);
    TEST_ASSERT_EQUAL(60.2, sensor_hub_get_humidity(), 0.1);
    TEST_ASSERT_EQUAL(1013.25, sensor_hub_get_pressure(), 0.1);
    TEST_ASSERT_EQUAL(0, sensor_hub_get_gas_resistance());
}

void test_sensor_data_with_negative_temperature(void) {
    // Test parsing sensor data with negative temperature
    const char* cold_data = "BME280:-5.2C:45.0%:1010.5hPa:500kOhm";
    
    TEST_ASSERT_TRUE(sensor_hub_parse_sensor_data(cold_data));
    TEST_ASSERT_EQUAL(-5.2, sensor_hub_get_temperature(), 0.1);
    TEST_ASSERT_EQUAL(45.0, sensor_hub_get_humidity(), 0.1);
    TEST_ASSERT_EQUAL(1010.5, sensor_hub_get_pressure(), 0.1);
    TEST_ASSERT_EQUAL(500, sensor_hub_get_gas_resistance(), 10);
}

void test_sensor_data_extreme_values(void) {
    // Test parsing sensor data with extreme values
    const char* extreme_data = "BME280:60.0C:95.0%:800.0hPa:10kOhm";
    
    TEST_ASSERT_TRUE(sensor_hub_parse_sensor_data(extreme_data));
    TEST_ASSERT_EQUAL(60.0, sensor_hub_get_temperature(), 0.1);
    TEST_ASSERT_EQUAL(95.0, sensor_hub_get_humidity(), 0.1);
    TEST_ASSERT_EQUAL(800.0, sensor_hub_get_pressure(), 0.1);
    TEST_ASSERT_EQUAL(10, sensor_hub_get_gas_resistance(), 1);
}
