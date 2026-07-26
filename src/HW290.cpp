#include "HW290.h"

#include <math.h>

HW290::HW290() : _imuOk(false), _compassOk(false), _bmpOk(false) {}

bool HW290::begin(TwoWire& wire) {
    wire.begin();

    return initSensors(wire);
}

bool HW290::begin(int8_t sdaPin, int8_t sclPin, TwoWire& wire) {
#if defined(ESP32) || defined(ARDUINO_ARCH_ESP32) || defined(ESP8266) || defined(ARDUINO_ARCH_ESP8266)
    wire.begin(sdaPin, sclPin);
#else
    (void)sdaPin;
    (void)sclPin;
    wire.begin();
#endif

    return initSensors(wire);
}

bool HW290::initSensors(TwoWire& wire) {

    _imuOk = imu.begin(wire);
    if (_imuOk) {
        imu.enableBypass(true);
    }

    _compassOk = _imuOk && compass.begin(wire);
    _bmpOk = bmp.begin(wire);

    return _imuOk && _bmpOk;
}

bool HW290::read() {
    bool ok = true;

    if (_imuOk) {
        ok = imu.read() && ok;
    } else {
        ok = false;
    }

    if (_bmpOk) {
        ok = bmp.read() && ok;
    } else {
        ok = false;
    }

    if (_compassOk) {
        compass.read();
    }

    return ok;
}

bool HW290::readLegacy() {
    bool ok = true;

    if (_imuOk) {
        ok = imu.read() && ok;
    } else {
        ok = false;
    }

    if (_bmpOk) {
        ok = bmp.read() && ok;
    } else {
        ok = false;
    }

    if (_compassOk) {
        compass.readLegacy();
    }

    return ok;
}

float HW290::accelX() const { return imu.accelX(); }
float HW290::accelY() const { return imu.accelY(); }
float HW290::accelZ() const { return imu.accelZ(); }

float HW290::gyroX() const { return imu.gyroX(); }
float HW290::gyroY() const { return imu.gyroY(); }
float HW290::gyroZ() const { return imu.gyroZ(); }

float HW290::magX() const { return compass.magX(); }
float HW290::magY() const { return compass.magY(); }
float HW290::magZ() const { return compass.magZ(); }

float HW290::pressure() const { return bmp.pressure(); }
float HW290::altitude(float seaLevelPressure) const { return bmp.altitude(seaLevelPressure); }
float HW290::temperature() const { return bmp.temperature(); }

bool HW290::hasCompass() const { return _compassOk; }

bool HW290::calibrate() { return true; }
bool HW290::saveCalibration() { return false; }
bool HW290::loadCalibration() { return false; }

float HW290::roll() const {
    return atan2(accelY(), accelZ()) * (180.0f / PI);
}

float HW290::pitch() const {
    const float ax = accelX();
    const float ay = accelY();
    const float az = accelZ();
    return atan2(-ax, sqrt(ay * ay + az * az)) * (180.0f / PI);
}

float HW290::yaw() const {
    if (!_compassOk) {
        return NAN;
    }
    return atan2(magY(), magX()) * (180.0f / PI);
}

String HW290::toJSON() const {
    String json = "{";
    json += "\"accel\":{";
    json += "\"x\":" + String(accelX(), 4) + ",";
    json += "\"y\":" + String(accelY(), 4) + ",";
    json += "\"z\":" + String(accelZ(), 4) + "},";
    json += "\"gyro\":{";
    json += "\"x\":" + String(gyroX(), 4) + ",";
    json += "\"y\":" + String(gyroY(), 4) + ",";
    json += "\"z\":" + String(gyroZ(), 4) + "},";
    json += "\"mag\":{";
    json += "\"x\":" + String(magX(), 4) + ",";
    json += "\"y\":" + String(magY(), 4) + ",";
    json += "\"z\":" + String(magZ(), 4) + "},";
    json += "\"pressure\":" + String(pressure(), 2) + ",";
    json += "\"altitude\":" + String(altitude(), 2) + ",";
    json += "\"temperature\":" + String(temperature(), 2);
    json += "}";
    return json;
}
