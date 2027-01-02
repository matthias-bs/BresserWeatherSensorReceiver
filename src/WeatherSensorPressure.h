#ifndef WeatherSensorPressure_h
#define WeatherSensorPressure_h

// History:
// 20261227 Added 9-in-1 sensor support with barometric pressure

#include <stdint.h>

namespace WeatherSensorReceiver {
namespace detail {

inline bool decodeBresserPressureHpa(uint8_t byte0, uint8_t byte1, uint8_t byte2, float &pressure_hpa)
{
    // The type-0 frame stores six BCD digits in hundredths of hPa.
    const uint8_t bytes[] = {byte0, byte1, byte2};
    uint32_t pressure_raw = 0;

    for (uint8_t byte : bytes)
    {
        const uint8_t high_digit = byte >> 4;
        const uint8_t low_digit = byte & 0x0f;
        if ((high_digit > 9) || (low_digit > 9))
        {
            return false;
        }

        pressure_raw = pressure_raw * 100 + high_digit * 10 + low_digit;
    }

    const float decoded_pressure_hpa = pressure_raw * 0.01f;
    if ((decoded_pressure_hpa < 300.0f) || (decoded_pressure_hpa > 1200.0f))
    {
        return false;
    }

    pressure_hpa = decoded_pressure_hpa;
    return true;
}

inline bool updateBresserPressure(bool known_weather8_sensor,
                                  uint8_t byte0,
                                  uint8_t byte1,
                                  uint8_t byte2,
                                  bool &pressure_ok,
                                  float &pressure_hpa)
{
    if (!known_weather8_sensor)
    {
        return false;
    }

    float decoded_pressure_hpa;
    if (!decodeBresserPressureHpa(byte0, byte1, byte2, decoded_pressure_hpa))
    {
        return false;
    }

    pressure_hpa = decoded_pressure_hpa;
    pressure_ok = true;
    return true;
}

} // namespace detail
} // namespace WeatherSensorReceiver

#endif
