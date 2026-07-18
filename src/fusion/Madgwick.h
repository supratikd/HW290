#ifndef HW290_FUSION_MADGWICK_H
#define HW290_FUSION_MADGWICK_H

#include <Arduino.h>

class Madgwick {
public:
    Madgwick();
    void begin(float sampleFrequencyHz = 100.0f);
    void update(float gx, float gy, float gz,
                float ax, float ay, float az,
                float mx, float my, float mz);

    float roll() const;
    float pitch() const;
    float yaw() const;

private:
    static float invSqrt(float x);
    void updateAngles();

    float _beta;
    float _invSamplePeriod;
    uint32_t _lastUpdateMicros;

    float _q0;
    float _q1;
    float _q2;
    float _q3;

    float _roll;
    float _pitch;
    float _yaw;
};

#endif
