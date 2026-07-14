#include <HW290.h>

HW290 sensor;

void setup() {
    Serial.begin(115200);
    while (!Serial) {
    }

    if (!sensor.begin()) {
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
