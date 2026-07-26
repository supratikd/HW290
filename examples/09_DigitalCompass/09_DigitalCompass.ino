#include <HW290.h>

HW290 sensor;

// Set true to compare with the legacy compass read path.
const bool USE_LEGACY_COMPASS_READ = false;

// Replace these with your own calibration values.
const float MAG_OFFSET_X = 128.0f;
const float MAG_OFFSET_Y = 255.0f;
const float MAG_OFFSET_Z = 513.0f;

const float MAG_SCALE_X = 0.989506f;
const float MAG_SCALE_Y = 0.997360f;
const float MAG_SCALE_Z = 1.013430f;

static float normalizeHeadingDeg(float headingDeg) {
    if (headingDeg < 0.0f) {
        headingDeg += 360.0f;
    }
    return headingDeg;
}

void setup() {
    Serial.begin(115200);
    while (!Serial) {
    }

    bool ok = sensor.begin();
    // Optional custom I2C pin usage on ESP32:
    // ok = sensor.begin(21, 22);

    if (!ok) {
        Serial.println("HW290 begin failed");
        while (true) {
            delay(1000);
        }
    }

    if (!sensor.hasCompass()) {
        Serial.println("Compass not detected on this board");
        while (true) {
            delay(1000);
        }
    }

    Serial.println("Digital compass ready");
}

void loop() {
    bool ok = USE_LEGACY_COMPASS_READ ? sensor.readLegacy() : sensor.read();
    if (!ok) {
        Serial.println("Read failed");
        delay(100);
        return;
    }

    // Read magnetometer counts from the active read path.
    float mx = sensor.magX();
    float my = sensor.magY();
    float mz = sensor.magZ();

    // Apply hard-iron offsets and per-axis scale correction.
    mx = (mx - MAG_OFFSET_X) * MAG_SCALE_X;
    my = (my - MAG_OFFSET_Y) * MAG_SCALE_Y;
    mz = (mz - MAG_OFFSET_Z) * MAG_SCALE_Z;

    (void)mz;  // Reserved for tilt compensation in future variants.

    const float headingDeg = normalizeHeadingDeg(atan2(my, mx) * 180.0f / PI);

    Serial.print("Heading: ");
    Serial.print(headingDeg, 1);
    Serial.println(" deg");

    delay(100);
}
