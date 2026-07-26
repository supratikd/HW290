#include "HP5883.h"

namespace {

constexpr uint8_t HP5883_ADDRESS = 0x2C;
constexpr uint8_t REG_CHIP_ID = 0x00;
constexpr uint8_t CHIP_ID = 0x80;

constexpr uint8_t REG_LEGACY_DATA_X_L = 0x00;
constexpr uint8_t REG_LEGACY_CONTROL = 0x09;
constexpr uint8_t REG_LEGACY_SET_RESET = 0x0A;

constexpr uint8_t REG_CLEAN_STATUS = 0x09;
constexpr uint8_t REG_CLEAN_CONTROL = 0x0A;
constexpr uint8_t REG_CLEAN_SOFT_RESET = 0x0B;
constexpr uint8_t REG_CLEAN_DATA_X_L = 0x01;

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

    if (!configureContinuousModeClean()) {
        return false;
    }

    return true;
}

bool HP5883::read() {
    if (!_detected) {
        return false;
    }

    const uint8_t status = read8(REG_CLEAN_STATUS);
    if ((status & 0x01u) == 0) {
        // Data-ready bit not set yet. Keep last sample and treat as non-fatal.
        return true;
    }

    if (!readCleanFrame()) {
        ++_readFailCount;

        // Clean mode uses the reset + control sequence that some variants prefer.
        if (_readFailCount >= 2 && configureContinuousModeClean() && readCleanFrame()) {
            _readFailCount = 0;
        } else {
            return false;
        }
    } else {
        _readFailCount = 0;
    }
    return true;
}

bool HP5883::readLegacy() {
    if (!_detected) {
        return false;
    }

    if (!readLegacyFrame()) {
        ++_readFailCount;

        // Some clones intermittently drop out of continuous mode.
        if (_readFailCount >= 2 && configureContinuousModeLegacy() && readLegacyFrame()) {
            _readFailCount = 0;
        } else {
            return false;
        }
    } else {
        _readFailCount = 0;
    }

    return true;
}

bool HP5883::readLegacyFrame() {
    uint8_t data[6] = {0};
    if (!readBytes(REG_LEGACY_DATA_X_L, data, sizeof(data))) {
        return false;
    }

    const int16_t x = toInt16LE(data[0], data[1]);
    const int16_t y = toInt16LE(data[2], data[3]);
    const int16_t z = toInt16LE(data[4], data[5]);

    _mx = static_cast<float>(x);
    _my = static_cast<float>(y);
    _mz = static_cast<float>(z);
    return true;
}

bool HP5883::readCleanFrame() {
    uint8_t data[6] = {0};
    if (!readBytes(REG_CLEAN_DATA_X_L, data, sizeof(data))) {
        return false;
    }

    const int16_t x = toInt16LE(data[0], data[1]);
    const int16_t y = toInt16LE(data[2], data[3]);
    const int16_t z = toInt16LE(data[4], data[5]);

    _mx = static_cast<float>(x);
    _my = static_cast<float>(y);
    _mz = static_cast<float>(z);
    return true;
}

bool HP5883::configureContinuousModeLegacy() {
    // QMC/HP5883-style init used on common HW290 boards.
    if (!write8(REG_LEGACY_SET_RESET, 0x01)) {
        return false;
    }
    delay(5);

    // OSR=512, RNG=8G, ODR=200Hz, MODE=continuous.
    if (!write8(REG_LEGACY_CONTROL, 0x1D)) {
        return false;
    }
    delay(10);
    return true;
}

bool HP5883::configureContinuousModeClean() {
    if (!write8(REG_CLEAN_SOFT_RESET, 0x01)) {
        return false;
    }
    delay(20);

    if (!write8(REG_CLEAN_CONTROL, 0xCD)) {
        return false;
    }
    delay(20);
    return true;
}

bool HP5883::detected() const {
    return _detected;
}

float HP5883::magX() const { return _mx; }
float HP5883::magY() const { return _my; }
float HP5883::magZ() const { return _mz; }
