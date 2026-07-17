#include <HW290.h>

HW290 sensor;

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
}

void loop() {
    if (sensor.read()) {
        Serial.print("AX: "); Serial.print(sensor.accelX(), 3);
        Serial.print(" AY: "); Serial.print(sensor.accelY(), 3);
        Serial.print(" AZ: "); Serial.println(sensor.accelZ(), 3);
    }
    delay(200);
}
