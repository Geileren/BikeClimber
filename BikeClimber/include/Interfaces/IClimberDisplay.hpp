#pragma once

#include <Arduino.h>
#include <time.h>

enum WeatherCondition
{
    SUNNY,
    CLOUDY,
    OVERCAST,
    RAINY,
    NIGHT
};

enum BatteryStatus
{
    VERYLOWBATTERY,
    LOWBATTERY,
    MEDIUMBATTERY,
    HIGHBATTERY,
    FULLBATTERY
};

class IClimberDisplay
{
public:
    // Weather data
    virtual void setWeatherCondition(WeatherCondition condition) = 0;
    virtual void setTemperature(double temperature) = 0;
    virtual void setHumidity(double humidity) = 0;
    virtual void setWindSpeed(double windSpeed) = 0;

    // Climbing data
    virtual void setAltitude(int altitude) = 0;
    virtual void setHeight(int height) = 0;
    virtual void setIncline(double incline) = 0;
    virtual void setSpeed(double speed) = 0;
    virtual void setAverageSpeed(double speed) = 0;

    // Device status
    virtual void setBatteryLevel(BatteryStatus level) = 0;
    virtual void setConnectionStatus(bool isConnected) = 0;
    virtual void setTime(time_t time) = 0;

    // Display control
    virtual void update() = 0;
    virtual void clear() = 0;
};