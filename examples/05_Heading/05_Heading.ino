#include <HW290.h>

HW290 sensor;

void setup() {
    Serial.begin(115200);
    while (!Serial) {
    }
    sensor.begin();
}

void loop() {
    sensor.read();
    Serial.print("Heading (yaw): ");
    Serial.println(sensor.yaw(), 2);
    delay(300);
}
