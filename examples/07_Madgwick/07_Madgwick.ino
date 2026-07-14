#include <HW290.h>
#include <fusion/Madgwick.h>

HW290 sensor;
Madgwick filter;

void setup() {
    Serial.begin(115200);
    while (!Serial) {
    }
    sensor.begin();
    filter.begin(100.0f);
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
