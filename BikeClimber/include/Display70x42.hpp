#pragma once

#include <Arduino.h>
#include <U8g2lib.h>

#include "Interfaces/IClimberDisplay.hpp"

#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>
#endif
#ifdef U8X8_HAVE_HW_I2C
#include <Wire.h>
#endif
#define LED_COUNT 1
#define LED_PIN 2
#define SDA_PIN 5
#define SCL_PIN 6

class Display70x42 : public IClimberDisplay
{
public:
    Display70x42();

    // Device status
    void setBatteryLevel(BatteryStatus level) override;
    void setConnectionStatus(bool isConnected) override;
    void setTime(time_t time) override;

    // Weather data
    void setWeatherCondition(WeatherCondition condition) override;
    void setTemperature(double temperature) override;
    void setHumidity(double humidity) override;
    void setWindSpeed(double windSpeed) override;

    // Climber data
    void setAltitude(int altitude) override;
    void setHeight(int height) override;
    void setIncline(double incline) override;
    void setSpeed(double speed) override;
    void setAverageSpeed(double avgSpeed) override;

    // Display controls
    void update() override;
    void clear() override;
    void begin();

private:
    // display driver
    U8G2_SSD1306_72X40_ER_F_HW_I2C u8g2;

    // fonts - https://github.com/olikraus/u8g2/wiki/fntlistall
    const uint8_t *weatherIconFont = u8g2_font_open_iconic_weather_1x_t;
    const uint8_t *batteryIconFont = u8g2_font_siji_t_6x10;
    const uint8_t *connectionIconFont = u8g2_font_siji_t_6x10;
    const uint8_t *bigTextFont = u8g2_font_8x13B_mf;
    const uint8_t *TinyTextFont = u8g2_font_tiny5_te;

    // ascii codes for weather icons
    enum WeatherIcon
    {
        SUNNY_ICON = 69,
        CLOUDY_ICON = 65,
        OVERCAST_ICON = 64,
        RAINY_ICON = 67,
        NIGHT_ICON = 66
    };

    // unicode values for battery icons
    enum BatteryIcon
    {
        LOWBATTERY_ICON = 57853,
        MEDIUMBATTERY_ICON = 57854,
        HIGHBATTERY_ICON = 57855,
    };

    // unicode values for connection icons
    enum ConnectionIcon
    {
        DISCONNECTED_ICON = 57356,
        CONNECTED_ICON = 57355
    };

    // drawing functions
    void setUpFrame();
    void drawHeader();
    void drawCenter();
    void drawFooter();

    // current data

    // Device status
    BatteryIcon currentBatteryLevel = HIGHBATTERY_ICON;
    ConnectionIcon connectionIcon = DISCONNECTED_ICON;
    time_t currentTime = 0;

    // Weather data
    WeatherIcon currentWeatherCondition = SUNNY_ICON;
    double currentTemperature = 0.0;
    double currentHumidity = 0.0;
    double currentWindSpeed = 0.0;

    // Climber data
    double currentAltitude = 0.0;
    double currentIncline = 0.0;
    double currentHeight = 0.0;
    double currentSpeed = 0.0;
    double currentAverageSpeed = 0.0;
};