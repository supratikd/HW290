# HW290-MPU6050-10DOF Arduino Library

Production-focused Arduino library for modern HW290 or GY-87 boards, including clone hardware variants that are not fully compatible with legacy compass libraries.

## Author

Supratik Das

## Why this library exists

Many boards sold as HW290, GY-87, or "HMC5883L" modules are not electrically identical to old reference designs used by common Arduino examples.

The biggest issue is the magnetometer variant:

| Chip name | Manufacturer | Common I2C address |
| --- | --- | --- |
| HMC5883L | Honeywell | 0x1E |
| QMC5883L | QST | 0x0D |
| QMC5883P / HP5883 | Clone variant (non-Honeywell) | 0x2C |

The original Honeywell HMC5883L has been discontinued for years. Newer low-cost boards often include replacement chips with different register maps. As a result, many existing examples fail even though wiring and power are correct.

This library is designed specifically to solve that real-world compatibility problem.

## Board facts validated on this HW290 variant

- MPU6050 detected at 0x68
- BMP180 detected at 0x77
- HP5883 detected at 0x2C (available after enabling MPU6050 bypass)

These findings indicate a newer HW290 or GY-87 variant using HP5883 instead of the classic Honeywell part.

## Project goals

- Provide one clean API for accel, gyro, magnetometer, pressure, altitude, and temperature
- Hide low-level startup sequence from users
- Handle clone compass variants safely
- Keep architecture scalable for calibration, AHRS, and BLE streaming

## Current features

- Core reusable I2C abstraction
- MPU6050 driver (accel plus gyro)
- BMP180 driver (temperature plus pressure plus altitude)
- HP5883 driver for initialization and raw XYZ read on the validated 0x2C variant
- Unified HW290 facade with begin, read, roll, pitch, yaw, and JSON export

## Startup behavior

HW290 begin performs:

1. Wake MPU6050
2. Disable MPU6050 I2C master mode
3. Enable bypass so external sensors are visible
4. Initialize HP5883 at 0x2C
5. Initialize BMP180 at 0x77

This is why users can call only begin and read without manual register setup.

## Quick start

Use one of these begin forms:

- sensor.begin()
    Uses the default I2C pins for the default bus object Wire.
- sensor.begin(sdaPin, sclPin)
    Uses custom SDA and SCL pins on Wire.
- sensor.begin(wire)
    Uses default pins for the provided TwoWire bus object.
- sensor.begin(sdaPin, sclPin, wire)
    Uses custom SDA and SCL pins on the provided TwoWire bus object.

```cpp
#include <HW290.h>

HW290 sensor;

void setup() {
    Serial.begin(115200);
    while (!Serial) {
    }

    bool ok = sensor.begin();  // Uses board default I2C pins.
    // Optional custom pin usage (ESP32):
    // ok = sensor.begin(21, 22);
    // Optional explicit bus usage:
    // ok = sensor.begin(Wire);
    // Optional explicit bus + custom pins:
    // ok = sensor.begin(21, 22, Wire);

    if (!ok) {
        Serial.println("HW290 init failed");
        while (true) {
            delay(1000);
        }
    }
}

void loop() {
    if (sensor.read()) {
        Serial.println(sensor.toJSON());
    }
    delay(250);
}
```

## Default I2C pins by board (reference)

If you call only sensor.begin(), Arduino uses the board core defaults for Wire.

| Board family | Default SDA | Default SCL |
| --- | --- | --- |
| ESP32 (common Arduino core defaults) | GPIO21 | GPIO22 |
| ESP8266 (NodeMCU style defaults) | GPIO4 (D2) | GPIO5 (D1) |
| Arduino Uno and Nano (ATmega328P) | A4 | A5 |
| Arduino Mega 2560 | 20 | 21 |
| Raspberry Pi Pico (common Arduino core defaults) | GP4 | GP5 |

Board variants and core packages can change these defaults. Use sensor.begin(sdaPin, sclPin) when you want fixed, explicit pins.

## Example for custom pins

- examples/00_CustomI2C/00_CustomI2C.ino shows how to start the sensor with custom SDA/SCL pins.
- The same example also shows optional usage with an explicit TwoWire bus object.
- examples/09_DigitalCompass/09_DigitalCompass.ino shows calibrated heading output with optional legacy-read fallback.

## Compass read behavior

Compass access is intentionally simple:

- `sensor.read()`
    Uses the clean HP5883 flow and updates `magX()`, `magY()`, `magZ()`.
- `sensor.readLegacy()`
    Uses the legacy burst flow and updates `magX()`, `magY()`, `magZ()`.

### Minimal usage

```cpp
sensor.read();
Serial.print(sensor.magX()); // clean path value

sensor.readLegacy();
Serial.print(sensor.magX()); // legacy path value
```

See `examples/02_ReadCompass/02_ReadCompass.ino` for a clean vs legacy output demo.

## If magnetometer data is zero

- Confirm bypass is enabled through MPU6050 setup path
- Confirm compass address is 0x2C on your board
- Confirm chip ID at 0x00 is 0x80
- Try the provided examples in the examples folder before custom code
- Capture and compare a register dump when values stay flat

Clone boards vary. If your HP5883 register behavior differs, open an issue with your full register dump and board photos so support can be added safely.

## Folder layout

- src: library code
- examples: example sketches
- docs: reverse-engineering notes and validation logs

## Roadmap

1. Add an I2C scanner and sensor self-test example to quickly verify board wiring and detected addresses.
2. Add simple offset calibration helpers for gyro and magnetometer with clear serial output workflow.
3. Add a stable heading example with tilt compensation and smoothing.
4. Expand board support beyond ESP32: Arduino Uno, Arduino Nano, Arduino Mega 2560, ESP8266, and Raspberry Pi Pico (RP2040).
