# Docs

This folder is reserved for:

- HP5883 register reverse-engineering logs
- Calibration notes
- Timing/throughput measurements

## Library initialization API

- sensor.begin()
	Uses the default I2C pins for the default bus object Wire.
- sensor.begin(sdaPin, sclPin)
	Uses custom SDA and SCL pins on Wire.
- sensor.begin(wire)
	Uses default pins for the provided TwoWire bus object.
- sensor.begin(sdaPin, sclPin, wire)
	Uses custom SDA and SCL pins on the provided TwoWire bus object.

If user calls only sensor.begin(), the board core default pins are used for Wire.

## Default I2C pins by board (reference)

| Board family | Default SDA | Default SCL |
| --- | --- | --- |
| ESP32 (common Arduino core defaults) | GPIO21 | GPIO22 |
| ESP8266 (NodeMCU style defaults) | GPIO4 (D2) | GPIO5 (D1) |
| Arduino Uno and Nano (ATmega328P) | A4 | A5 |
| Arduino Mega 2560 | 20 | 21 |
| Raspberry Pi Pico (common Arduino core defaults) | GP4 | GP5 |

Board variants and core packages can change these defaults. Use sensor.begin(sdaPin, sclPin) when you need explicit pin mapping.

## Example

- examples/00_CustomI2C/00_CustomI2C.ino demonstrates custom SDA/SCL pin setup.
- It also includes optional initialization with an explicit TwoWire object.
- examples/09_DigitalCompass/09_DigitalCompass.ino demonstrates calibrated compass heading output.

## Compass read API

The library exposes two explicit compass read paths:

- `read()` uses the clean HP5883 flow.
- `readLegacy()` uses the legacy burst flow.

Both calls update the same `magX()/magY()/magZ()` values.

Reference sketch: `examples/02_ReadCompass/02_ReadCompass.ino`.
