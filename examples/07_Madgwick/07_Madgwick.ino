#include <HW290.h>
#include <fusion/Madgwick.h>

HW290 sensor;
Madgwick filter;

void setup() {
    Serial.begin(115200);
    while (!Serial) {
    }

    bool ok = sensor.begin();
    // Use custom I2C pins on ESP32:
    // ok = sensor.begin(21, 22);
    // Use a specific I2C bus object:
    // ok = sensor.begin(Wire);
    // Use custom pins on a specific I2C bus:
    // ok = sensor.begin(21, 22, Wire);

    if (!ok) {
        Serial.println("HW290 begin failed");
        while (true) {
            delay(1000);
        }
    }

    // Loop runs close to 20 Hz because of delay(50).
    filter.begin(20.0f);
}

void loop() {
    if (sensor.read()) {
        filter.update(sensor.gyroX(), sensor.gyroY(), sensor.gyroZ(),
                      sensor.accelX(), sensor.accelY(), sensor.accelZ(),
                      sensor.magX(), sensor.magY(), sensor.magZ());
        Serial.print("R/P/Y: ");
        Serial.print(filter.roll(), 2);
        Serial.print(" / ");
        Serial.print(filter.pitch(), 2);
        Serial.print(" / ");
        Serial.println(filter.yaw(), 2);
    }
    delay(50);
}
