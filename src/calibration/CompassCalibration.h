#ifndef HW290_CALIBRATION_COMPASSCALIBRATION_H
#define HW290_CALIBRATION_COMPASSCALIBRATION_H

#include <Arduino.h>

struct CompassCalibration {
    float offsetX;
    float offsetY;
    float offsetZ;

    CompassCalibration() : offsetX(0.0f), offsetY(0.0f), offsetZ(0.0f) {}
};

#endif
