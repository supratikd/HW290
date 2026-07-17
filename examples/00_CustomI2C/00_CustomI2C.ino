#include <HW290.h>

HW290 sensor;

// Change these pins to match your board wiring.
const int I2C_SDA_PIN = 18;
const int I2C_SCL_PIN = 19;

// Optional: use an alternate hardware I2C bus on ESP32.
// TwoWire customWire(1);

void setup() {
    Serial.begin(115200);
    while (!Serial) {
    }

    // Custom pins on default Wire bus.
    bool ok = sensor.begin(I2C_SDA_PIN, I2C_SCL_PIN);

    // Optional: custom pins on explicit bus object.
    // bool ok = sensor.begin(I2C_SDA_PIN, I2C_SCL_PIN, customWire);

    if (!ok) {
        Serial.println("HW290 begin failed");
        while (true) {
            delay(1000);
        }
    }

    Serial.println("HW290 started with custom I2C pins");
}

void loop() {
    if (sensor.read()) {
        Serial.println(sensor.toJSON());
    }
    delay(250);
}
