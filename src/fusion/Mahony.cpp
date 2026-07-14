#include "Mahony.h"

Mahony::Mahony() : _roll(0.0f), _pitch(0.0f), _yaw(0.0f) {}

void Mahony::begin(float sampleFrequencyHz) {
    (void)sampleFrequencyHz;
}

void Mahony::update(float gx, float gy, float gz,
                    float ax, float ay, float az,
                    float mx, float my, float mz) {
    (void)gx; (void)gy; (void)gz;
    (void)ax; (void)ay; (void)az;
    (void)mx; (void)my; (void)mz;
}

float Mahony::roll() const { return _roll; }
float Mahony::pitch() const { return _pitch; }
float Mahony::yaw() const { return _yaw; }
