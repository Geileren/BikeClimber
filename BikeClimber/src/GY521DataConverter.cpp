#include "GY521DataConverter.h"

GY521DataConverter::GY521DataConverter(GY521 gyro, const SensorOffsets* offsets)
    : gyro_(gyro)
{
    // If no custom offsets provided, use defaults
    if (offsets == nullptr) {
        // Default calibration offsets
        calibrationOffsets_.accelX = 0.13;
        calibrationOffsets_.accelY = 0.00;
        calibrationOffsets_.accelZ = 0.01;
        calibrationOffsets_.gyroX = -0.04;
        calibrationOffsets_.gyroY = 0.01;
        calibrationOffsets_.gyroZ = 0.00;
    } else {
        calibrationOffsets_ = *offsets;
    }
}

double GY521DataConverter::readTemp()
{
    return convertTemp(gyro_.readTempRaw());
}

GY521DataConverter::GyroData GY521DataConverter::readAll()
{
    // Read raw sensor data
    auto rawData = gyro_.readAllRaw();
    
    // Convert raw data to physical units and apply calibration
    double accX = convertAcc(rawData.accX) - calibrationOffsets_.accelX;
    double accY = convertAcc(rawData.accY) - calibrationOffsets_.accelY;
    double accZ = convertAcc(rawData.accZ) - calibrationOffsets_.accelZ;
    
    double gyroX = convertGyro(rawData.gyroX) - calibrationOffsets_.gyroX;
    double gyroY = convertGyro(rawData.gyroY) - calibrationOffsets_.gyroY;
    double gyroZ = convertGyro(rawData.gyroZ) - calibrationOffsets_.gyroZ;
    
    double temp = convertTemp(rawData.temp);
    
    // Calculate angles from accelerometer data
    double rollAngle = calcRollAngle(accX, accY, accZ);
    double pitchAngle = calcPitchAngle(accX, accY, accZ);
    
    // Create and return the processed data structure
    GyroData procdData;
    procdData.rollAngle = rollAngle;
    procdData.pitchAngle = pitchAngle;
    procdData.rollRate = gyroX;  // X-axis gyro rate
    procdData.pitchRate = gyroY; // Y-axis gyro rate
    procdData.yawRate = gyroZ;   // Z-axis gyro rate
    procdData.temp = temp;
    
    return procdData;
}

void GY521DataConverter::setCalibrationOffsets(const SensorOffsets& offsets)
{
    calibrationOffsets_ = offsets;
}

double GY521DataConverter::convertTemp(int16_t rawTemp) const
{
    // MPU6050 temperature sensor: 340 LSB/°C, 36.53°C offset
    return rawTemp / 340.0 + 36.53;
}

double GY521DataConverter::convertAcc(int16_t rawAcc) const
{
    // LSB sensitivity depends on the selected range
    // 2^14 LSB/g for ±2g range, 2^13 LSB/g for ±4g, etc.
    double LSBSensitivity = pow(2, 14 - gyro_.accelRange); 
    return rawAcc / LSBSensitivity;
}

double GY521DataConverter::convertGyro(int16_t rawGyro) const
{
    // LSB sensitivity depends on the selected range
    // 131 LSB/(°/s) for ±250°/s, 65.5 LSB/(°/s) for ±500°/s, etc.
    double LSBSensitivity;
    switch (gyro_.gyroRange)
    {
        case GY521::GyroRange::low250dps:    LSBSensitivity = 131.0; break;
        case GY521::GyroRange::midLow500dps: LSBSensitivity = 65.5;  break;
        case GY521::GyroRange::midHigh1000dps: LSBSensitivity = 32.8;  break;
        case GY521::GyroRange::high2000dps:  LSBSensitivity = 16.4;  break;
        default: LSBSensitivity = 131.0; break; // Default to most sensitive range
    }
    return rawGyro / LSBSensitivity;
}

double GY521DataConverter::calcRollAngle(double accX, double accY, double accZ) const
{
    // Calculate roll angle using atan2 for better numerical stability
    // Roll = atan2(accY, sqrt(accX² + accZ²))
    double oppSide = accY;
    double adjSide = sqrt(pow(accX, 2) + pow(accZ, 2));
    
    double rollAngleRad = atan2(oppSide, adjSide);
    return rollAngleRad * 180.0 / PI; // Convert to degrees
}

double GY521DataConverter::calcPitchAngle(double accX, double accY, double accZ) const
{
    // Calculate pitch angle using atan2 for better numerical stability
    // Pitch = atan2(-accX, sqrt(accY² + accZ²))
    double oppSide = -accX;
    double adjSide = sqrt(pow(accY, 2) + pow(accZ, 2));
    
    double pitchAngleRad = atan2(oppSide, adjSide);
    return pitchAngleRad * 180.0 / PI; // Convert to degrees
}
