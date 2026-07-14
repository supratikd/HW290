#ifndef HW290_CORE_REGISTER_H
#define HW290_CORE_REGISTER_H

#include <Arduino.h>

namespace hw290 {

struct Register8 {
    uint8_t address;
    explicit constexpr Register8(uint8_t addr) : address(addr) {}
};

}  // namespace hw290

#endif
