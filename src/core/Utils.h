#ifndef HW290_CORE_UTILS_H
#define HW290_CORE_UTILS_H

#include <Arduino.h>

namespace hw290 {

float clampf(float value, float minValue, float maxValue);
float radiansToDegrees(float radians);
float degreesToRadians(float degrees);

}  // namespace hw290

#endif
