#include "SensorDataProcessor.h"
#include <algorithm>
#include <vector>
#include <string>
#include <cmath>

SensorDataProcessor::SensorDataProcessor() {
    // Initialize filter buffer with invalid values
    filter_buffer_.fill(std::numeric_limits<double>::quiet_NaN());
    filter_index_ = 0;
    filter_count_ = 0;
    filter_enabled_ = true;
    filter_window_size_ = 5;
    
    // Initialize calibration data with default values
    for (int i = 0; i <= static_cast<int>(SensorType::UNKNOWN); ++i) {
        calibrations_[i] = {0.0, 1.0, 0.0, 0.0};
    }
    
    // Initialize environment data with default values
    environment_data_ = {25.0, 50.0, 1013.25};
    
    // Initialize statistics arrays
    min_values_ = {std::numeric_limits<double>::max(), std::numeric_limits<double>::max(),
                   std::numeric_limits<double>::max(), std::numeric_limits<double>::max()};
    max_values_ = {std::numeric_limits<double>::lowest(), std::numeric_limits<double>::lowest(),
                   std::numeric_limits<double>::lowest(), std::numeric_limits<double>::lowest()};
    sum_values_ = {0, 0, 0, 0};
    sum_sq_values_ = {0, 0, 0, 0};
    count_values_ = {0, 0, 0, 0};
}

SensorDataProcessor::~SensorDataProcessor() {
    // Cleanup if needed
}

ProcessedSensorData SensorDataProcessor::processReading(const SensorReading& raw) {
    ProcessedSensorData result;
    
    result.type = raw.type;
    result.timestamp = raw.timestamp;
    result.sensor_id = "sensor_" + std::to_string(static_cast<int>(raw.type));
    result.temperature_celsius = environment_data_.temperature_celsius;
    result.humidity_percent = environment_data_.humidity_percent;
    result.pressure_hpa = environment_data_.pressure_hpa;
    result.is_valid = true;
    
    // Apply calibration
    double calibrated_value = applyCalibration(raw.value, raw.type);
    
    // Apply environment compensation
    double compensated_value = compensateForConditions(calibrated_value, raw.type);
    
    // Apply filtering if enabled
    if (filter_enabled_) {
        result.filtered_value = applyFilter(raw);
    } else {
        result.filtered_value = compensated_value;
    }
    
    // Calculate confidence
    result.confidence = calculateConfidence(raw, result);
    
    // Update statistics
    updateStatistics(result);
    
    return result;
}

double SensorDataProcessor::applyFilter(const SensorReading& raw) {
    if (!filter_enabled_ || filter_window_size_ <= 0) {
        return raw.value;
    }
    
    // Add new value to filter buffer
    filter_buffer_[filter_index_] = raw.value;
    filter_index_ = (filter_index_ + 1) % filter_window_size_;
    if (filter_count_ < filter_window_size_) {
        filter_count_++;
    }
    
    // Calculate average of buffer
    double sum = 0.0;
    int count = 0;
    for (int i = 0; i < filter_window_size_ && i < filter_count_; ++i) {
        if (!std::isnan(filter_buffer_[i])) {
            sum += filter_buffer_[i];
            count++;
        }
    }
    
    return count > 0 ? sum / count : raw.value;
}

double SensorDataProcessor::compensateForConditions(double raw_value, SensorType type) {
    double compensated = raw_value;
    
    switch (type) {
        case SensorType::HUMIDITY:
            // Humidity sensors are affected by temperature
            // Typical compensation: adjust based on deviation from reference temp
            double temp_diff = environment_data_.temperature_celsius - 25.0;
            compensated *= (1.0 + 0.01 * temp_diff);
            break;
            
        case SensorType::PRESSURE:
            // Pressure sensors are affected by temperature
            compensated *= (1.0 + 0.0002 * temp_diff);
            break;
            
        case SensorType::CO2:
        case SensorType::VOC:
            // Gas sensors are affected by both temperature and humidity
            double humidity_diff = environment_data_.humidity_percent - 50.0;
            compensated *= (1.0 + 0.005 * temp_diff + 0.002 * humidity_diff);
            break;
            
        default:
            break;
    }
    
    return compensated;
}

void SensorDataProcessor::setCalibration(SensorType type, const CalibrationData& calib) {
    int index = static_cast<int>(type);
    if (index >= 0 && index <= static_cast<int>(SensorType::UNKNOWN)) {
        calibrations_[index] = calib;
    }
}

CalibrationData SensorDataProcessor::getCalibration(SensorType type) const {
    int index = static_cast<int>(type);
    if (index >= 0 && index <= static_cast<int>(SensorType::UNKNOWN)) {
        return calibrations_[index];
    }
    return {0.0, 1.0, 0.0, 0.0};
}

double SensorDataProcessor::applyCalibration(double raw_value, SensorType type) {
    int index = static_cast<int>(type);
    if (index >= 0 && index <= static_cast<int>(SensorType::UNKNOWN)) {
        const CalibrationData& calib = calibrations_[index];
        return (raw_value + calib.offset) * calib.scale;
    }
    return raw_value;
}

void SensorDataProcessor::setEnvironmentData(const EnvironmentData& env) {
    environment_data_ = env;
}

EnvironmentData SensorDataProcessor::getEnvironmentData() const {
    return environment_data_;
}

void SensorDataProcessor::updateStatistics(const ProcessedSensorData& processed) {
    int sensor_type_idx = static_cast<int>(processed.type);
    if (sensor_type_idx < 0 || sensor_type_idx >= 4) {
        return; // Only track first 4 sensor types for statistics
    }
    
    double value = processed.filtered_value;
    
    // Update min/max
    if (value < min_values_[sensor_type_idx]) {
        min_values_[sensor_type_idx] = value;
    }
    if (value > max_values_[sensor_type_idx]) {
        max_values_[sensor_type_idx] = value;
    }
    
    // Update sum and sum of squares for standard deviation
    sum_values_[sensor_type_idx] += value;
    sum_sq_values_[sensor_type_idx] += value * value;
    count_values_[sensor_type_idx]++;
}

double SensorDataProcessor::getAverage(SensorType type) const {
    int sensor_type_idx = static_cast<int>(type);
    if (sensor_type_idx < 0 || sensor_type_idx >= 4) {
        return 0.0;
    }
    if (count_values_[sensor_type_idx] == 0) {
        return 0.0;
    }
    return sum_values_[sensor_type_idx] / count_values_[sensor_type_idx];
}

double SensorDataProcessor::getMin(SensorType type) const {
    int sensor_type_idx = static_cast<int>(type);
    if (sensor_type_idx < 0 || sensor_type_idx >= 4) {
        return 0.0;
    }
    return min_values_[sensor_type_idx] == std::numeric_limits<double>::max() ? 0.0 : min_values_[sensor_type_idx];
}

double SensorDataProcessor::getMax(SensorType type) const {
    int sensor_type_idx = static_cast<int>(type);
    if (sensor_type_idx < 0 || sensor_type_idx >= 4) {
        return 0.0;
    }
    return max_values_[sensor_type_idx] == std::numeric_limits<double>::lowest() ? 0.0 : max_values_[sensor_type_idx];
}

double SensorDataProcessor::getStdDev(SensorType type) const {
    int sensor_type_idx = static_cast<int>(type);
    if (sensor_type_idx < 0 || sensor_type_idx >= 4) {
        return 0.0;
    }
    if (count_values_[sensor_type_idx] < 2) {
        return 0.0;
    }
    
    double mean = getAverage(type);
    double variance = (sum_sq_values_[sensor_type_idx] / count_values_[sensor_type_idx]) - (mean * mean);
    return std::sqrt(std::max(0.0, variance));
}

void SensorDataProcessor::resetStatistics() {
    min_values_ = {std::numeric_limits<double>::max(), std::numeric_limits<double>::max(),
                   std::numeric_limits<double>::max(), std::numeric_limits<double>::max()};
    max_values_ = {std::numeric_limits<double>::lowest(), std::numeric_limits<double>::lowest(),
                   std::numeric_limits<double>::lowest(), std::numeric_limits<double>::lowest()};
    sum_values_ = {0, 0, 0, 0};
    sum_sq_values_ = {0, 0, 0, 0};
    count_values_ = {0, 0, 0, 0};
}

double SensorDataProcessor::calculateConfidence(const SensorReading& raw, const ProcessedSensorData& processed) {
    // Confidence based on data quality and filter stability
    double confidence = 1.0;
    
    // Reduce confidence if value is outside expected range
    double avg = getAverage(processed.type);
    double stddev = getStdDev(processed.type);
    
    if (stddev > 0 && std::abs(processed.filtered_value - avg) > 3 * stddev) {
        confidence *= 0.5; // Outlier detection
    }
    
    // Reduce confidence if filter has seen few samples
    if (filter_count_ < 3) {
        confidence *= 0.8;
    }
    
    // Reduce confidence if filter buffer has NaN values
    for (int i = 0; i < filter_count_; ++i) {
        if (std::isnan(filter_buffer_[i])) {
            confidence *= 0.9;
            break;
        }
    }
    
    return std::max(0.0, std::min(1.0, confidence));
}

bool SensorDataProcessor::isDataValid(const ProcessedSensorData& processed) const {
    return processed.is_valid && processed.confidence > 0.5 && !std::isnan(processed.filtered_value);
}

std::string SensorDataProcessor::getQualityStatus(const ProcessedSensorData& processed) const {
    if (!isDataValid(processed)) {
        return "INVALID";
    }
    
    if (processed.confidence >= 0.9) {
        return "EXCELLENT";
    } else if (processed.confidence >= 0.7) {
        return "GOOD";
    } else if (processed.confidence >= 0.5) {
        return "FAIR";
    } else {
        return "POOR";
    }
}

void SensorDataProcessor::setFilterWindow(int size) {
    if (size > 0 && size <= 10) {
        filter_window_size_ = size;
    }
}

int SensorDataProcessor::getFilterWindow() const {
    return filter_window_size_;
}

void SensorDataProcessor::enableFilter(bool enable) {
    filter_enabled_ = enable;
}

bool SensorDataProcessor::isFilterEnabled() const {
    return filter_enabled_;
}

const char* SensorDataProcessor::sensorTypeToString(SensorType type) {
    switch (type) {
        case SensorType::TEMPERATURE: return "TEMPERATURE";
        case SensorType::HUMIDITY: return "HUMIDITY";
        case SensorType::PRESSURE: return "PRESSURE";
        case SensorType::CO2: return "CO2";
        case SensorType::VOC: return "VOC";
        case SensorType::PM25: return "PM25";
        case SensorType::PM10: return "PM10";
        case SensorType::LIGHT: return "LIGHT";
        case SensorType::SOUND: return "SOUND";
        case SensorType::MOTION: return "MOTION";
        case SensorType::UNKNOWN: return "UNKNOWN";
        default: return "UNKNOWN";
    }
}

SensorType SensorDataProcessor::stringToSensorType(const std::string& str) {
    if (str == "TEMPERATURE") return SensorType::TEMPERATURE;
    if (str == "HUMIDITY") return SensorType::HUMIDITY;
    if (str == "PRESSURE") return SensorType::PRESSURE;
    if (str == "CO2") return SensorType::CO2;
    if (str == "VOC") return SensorType::VOC;
    if (str == "PM25") return SensorType::PM25;
    if (str == "PM10") return SensorType::PM10;
    if (str == "LIGHT") return SensorType::LIGHT;
    if (str == "SOUND") return SensorType::SOUND;
    if (str == "MOTION") return SensorType::MOTION;
    if (str == "UNKNOWN") return SensorType::UNKNOWN;
    return SensorType::UNKNOWN;
}
