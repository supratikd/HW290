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
        Serial.print("Temp C: "); Serial.print(sensor.temperature(), 2);
        Serial.print("  Pressure Pa: "); Serial.println(sensor.pressure(), 2);
    }
    delay(500);
}
