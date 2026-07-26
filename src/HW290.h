#ifndef HW290_H
#define HW290_H

#include <Arduino.h>
#include <Wire.h>

#include "sensors/BMP180.h"
#include "sensors/HP5883.h"
#include "sensors/MPU6050.h"

class HW290 {
public:
    HW290();

    // Uses board-core default I2C pins on the selected bus.
    bool begin(TwoWire& wire = Wire);
    // Uses explicit SDA/SCL pins on the selected bus.
    bool begin(int8_t sdaPin, int8_t sclPin, TwoWire& wire = Wire);
    bool read();
    bool readLegacy();

    float accelX() const;
    float accelY() const;
    float accelZ() const;

    float gyroX() const;
    float gyroY() const;
    float gyroZ() const;

    float magX() const;
    float magY() const;
    float magZ() const;

    float pressure() const;
    float altitude(float seaLevelPressure = 101325.0f) const;
    float temperature() const;

    bool hasCompass() const;

    bool calibrate();
    bool saveCalibration();
    bool loadCalibration();

    float roll() const;
    float pitch() const;
    float yaw() const;

    String toJSON() const;

private:
    bool initSensors(TwoWire& wire);

    MPU6050 imu;
    HP5883 compass;
    BMP180 bmp;

    bool _imuOk;
    bool _compassOk;
    bool _bmpOk;
};

#endif
