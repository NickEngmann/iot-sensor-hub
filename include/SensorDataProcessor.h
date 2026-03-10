#ifndef SENSOR_DATA_PROCESSOR_H
#define SENSOR_DATA_PROCESSOR_H

#include <array>
#include <functional>
#include <cmath>
#include <cstdint>
#include <limits>

#ifdef NATIVE_BUILD
#include <iostream>
#endif

// Sensor types supported by the IoT Sensor Hub
enum class SensorType {
    TEMPERATURE = 0,
    HUMIDITY = 1,
    PRESSURE = 2,
    CO2 = 3,
    VOC = 4,
    PM25 = 5,
    PM10 = 6,
    LIGHT = 7,
    SOUND = 8,
    MOTION = 9,
    UNKNOWN = 10
};

// Raw sensor reading structure
struct SensorReading {
    double value;
    SensorType type;
    int64_t timestamp;  // Unix timestamp in milliseconds
};

// Processed sensor data with filtering and metadata
struct ProcessedSensorData {
    double filtered_value;
    double confidence;  // 0.0 to 1.0, higher is more reliable
    SensorType type;
    int64_t timestamp;
    double temperature_celsius;  // Reference temperature
    double humidity_percent;     // Reference humidity
    double pressure_hpa;         // Reference pressure
    bool is_valid;               // Validity flag
    std::string sensor_id;       // Sensor identifier
};

// Sensor calibration data
struct CalibrationData {
    double offset;
    double scale;
    double temperature_coefficient;
    double humidity_coefficient;
};

// Environment compensation data
struct EnvironmentData {
    double temperature_celsius;
    double humidity_percent;
    double pressure_hpa;
};

class SensorDataProcessor {
public:
    SensorDataProcessor();
    ~SensorDataProcessor();

    // Basic processing functions
    ProcessedSensorData processReading(const SensorReading& raw);
    double applyFilter(const SensorReading& raw);
    double compensateForConditions(double raw_value, SensorType type);

    // Calibration functions
    void setCalibration(SensorType type, const CalibrationData& calib);
    CalibrationData getCalibration(SensorType type) const;
    double applyCalibration(double raw_value, SensorType type);

    // Environment compensation
    void setEnvironmentData(const EnvironmentData& env);
    EnvironmentData getEnvironmentData() const;

    // Statistics tracking
    void updateStatistics(const ProcessedSensorData& processed);
    double getAverage(SensorType type) const;
    double getMin(SensorType type) const;
    double getMax(SensorType type) const;
    double getStdDev(SensorType type) const;
    void resetStatistics();

    // Data quality assessment
    double calculateConfidence(const SensorReading& raw, const ProcessedSensorData& processed);
    bool isDataValid(const ProcessedSensorData& processed) const;
    std::string getQualityStatus(const ProcessedSensorData& processed) const;

    // Filter configuration
    void setFilterWindow(int size);
    int getFilterWindow() const;
    void enableFilter(bool enable);
    bool isFilterEnabled() const;

    // Utility functions
    static const char* sensorTypeToString(SensorType type);
    static SensorType stringToSensorType(const std::string& str);

private:
    // Calibration data for each sensor type
    CalibrationData calibrations_[static_cast<int>(SensorType::UNKNOWN) + 1];
    
    // Environment data
    EnvironmentData environment_data_;
    
    // Filter settings
    bool filter_enabled_;
    int filter_window_size_;
    std::array<double, 10> filter_buffer_;
    int filter_index_;
    int filter_count_;

    // Statistics tracking
    std::array<double, 4> min_values_ = {
        std::numeric_limits<double>::max(),
        std::numeric_limits<double>::max(),
        std::numeric_limits<double>::max(),
        std::numeric_limits<double>::max()
    };
    std::array<double, 4> max_values_ = {
        std::numeric_limits<double>::lowest(),
        std::numeric_limits<double>::lowest(),
        std::numeric_limits<double>::lowest(),
        std::numeric_limits<double>::lowest()
    };
    std::array<double, 4> sum_values_ = {0, 0, 0, 0};
    std::array<double, 4> sum_sq_values_ = {0, 0, 0, 0};
    std::array<int, 4> count_values_ = {0, 0, 0, 0};
};

#endif // SENSOR_DATA_PROCESSOR_H
