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
    bool readLegacy();

    bool detected() const;

    float magX() const;
    float magY() const;
    float magZ() const;

private:
    bool configureContinuousModeLegacy();
    bool configureContinuousModeClean();
    bool readLegacyFrame();
    bool readCleanFrame();

    bool _detected;
    uint8_t _readFailCount;

    float _mx;
    float _my;
    float _mz;
};

#endif
