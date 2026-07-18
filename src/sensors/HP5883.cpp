#include "HP5883.h"

namespace {

constexpr uint8_t HP5883_ADDRESS = 0x2C;
constexpr uint8_t REG_CHIP_ID = 0x00;
constexpr uint8_t CHIP_ID = 0x80;
constexpr uint8_t REG_DATA_X_L = 0x00;
constexpr uint8_t REG_CONTROL = 0x09;
constexpr uint8_t REG_SET_RESET = 0x0A;

inline int16_t toInt16LE(uint8_t low, uint8_t high) {
    return static_cast<int16_t>((static_cast<uint16_t>(high) << 8) | low);
}

}  // namespace

HP5883::HP5883()
        : I2CDevice(HP5883_ADDRESS),
            _detected(false),
            _readFailCount(0),
            _mx(0.0f),
            _my(0.0f),
            _mz(0.0f) {}

bool HP5883::begin(TwoWire& wire) {
    I2CDevice::begin(wire);
    _detected = (read8(REG_CHIP_ID) == CHIP_ID);
    if (!_detected) {
        return false;
    }

    if (!configureContinuousMode()) {
        return false;
    }

    return true;
}

bool HP5883::read() {
    if (!_detected) {
        return false;
    }

    uint8_t data[6] = {0};
    if (!readBytes(REG_DATA_X_L, data, sizeof(data))) {
        ++_readFailCount;

        // Some clones intermittently drop out of continuous mode.
        // Re-arm and retry once, but keep returning raw counts.
        if (_readFailCount >= 2 && configureContinuousMode() && readBytes(REG_DATA_X_L, data, sizeof(data))) {
            _readFailCount = 0;
        } else {
            return false;
        }
    } else {
        _readFailCount = 0;
    }

    const int16_t x = toInt16LE(data[0], data[1]);
    const int16_t y = toInt16LE(data[2], data[3]);
    const int16_t z = toInt16LE(data[4], data[5]);

    // Keep raw counts for now until scale is confirmed on this variant.
    _mx = static_cast<float>(x);
    _my = static_cast<float>(y);
    _mz = static_cast<float>(z);
    return true;
}

bool HP5883::configureContinuousMode() {
    // QMC/HP5883-style init used on common HW290 boards.
    if (!write8(REG_SET_RESET, 0x01)) {
        return false;
    }
    delay(5);

    // OSR=512, RNG=8G, ODR=200Hz, MODE=continuous.
    if (!write8(REG_CONTROL, 0x1D)) {
        return false;
    }
    delay(10);
    return true;
}

bool HP5883::detected() const {
    return _detected;
}

float HP5883::magX() const { return _mx; }
float HP5883::magY() const { return _my; }
float HP5883::magZ() const { return _mz; }
