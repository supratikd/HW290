#include "Madgwick.h"

#include <math.h>

namespace {

constexpr float DEG_TO_RAD_F = 0.017453292519943295769236907684886f;
constexpr float RAD_TO_DEG_F = 57.295779513082320876798154814105f;

}  // namespace

Madgwick::Madgwick()
    : _beta(0.1f),
      _invSamplePeriod(1.0f / 100.0f),
      _lastUpdateMicros(0),
      _q0(1.0f),
      _q1(0.0f),
      _q2(0.0f),
      _q3(0.0f),
      _roll(0.0f),
      _pitch(0.0f),
      _yaw(0.0f) {}

void Madgwick::begin(float sampleFrequencyHz) {
    if (sampleFrequencyHz > 0.0f) {
        _invSamplePeriod = 1.0f / sampleFrequencyHz;
    }

    _q0 = 1.0f;
    _q1 = 0.0f;
    _q2 = 0.0f;
    _q3 = 0.0f;

    _roll = 0.0f;
    _pitch = 0.0f;
    _yaw = 0.0f;

    _lastUpdateMicros = micros();
}

void Madgwick::update(float gx, float gy, float gz,
                      float ax, float ay, float az,
                      float mx, float my, float mz) {
    uint32_t now = micros();
    float dt = _invSamplePeriod;
    if (_lastUpdateMicros != 0) {
        const uint32_t delta = now - _lastUpdateMicros;
        if (delta > 0) {
            dt = static_cast<float>(delta) * 1.0e-6f;
        }
    }
    _lastUpdateMicros = now;

    gx *= DEG_TO_RAD_F;
    gy *= DEG_TO_RAD_F;
    gz *= DEG_TO_RAD_F;

    float qDot1 = 0.5f * (-_q1 * gx - _q2 * gy - _q3 * gz);
    float qDot2 = 0.5f * (_q0 * gx + _q2 * gz - _q3 * gy);
    float qDot3 = 0.5f * (_q0 * gy - _q1 * gz + _q3 * gx);
    float qDot4 = 0.5f * (_q0 * gz + _q1 * gy - _q2 * gx);

    const bool hasAccel = !((ax == 0.0f) && (ay == 0.0f) && (az == 0.0f));
    const bool hasMag = !((mx == 0.0f) && (my == 0.0f) && (mz == 0.0f));

    if (hasAccel) {
        const float recipNormA = invSqrt(ax * ax + ay * ay + az * az);
        if (recipNormA > 0.0f) {
            ax *= recipNormA;
            ay *= recipNormA;
            az *= recipNormA;

            if (hasMag) {
                const float recipNormM = invSqrt(mx * mx + my * my + mz * mz);
                if (recipNormM > 0.0f) {
                    mx *= recipNormM;
                    my *= recipNormM;
                    mz *= recipNormM;

                    const float q0q0 = _q0 * _q0;
                    const float q0q1 = _q0 * _q1;
                    const float q0q2 = _q0 * _q2;
                    const float q0q3 = _q0 * _q3;
                    const float q1q1 = _q1 * _q1;
                    const float q1q2 = _q1 * _q2;
                    const float q1q3 = _q1 * _q3;
                    const float q2q2 = _q2 * _q2;
                    const float q2q3 = _q2 * _q3;
                    const float q3q3 = _q3 * _q3;

                    const float hx = 2.0f * mx * (0.5f - q2q2 - q3q3) +
                                     2.0f * my * (q1q2 - q0q3) +
                                     2.0f * mz * (q1q3 + q0q2);
                    const float hy = 2.0f * mx * (q1q2 + q0q3) +
                                     2.0f * my * (0.5f - q1q1 - q3q3) +
                                     2.0f * mz * (q2q3 - q0q1);
                    const float twoBx = sqrtf(hx * hx + hy * hy);
                    const float twoBz = 2.0f * mx * (q1q3 - q0q2) +
                                        2.0f * my * (q2q3 + q0q1) +
                                        2.0f * mz * (0.5f - q1q1 - q2q2);
                    const float fourBx = 2.0f * twoBx;
                    const float fourBz = 2.0f * twoBz;

                    float s0 = -2.0f * _q2 * (2.0f * q1q3 - 2.0f * q0q2 - ax) +
                               2.0f * _q1 * (2.0f * q0q1 + 2.0f * q2q3 - ay) -
                               twoBz * _q2 * (twoBx * (0.5f - q2q2 - q3q3) + twoBz * (q1q3 - q0q2) - mx) +
                               (-twoBx * _q3 + twoBz * _q1) *
                                   (twoBx * (q1q2 - q0q3) + twoBz * (q0q1 + q2q3) - my) +
                               twoBx * _q2 *
                                   (twoBx * (q0q2 + q1q3) + twoBz * (0.5f - q1q1 - q2q2) - mz);

                    float s1 = 2.0f * _q3 * (2.0f * q1q3 - 2.0f * q0q2 - ax) +
                               2.0f * _q0 * (2.0f * q0q1 + 2.0f * q2q3 - ay) -
                               4.0f * _q1 * (1.0f - 2.0f * q1q1 - 2.0f * q2q2 - az) +
                               twoBz * _q3 * (twoBx * (0.5f - q2q2 - q3q3) + twoBz * (q1q3 - q0q2) - mx) +
                               (twoBx * _q2 + twoBz * _q0) *
                                   (twoBx * (q1q2 - q0q3) + twoBz * (q0q1 + q2q3) - my) +
                               (twoBx * _q3 - fourBz * _q1) *
                                   (twoBx * (q0q2 + q1q3) + twoBz * (0.5f - q1q1 - q2q2) - mz);

                    float s2 = -2.0f * _q0 * (2.0f * q1q3 - 2.0f * q0q2 - ax) +
                               2.0f * _q3 * (2.0f * q0q1 + 2.0f * q2q3 - ay) -
                               4.0f * _q2 * (1.0f - 2.0f * q1q1 - 2.0f * q2q2 - az) +
                               (-fourBx * _q2 - twoBz * _q0) *
                                   (twoBx * (0.5f - q2q2 - q3q3) + twoBz * (q1q3 - q0q2) - mx) +
                               (twoBx * _q1 + twoBz * _q3) *
                                   (twoBx * (q1q2 - q0q3) + twoBz * (q0q1 + q2q3) - my) +
                               (twoBx * _q0 - fourBz * _q2) *
                                   (twoBx * (q0q2 + q1q3) + twoBz * (0.5f - q1q1 - q2q2) - mz);

                    float s3 = 2.0f * _q1 * (2.0f * q1q3 - 2.0f * q0q2 - ax) +
                               2.0f * _q2 * (2.0f * q0q1 + 2.0f * q2q3 - ay) +
                               (-fourBx * _q3 + twoBz * _q1) *
                                   (twoBx * (0.5f - q2q2 - q3q3) + twoBz * (q1q3 - q0q2) - mx) +
                               (-twoBx * _q0 + twoBz * _q2) *
                                   (twoBx * (q1q2 - q0q3) + twoBz * (q0q1 + q2q3) - my) +
                               twoBx * _q1 *
                                   (twoBx * (q0q2 + q1q3) + twoBz * (0.5f - q1q1 - q2q2) - mz);

                    const float recipNormS = invSqrt(s0 * s0 + s1 * s1 + s2 * s2 + s3 * s3);
                    if (recipNormS > 0.0f) {
                        s0 *= recipNormS;
                        s1 *= recipNormS;
                        s2 *= recipNormS;
                        s3 *= recipNormS;

                        qDot1 -= _beta * s0;
                        qDot2 -= _beta * s1;
                        qDot3 -= _beta * s2;
                        qDot4 -= _beta * s3;
                    }
                }
            } else {
                const float q0q0 = _q0 * _q0;
                const float q1q1 = _q1 * _q1;
                const float q2q2 = _q2 * _q2;
                const float q3q3 = _q3 * _q3;

                float s0 = 4.0f * _q0 * q2q2 + 2.0f * _q2 * ax +
                           4.0f * _q0 * q1q1 - 2.0f * _q1 * ay;
                float s1 = 4.0f * _q1 * q3q3 - 2.0f * _q3 * ax +
                           4.0f * q0q0 * _q1 - 2.0f * _q0 * ay -
                           4.0f * _q1 + 8.0f * _q1 * q1q1 + 8.0f * _q1 * q2q2 + 4.0f * _q1 * az;
                float s2 = 4.0f * q0q0 * _q2 + 2.0f * _q0 * ax +
                           4.0f * _q2 * q3q3 - 2.0f * _q3 * ay -
                           4.0f * _q2 + 8.0f * _q2 * q1q1 + 8.0f * _q2 * q2q2 + 4.0f * _q2 * az;
                float s3 = 4.0f * q1q1 * _q3 - 2.0f * _q1 * ax +
                           4.0f * q2q2 * _q3 - 2.0f * _q2 * ay;

                const float recipNormS = invSqrt(s0 * s0 + s1 * s1 + s2 * s2 + s3 * s3);
                if (recipNormS > 0.0f) {
                    s0 *= recipNormS;
                    s1 *= recipNormS;
                    s2 *= recipNormS;
                    s3 *= recipNormS;

                    qDot1 -= _beta * s0;
                    qDot2 -= _beta * s1;
                    qDot3 -= _beta * s2;
                    qDot4 -= _beta * s3;
                }
            }
        }
    }

    _q0 += qDot1 * dt;
    _q1 += qDot2 * dt;
    _q2 += qDot3 * dt;
    _q3 += qDot4 * dt;

    const float recipNormQ = invSqrt(_q0 * _q0 + _q1 * _q1 + _q2 * _q2 + _q3 * _q3);
    if (recipNormQ > 0.0f) {
        _q0 *= recipNormQ;
        _q1 *= recipNormQ;
        _q2 *= recipNormQ;
        _q3 *= recipNormQ;
    }

    updateAngles();
}

float Madgwick::roll() const { return _roll; }
float Madgwick::pitch() const { return _pitch; }
float Madgwick::yaw() const { return _yaw; }

float Madgwick::invSqrt(float x) {
    if (x <= 0.0f) {
        return 0.0f;
    }
    return 1.0f / sqrtf(x);
}

void Madgwick::updateAngles() {
    _roll = atan2f(2.0f * (_q0 * _q1 + _q2 * _q3),
                   1.0f - 2.0f * (_q1 * _q1 + _q2 * _q2)) * RAD_TO_DEG_F;

    float pitchArg = 2.0f * (_q0 * _q2 - _q3 * _q1);
    if (pitchArg > 1.0f) {
        pitchArg = 1.0f;
    } else if (pitchArg < -1.0f) {
        pitchArg = -1.0f;
    }
    _pitch = asinf(pitchArg) * RAD_TO_DEG_F;

    _yaw = atan2f(2.0f * (_q0 * _q3 + _q1 * _q2),
                  1.0f - 2.0f * (_q2 * _q2 + _q3 * _q3)) * RAD_TO_DEG_F;
}
