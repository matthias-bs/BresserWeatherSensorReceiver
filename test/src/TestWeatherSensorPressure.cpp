// History:
// 20261227 Added tests for 9-in-1 sensor support with barometric pressure

#include "CppUTest/TestHarness.h"
#include "WeatherSensorPressure.h"

TEST_GROUP(TestWeatherSensorPressure)
{
};

TEST(TestWeatherSensorPressure, Test_CapturedPressureFrames)
{
    float pressure_hpa = 0.0f;

    CHECK_TRUE(WeatherSensorReceiver::detail::decodeBresserPressureHpa(0x10, 0x26, 0x20, pressure_hpa));
    DOUBLES_EQUAL(1026.2, pressure_hpa, 0.001);

    CHECK_TRUE(WeatherSensorReceiver::detail::decodeBresserPressureHpa(0x10, 0x22, 0x90, pressure_hpa));
    DOUBLES_EQUAL(1022.9, pressure_hpa, 0.001);
}

TEST(TestWeatherSensorPressure, Test_InvalidPressureDoesNotOverwriteOutput)
{
    float pressure_hpa = 1013.25f;

    CHECK_FALSE(WeatherSensorReceiver::detail::decodeBresserPressureHpa(0x10, 0x2a, 0x20, pressure_hpa));
    DOUBLES_EQUAL(1013.25, pressure_hpa, 0.001);

    CHECK_FALSE(WeatherSensorReceiver::detail::decodeBresserPressureHpa(0x00, 0x01, 0x00, pressure_hpa));
    DOUBLES_EQUAL(1013.25, pressure_hpa, 0.001);
}

TEST(TestWeatherSensorPressure, Test_OnlyUpdatesKnownWeather8SensorPressure)
{
    bool pressure_ok = false;
    bool complete = true;
    float pressure_hpa = 0.0f;
    float temperature_c = 9.6f;

    CHECK_FALSE(WeatherSensorReceiver::detail::updateBresserPressure(
        false, 0x10, 0x26, 0x20, pressure_ok, pressure_hpa));
    CHECK_FALSE(pressure_ok);
    DOUBLES_EQUAL(0.0, pressure_hpa, 0.001);

    CHECK_TRUE(WeatherSensorReceiver::detail::updateBresserPressure(
        true, 0x10, 0x26, 0x20, pressure_ok, pressure_hpa));
    CHECK_TRUE(pressure_ok);
    DOUBLES_EQUAL(1026.2, pressure_hpa, 0.001);
    CHECK_TRUE(complete);
    DOUBLES_EQUAL(9.6, temperature_c, 0.001);
}
