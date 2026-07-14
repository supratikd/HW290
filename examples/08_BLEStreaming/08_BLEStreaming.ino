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
    Serial.println(sensor.toJSON());
    delay(100);
}
