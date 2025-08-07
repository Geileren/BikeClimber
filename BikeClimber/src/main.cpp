
#include <Arduino.h>
#include "Display70x42.hpp"
#include <Wire.h>

#define SDA_PIN 5
#define SCL_PIN 6

#define BAUD_RATE 9600

Display70x42 display;

void setup()
{
  Wire.begin(SDA_PIN, SCL_PIN);
  Serial.begin(BAUD_RATE);
  display.begin();

  display.setWeatherCondition(CLOUDY);
  display.setAltitude(231);
  display.setIncline(55.5);
  display.setHeight(1276);
  display.setTemperature(22.8);
  display.setHumidity(45.8);
  display.setConnectionStatus(true);
}

void loop()
{
  display.update();
  Serial.println("Hello, Display70x42!");
  delay(300);
}
