#include <Arduino.h>
#include <Wire.h>
#include "Config.h"
#include "SCD40Module.h"

// Chạy sketch từ thư mục đã chuẩn bị cùng 4 file nguồn theo hướng dẫn.
SCD40Module scd40;
bool busReady = false;
bool hasSample = false;
uint32_t lastTimestampMs = 0;

void setup() {
    Serial.begin(SERIAL_BAUD);
    busReady = Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, I2C_FREQUENCY_HZ);
    Serial.println("timestamp_ms,raw,filtered,valid");
    if (busReady) {
        // Module vẫn thử lại khi lần kiểm tra địa chỉ đầu tiên thất bại.
        scd40.begin();
    }
}

void loop() {
    if (!busReady) {
        // Vẫn xuất mẫu lỗi đúng định dạng khi không khởi tạo được bus.
        const uint32_t nowMs = millis();
        if (nowMs - lastTimestampMs >= SCD40_INTERVAL_MS) {
            lastTimestampMs = nowMs;
            Serial.printf("%lu,nan,nan,0\n", static_cast<unsigned long>(nowMs));
        }
        return;
    }

    scd40.update();
    const Measurement co2 = scd40.getData().co2;
    if ((!hasSample && co2.timestamp == 0) ||
        (hasSample && co2.timestamp == lastTimestampMs)) {
        return;
    }
    hasSample = true;
    lastTimestampMs = co2.timestamp;
    Serial.printf("%lu,%.0f,%.0f,%d\n",
                  static_cast<unsigned long>(co2.timestamp),
                  co2.raw, co2.filtered, static_cast<int>(co2.valid));
}
