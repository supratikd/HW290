#include <HW290.h>

HW290 sensor;

void setup() {
    Serial.begin(115200);
    while (!Serial) {
    }
    sensor.begin();
}

void loop() {
    if (sensor.read()) {
        Serial.print("Altitude m: ");
        Serial.println(sensor.altitude(), 2);
    }
    delay(500);
}
