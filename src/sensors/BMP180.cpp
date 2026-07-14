#include "BMP180.h"

#include <math.h>

namespace {

constexpr uint8_t BMP180_ADDRESS = 0x77;
constexpr uint8_t REG_CHIP_ID = 0xD0;
constexpr uint8_t REG_CONTROL = 0xF4;
constexpr uint8_t REG_OUT_MSB = 0xF6;
constexpr uint8_t CHIP_ID = 0x55;
constexpr uint8_t OSS = 0;

}  // namespace

BMP180::BMP180()
    : I2CDevice(BMP180_ADDRESS),
      _ac1(0), _ac2(0), _ac3(0),
      _ac4(0), _ac5(0), _ac6(0),
      _b1(0), _b2(0), _mb(0), _mc(0), _md(0),
      _temperatureC(NAN), _pressurePa(NAN) {}

bool BMP180::begin(TwoWire& wire) {
    I2CDevice::begin(wire);
    if (read8(REG_CHIP_ID) != CHIP_ID) {
        return false;
    }
    return readCalibration();
}

bool BMP180::read() {
    const int32_t ut = readRawTemperature();
    const int32_t up = readRawPressure();
    if (ut <= 0 || up <= 0) {
        return false;
    }

    const int32_t x1 = ((ut - static_cast<int32_t>(_ac6)) * static_cast<int32_t>(_ac5)) >> 15;
    const int32_t x2 = (static_cast<int32_t>(_mc) << 11) / (x1 + static_cast<int32_t>(_md));
    const int32_t b5 = x1 + x2;
    const int32_t temp = (b5 + 8) >> 4;

    const int32_t b6 = b5 - 4000;
    const int32_t x1p = (static_cast<int32_t>(_b2) * ((b6 * b6) >> 12)) >> 11;
    const int32_t x2p = (static_cast<int32_t>(_ac2) * b6) >> 11;
    const int32_t x3 = x1p + x2p;
    const int32_t b3 = (((static_cast<int32_t>(_ac1) * 4 + x3) << OSS) + 2) >> 2;

    const int32_t x1s = (static_cast<int32_t>(_ac3) * b6) >> 13;
    const int32_t x2s = (static_cast<int32_t>(_b1) * ((b6 * b6) >> 12)) >> 16;
    const int32_t x3s = ((x1s + x2s) + 2) >> 2;
    const uint32_t b4 = (static_cast<uint32_t>(_ac4) * static_cast<uint32_t>(x3s + 32768)) >> 15;
    const uint32_t b7 = (static_cast<uint32_t>(up) - static_cast<uint32_t>(b3)) * (50000 >> OSS);

    int32_t p;
    if (b7 < 0x80000000UL) {
        p = static_cast<int32_t>((b7 << 1) / b4);
    } else {
        p = static_cast<int32_t>((b7 / b4) << 1);
    }

    const int32_t x1f = (p >> 8) * (p >> 8);
    const int32_t x1f2 = (x1f * 3038) >> 16;
    const int32_t x2f = (-7357 * p) >> 16;
    p = p + ((x1f2 + x2f + 3791) >> 4);

    _temperatureC = temp / 10.0f;
    _pressurePa = static_cast<float>(p);
    return true;
}

float BMP180::temperature() const {
    return _temperatureC;
}

float BMP180::pressure() const {
    return _pressurePa;
}

float BMP180::altitude(float seaLevelPressure) const {
    if (isnan(_pressurePa) || _pressurePa <= 0.0f) {
        return NAN;
    }
    return 44330.0f * (1.0f - pow(_pressurePa / seaLevelPressure, 0.1903f));
}

bool BMP180::readCalibration() {
    _ac1 = static_cast<int16_t>(read16(0xAA));
    _ac2 = static_cast<int16_t>(read16(0xAC));
    _ac3 = static_cast<int16_t>(read16(0xAE));
    _ac4 = read16(0xB0);
    _ac5 = read16(0xB2);
    _ac6 = read16(0xB4);
    _b1 = static_cast<int16_t>(read16(0xB6));
    _b2 = static_cast<int16_t>(read16(0xB8));
    _mb = static_cast<int16_t>(read16(0xBA));
    _mc = static_cast<int16_t>(read16(0xBC));
    _md = static_cast<int16_t>(read16(0xBE));

    return _ac4 != 0 && _ac5 != 0;
}

int32_t BMP180::readRawTemperature() {
    if (!write8(REG_CONTROL, 0x2E)) {
        return -1;
    }
    delay(5);
    return static_cast<int32_t>(read16(REG_OUT_MSB));
}

int32_t BMP180::readRawPressure() {
    if (!write8(REG_CONTROL, static_cast<uint8_t>(0x34 + (OSS << 6)))) {
        return -1;
    }
    delay(8);

    uint8_t data[3] = {0};
    if (!readBytes(REG_OUT_MSB, data, 3)) {
        return -1;
    }

    const int32_t up = ((static_cast<int32_t>(data[0]) << 16) |
                        (static_cast<int32_t>(data[1]) << 8) |
                        static_cast<int32_t>(data[2])) >> (8 - OSS);
    return up;
}
