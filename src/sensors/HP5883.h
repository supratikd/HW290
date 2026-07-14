#ifndef HW290_SENSORS_HP5883_H
#define HW290_SENSORS_HP5883_H

#include <Arduino.h>
#include <Wire.h>

#include "../core/I2CDevice.h"

class HP5883 : public I2CDevice {
public:
    HP5883();

    bool begin(TwoWire& wire);
    bool read();

    bool detected() const;

    float magX() const;
    float magY() const;
    float magZ() const;

private:
    bool _detected;
    float _mx;
    float _my;
    float _mz;
};

#endif
