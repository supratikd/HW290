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
    Serial.print("Compass present: ");
    Serial.print(sensor.hasCompass() ? "yes" : "no");
    Serial.print("  MX: "); Serial.print(sensor.magX(), 2);
    Serial.print(" MY: "); Serial.print(sensor.magY(), 2);
    Serial.print(" MZ: "); Serial.println(sensor.magZ(), 2);
    delay(300);
}
