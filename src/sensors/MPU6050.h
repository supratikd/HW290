#ifndef HW290_SENSORS_MPU6050_H
#define HW290_SENSORS_MPU6050_H

#include <Arduino.h>
#include <Wire.h>

#include "../core/I2CDevice.h"

class MPU6050 : public I2CDevice {
public:
    MPU6050();

    bool begin(TwoWire& wire);
    bool read();
    bool enableBypass(bool enable = true);

    float accelX() const;
    float accelY() const;
    float accelZ() const;

    float gyroX() const;
    float gyroY() const;
    float gyroZ() const;

private:
    float _ax;
    float _ay;
    float _az;
    float _gx;
    float _gy;
    float _gz;
};

#endif
