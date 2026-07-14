#include "Madgwick.h"

Madgwick::Madgwick() : _roll(0.0f), _pitch(0.0f), _yaw(0.0f) {}

void Madgwick::begin(float sampleFrequencyHz) {
    (void)sampleFrequencyHz;
}

void Madgwick::update(float gx, float gy, float gz,
                      float ax, float ay, float az,
                      float mx, float my, float mz) {
    (void)gx; (void)gy; (void)gz;
    (void)ax; (void)ay; (void)az;
    (void)mx; (void)my; (void)mz;
}

float Madgwick::roll() const { return _roll; }
float Madgwick::pitch() const { return _pitch; }
float Madgwick::yaw() const { return _yaw; }
