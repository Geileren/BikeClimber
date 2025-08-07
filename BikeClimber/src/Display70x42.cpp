#include "Display70x42.hpp"

Display70x42::Display70x42() : u8g2(U8G2_R0, U8X8_PIN_NONE)
{
}

void Display70x42::setBatteryLevel(BatteryStatus level)
{
    switch (level)
    {
    case VERYLOWBATTERY:
        currentBatteryLevel = LOWBATTERY_ICON;
        break;
    case LOWBATTERY:
        currentBatteryLevel = LOWBATTERY_ICON;
        break;
    case MEDIUMBATTERY:
        currentBatteryLevel = MEDIUMBATTERY_ICON;
        break;
    case HIGHBATTERY:
        currentBatteryLevel = HIGHBATTERY_ICON;
        break;
    case FULLBATTERY:
        currentBatteryLevel = HIGHBATTERY_ICON;
    };
}

void Display70x42::setConnectionStatus(bool isConnected)
{
    if (isConnected)
    {
        connectionIcon = CONNECTED_ICON;
    }
    else
    {
        connectionIcon = DISCONNECTED_ICON;
    }
}

void Display70x42::setTime(time_t time)
{
    currentTime = time;
}
void Display70x42::setWeatherCondition(WeatherCondition condition)
{
    switch (condition)
    {
    case SUNNY:
        currentWeatherCondition = SUNNY_ICON;
        break;
    case CLOUDY:
        currentWeatherCondition = CLOUDY_ICON;
        break;
    case OVERCAST:
        currentWeatherCondition = OVERCAST_ICON;
        break;
    case RAINY:
        currentWeatherCondition = RAINY_ICON;
        break;
    case NIGHT:
        currentWeatherCondition = NIGHT_ICON;
        break;
    default:
        break; // No change if condition is unknown
    }
}

void Display70x42::setTemperature(double temperature)
{
    currentTemperature = temperature;
}

void Display70x42::setHumidity(double humidity)
{
    currentHumidity = humidity;
}

void Display70x42::setWindSpeed(double windSpeed)
{
    currentWindSpeed = windSpeed;
}

void Display70x42::setAltitude(int altitude)
{
    currentAltitude = altitude;
}

void Display70x42::setIncline(double incline)
{
    currentIncline = incline;
}

void Display70x42::setHeight(int height)
{
    // Assuming height is the same as altitude for simplicity
    currentHeight = height;
}

void Display70x42::setSpeed(double speed)
{
    currentSpeed = speed;
}

void Display70x42::setAverageSpeed(double avgSpeed)
{
    // Assuming average speed is the same as current speed for simplicity
    currentAverageSpeed = avgSpeed;
}

void Display70x42::update()
{
    Serial.println("Updating display...");

    u8g2.clearBuffer();
    setUpFrame();
    drawHeader();
    drawCenter();
    drawFooter();
    u8g2.sendBuffer();
}

void Display70x42::clear()
{
    u8g2.clearBuffer();
    u8g2.sendBuffer();
}

void Display70x42::setUpFrame()
{
    u8g2.setFont(u8g2_font_6x10_tf);
    u8g2.setFontRefHeightExtendedText();
    u8g2.setDrawColor(1);
    u8g2.setFontPosTop();
    u8g2.setFontDirection(0);
}

void Display70x42::drawHeader()
{

    // u8g2.setFont(TinyTextFont);
    u8g2.drawStr(0, 0, "10:32");

    u8g2.setFont(connectionIconFont);
    u8g2.drawGlyph(54, 0, connectionIcon);

    u8g2.setFont(batteryIconFont);
    u8g2.drawGlyph(62, 0, currentBatteryLevel);

    u8g2.drawHLine(0, 10, 72);
}

void Display70x42::drawCenter()
{

    String temperatureText = String(round(currentTemperature), 0) + "C";
    String humidityText = String(round(currentHumidity), 0) + "%";
    String inclineText = String(currentIncline, 1) + "%";

    u8g2.setFont(weatherIconFont);
    u8g2.drawGlyph(0, 14, currentWeatherCondition);

    u8g2.setFont(TinyTextFont);
    u8g2.drawStr(10, 14, temperatureText.c_str());
    u8g2.drawStr(10, 20, humidityText.c_str());

    int offset = 0;
    if (currentIncline < 10)
        offset = 8;

    u8g2.setFont(bigTextFont);
    u8g2.drawStr(32 + offset, 14, inclineText.c_str());
}

void Display70x42::drawFooter()
{
    String altitudeText = "A:" + String(currentAltitude, 0);
    String heightText = "H:" + String(currentHeight, 0);

    u8g2.drawHLine(0, 30, 72);

    u8g2.setFont(TinyTextFont);
    u8g2.drawStr(48, 33, altitudeText.c_str());
    u8g2.drawStr(0, 33, heightText.c_str());
}

void Display70x42::begin()
{
    // display driver U8g2 constructor for EastRising 0.42" OLED used on the esp32-C3
    // This display uses the SSD1306 controller, I2C interface, 72x40
    u8g2.begin();
}