#pragma once

#include <Arduino.h>
#include "Interfaces/IGyroConverter.h"
#include "GY521.h"

/**
 * @class GY521DataConverter
 * @brief Converts raw GY521 sensor data to meaningful physical quantities
 * 
 * This class handles the conversion of raw sensor readings from the GY521 (MPU6050)
 * into calibrated, physical units (degrees, degrees/second, g-forces, etc.).
 */
class GY521DataConverter : public IGyroConverter
{
public:
    /**
     * @brief Sensor calibration offsets structure
     */
    struct SensorOffsets
    {
        double accelX = 0.0;
        double accelY = 0.0;
        double accelZ = 0.0;
        double gyroX = 0.0;
        double gyroY = 0.0;
        double gyroZ = 0.0;
    };

    /**
     * @brief Construct a new GY521DataConverter object
     * 
     * @param gyro The GY521 sensor instance
     * @param offsets Optional sensor calibration offsets (nullptr for defaults)
     */
    GY521DataConverter(GY521 gyro, const SensorOffsets* offsets = nullptr);

    /**
     * @brief Read temperature in degrees Celsius
     * 
     * @return double Temperature in °C
     */
    double readTemp() override;

    /**
     * @brief Read all sensor data and return processed values
     * 
     * @return GyroData Processed sensor data including angles and rates
     */
    GyroData readAll() override;

    /**
     * @brief Set new calibration offsets
     * 
     * @param offsets New sensor calibration offsets
     */
    void setCalibrationOffsets(const SensorOffsets& offsets);

private:
    GY521 gyro_;
    SensorOffsets calibrationOffsets_;

    /**
     * @brief Convert raw temperature reading to degrees Celsius
     * 
     * @param rawTemp Raw temperature reading
     * @return double Temperature in °C
     */
    double convertTemp(int16_t rawTemp) const;

    /**
     * @brief Convert raw accelerometer reading to g-forces
     * 
     * @param rawAcc Raw accelerometer reading
     * @return double Acceleration in g-forces
     */
    double convertAcc(int16_t rawAcc) const;

    /**
     * @brief Convert raw gyroscope reading to degrees per second
     * 
     * @param rawGyro Raw gyroscope reading
     * @return double Angular rate in degrees/second
     */
    double convertGyro(int16_t rawGyro) const;

    /**
     * @brief Calculate roll angle from accelerometer data
     * 
     * @param accX X-axis acceleration (g-forces)
     * @param accY Y-axis acceleration (g-forces)
     * @param accZ Z-axis acceleration (g-forces)
     * @return double Roll angle in degrees
     */
    double calcRollAngle(double accX, double accY, double accZ) const;

    /**
     * @brief Calculate pitch angle from accelerometer data
     * 
     * @param accX X-axis acceleration (g-forces)
     * @param accY Y-axis acceleration (g-forces)
     * @param accZ Z-axis acceleration (g-forces)
     * @return double Pitch angle in degrees
     */
    double calcPitchAngle(double accX, double accY, double accZ) const;
};