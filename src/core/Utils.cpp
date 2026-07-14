#include "Utils.h"

namespace hw290 {

float clampf(float value, float minValue, float maxValue) {
    if (value < minValue) {
        return minValue;
    }
    if (value > maxValue) {
        return maxValue;
    }
    return value;
}

float radiansToDegrees(float radians) {
    return radians * (180.0f / PI);
}

float degreesToRadians(float degrees) {
    return degrees * (PI / 180.0f);
}

}  // namespace hw290
