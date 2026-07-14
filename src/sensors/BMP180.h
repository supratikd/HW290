#ifndef HW290_SENSORS_BMP180_H
#define HW290_SENSORS_BMP180_H

#include <Arduino.h>
#include <Wire.h>

#include "../core/I2CDevice.h"

class BMP180 : public I2CDevice {
public:
    BMP180();

    bool begin(TwoWire& wire);
    bool read();

    float temperature() const;
    float pressure() const;
    float altitude(float seaLevelPressure = 101325.0f) const;

private:
    bool readCalibration();
    int32_t readRawTemperature();
    int32_t readRawPressure();

    int16_t _ac1;
    int16_t _ac2;
    int16_t _ac3;
    uint16_t _ac4;
    uint16_t _ac5;
    uint16_t _ac6;
    int16_t _b1;
    int16_t _b2;
    int16_t _mb;
    int16_t _mc;
    int16_t _md;

    float _temperatureC;
    float _pressurePa;
};

#endif
