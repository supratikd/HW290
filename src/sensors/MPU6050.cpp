#include "MPU6050.h"

namespace {

constexpr uint8_t MPU6050_ADDRESS = 0x68;
constexpr uint8_t REG_WHO_AM_I = 0x75;
constexpr uint8_t REG_PWR_MGMT_1 = 0x6B;
constexpr uint8_t REG_INT_PIN_CFG = 0x37;
constexpr uint8_t REG_ACCEL_XOUT_H = 0x3B;

constexpr float ACCEL_SCALE_LSB_PER_G = 16384.0f;
constexpr float GYRO_SCALE_LSB_PER_DPS = 131.0f;

}  // namespace

MPU6050::MPU6050()
    : I2CDevice(MPU6050_ADDRESS),
      _ax(0.0f), _ay(0.0f), _az(0.0f),
      _gx(0.0f), _gy(0.0f), _gz(0.0f) {}

bool MPU6050::begin(TwoWire& wire) {
    I2CDevice::begin(wire);

    const uint8_t whoAmI = read8(REG_WHO_AM_I);
    if (whoAmI != 0x68 && whoAmI != 0x69) {
        return false;
    }

    if (!write8(REG_PWR_MGMT_1, 0x00)) {
        return false;
    }

    delay(10);
    return true;
}

bool MPU6050::read() {
    uint8_t buffer[14] = {0};
    if (!readBytes(REG_ACCEL_XOUT_H, buffer, sizeof(buffer))) {
        return false;
    }

    const int16_t axRaw = static_cast<int16_t>((static_cast<int16_t>(buffer[0]) << 8) | buffer[1]);
    const int16_t ayRaw = static_cast<int16_t>((static_cast<int16_t>(buffer[2]) << 8) | buffer[3]);
    const int16_t azRaw = static_cast<int16_t>((static_cast<int16_t>(buffer[4]) << 8) | buffer[5]);

    const int16_t gxRaw = static_cast<int16_t>((static_cast<int16_t>(buffer[8]) << 8) | buffer[9]);
    const int16_t gyRaw = static_cast<int16_t>((static_cast<int16_t>(buffer[10]) << 8) | buffer[11]);
    const int16_t gzRaw = static_cast<int16_t>((static_cast<int16_t>(buffer[12]) << 8) | buffer[13]);

    _ax = static_cast<float>(axRaw) / ACCEL_SCALE_LSB_PER_G;
    _ay = static_cast<float>(ayRaw) / ACCEL_SCALE_LSB_PER_G;
    _az = static_cast<float>(azRaw) / ACCEL_SCALE_LSB_PER_G;

    _gx = static_cast<float>(gxRaw) / GYRO_SCALE_LSB_PER_DPS;
    _gy = static_cast<float>(gyRaw) / GYRO_SCALE_LSB_PER_DPS;
    _gz = static_cast<float>(gzRaw) / GYRO_SCALE_LSB_PER_DPS;

    return true;
}

bool MPU6050::enableBypass(bool enable) {
    return write8(REG_INT_PIN_CFG, enable ? 0x02 : 0x00);
}

float MPU6050::accelX() const { return _ax; }
float MPU6050::accelY() const { return _ay; }
float MPU6050::accelZ() const { return _az; }

float MPU6050::gyroX() const { return _gx; }
float MPU6050::gyroY() const { return _gy; }
float MPU6050::gyroZ() const { return _gz; }
