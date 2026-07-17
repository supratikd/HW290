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
    sensor.read();
    Serial.print("Compass present: ");
    Serial.print(sensor.hasCompass() ? "yes" : "no");
    Serial.print("  MX: "); Serial.print(sensor.magX(), 2);
    Serial.print(" MY: "); Serial.print(sensor.magY(), 2);
    Serial.print(" MZ: "); Serial.println(sensor.magZ(), 2);
    delay(300);
}
