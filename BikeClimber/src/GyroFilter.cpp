#include "GyroFilter.h"

GyroFilter::GyroFilter(IGyroConverter &gyro)
    : gyro_(gyro),
      rollFilter_(0.0, 4.0, 16.0, 9.0, 0.010, true),  // Auto time tracking enabled
      pitchFilter_(0.0, 4.0, 16.0, 9.0, 0.010, true)   // Auto time tracking enabled
{
}

GyroFilter::Angles GyroFilter::filteredAngle()
{
    auto measurement = gyro_.readAll();

    // Update filters - they will automatically track time between updates
    double rollAngle = rollFilter_.update(measurement.rollAngle, measurement.rollRate);
    double pitchAngle = pitchFilter_.update(measurement.pitchAngle, measurement.pitchRate);

    GyroFilter::Angles a;
    a.pitch = pitchAngle;
    a.roll = rollAngle;

    return a;
}
