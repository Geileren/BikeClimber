#pragma once

#include <Arduino.h>
#include "GY521DataConverter.h"
#include "KalmanFilter.h"

class GyroFilter
{
public:
    struct Angles
    {
        double roll;
        double pitch;
    };

    GyroFilter(IGyroConverter &gyro);

    GyroFilter::Angles filteredAngle();

private:
    IGyroConverter &gyro_;
    
    // Kalman filters for roll and pitch angles (with auto time tracking)
    KalmanFilter rollFilter_;
    KalmanFilter pitchFilter_;
};