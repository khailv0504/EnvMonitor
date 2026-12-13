#include <Arduino.h>
#include <Wire.h>

#include "Config.h"
#include "SensorData.h"

#include "DHT11Reader.h"
#include "TemperatureModule.h"
#include "HumidityModule.h"
#include "SCD40Module.h"

// ===== Khoi tao cac module =====
DHT11Reader dhtReader;
TemperatureModule temperature;
HumidityModule humidity;
SCD40Module scd40;

// ===== Bien dieu phoi chuong trinh chinh =====
uint32_t lastLogMs = 0;
uint32_t lastDhtSampleTimestamp = 0;
uint32_t lastScd40SampleTimestamp = 0;
bool hasProcessedDhtSample = false;
bool hasProcessedScd40Sample = false;

// Bo dem loi duoc quan ly tai chuong trinh chinh.
struct ErrorTracker {
    uint8_t consecutiveErrors = 0;
    bool warningReported = false;
};

ErrorTracker dhtReaderErrors;
ErrorTracker temperatureErrors;
ErrorTracker humidityErrors;
ErrorTracker scd40Errors;

// ===== Khai bao cac ham phu =====
void reportInitResult(const char* moduleName, bool success);
void updateErrorStatus(const char* moduleName, bool valid, ErrorTracker& tracker);
void resetErrorStatus(ErrorTracker& tracker);
void processDht11Sample();
void checkScd40Status();
void printCsvHeader();
void printCsvRow();

// =====================================================
// SETUP - Khoi tao toan bo he thong
// =====================================================
void setup() {
    Serial.begin(SERIAL_BAUD);

    // Khoi tao I2C Master voi chan va tan so da quy dinh.
    bool i2cReady = Wire.begin(
        I2C_SDA_PIN,
        I2C_SCL_PIN,
        I2C_FREQUENCY_HZ
    );
    reportInitResult("I2C", i2cReady);

    // Khoi tao bo thu nhan DHT11 va hai kenh xu ly rieng.
    reportInitResult("DHT11Reader", dhtReader.begin());
    reportInitResult("TemperatureModule", temperature.begin());
    reportInitResult("HumidityModule", humidity.begin());

    // Khoi tao module SCD40. Neu I2C loi, chuong trinh van tiep tuc.
    reportInitResult("SCD40Module", scd40.begin());

    printCsvHeader();

    // Bat dau tinh chu ky ghi log tu thoi diem hoan tat khoi tao.
    lastLogMs = millis();
}

// =====================================================
// LOOP - Dieu phoi cac module, khong doc cam bien truc tiep
// =====================================================
void loop() {
    // DHT11Reader tu kiem tra chu ky va tu doc DHT11 ben trong module.
    dhtReader.update();
    processDht11Sample();

    // SCD40Module tu kiem tra chu ky va cap nhat du lieu ben trong module.
    scd40.update();
    checkScd40Status();

    // Ghi mot dong CSV moi moi LOG_INTERVAL_MS.
    uint32_t now = millis();
    if (now - lastLogMs >= LOG_INTERVAL_MS) {
        lastLogMs = now;
        printCsvRow();
    }
}

// =====================================================
// HAM PHU - Bao cao ket qua khoi tao
// =====================================================
void reportInitResult(const char* moduleName, bool success) {
    if (!success) {
        Serial.printf("[ERR] %s begin that bai\n", moduleName);
    }
}

// =====================================================
// HAM PHU - Quan ly loi lien tiep cua mot kenh du lieu
// Chi goi ham nay khi co mau moi, khong goi lap lai moi vong loop.
// =====================================================
void updateErrorStatus(
    const char* moduleName,
    bool valid,
    ErrorTracker& tracker
) {
    if (valid) {
        tracker.consecutiveErrors = 0;
        tracker.warningReported = false;
        return;
    }

    if (tracker.consecutiveErrors < ERROR_WARN_COUNT) {
        tracker.consecutiveErrors++;
    }

    if (tracker.consecutiveErrors >= ERROR_WARN_COUNT &&
        !tracker.warningReported) {
        Serial.printf(
            "[ERR] %s loi lien tiep %u lan\n",
            moduleName,
            static_cast<unsigned int>(tracker.consecutiveErrors)
        );
        tracker.warningReported = true;
    }
}

void resetErrorStatus(ErrorTracker& tracker) {
    tracker.consecutiveErrors = 0;
    tracker.warningReported = false;
}

// =====================================================
// HAM PHU - Chuyen mot mau DHT11 moi den hai module xu ly
// =====================================================
void processDht11Sample() {
    DHT11RawData sample = dhtReader.getData();

    // Bo qua neu chua co mau nao hoac mau nay da duoc xu ly.
    if (sample.timestamp == 0 && !hasProcessedDhtSample) {
        return;
    }

    if (hasProcessedDhtSample &&
        sample.timestamp == lastDhtSampleTimestamp) {
        return;
    }

    lastDhtSampleTimestamp = sample.timestamp;
    hasProcessedDhtSample = true;

    // Hai module nhan cung mot mau, nhung xu ly thong so rieng.
    temperature.update(sample);
    humidity.update(sample);

    // Loi giao tiep/checksum duoc bao cao tai DHT11Reader.
    updateErrorStatus("DHT11Reader", sample.readValid, dhtReaderErrors);

    if (sample.readValid) {
        // Chi danh gia loi rieng cua tung kenh khi goi du lieu doc thanh cong.
        Measurement tempData = temperature.getData();
        Measurement humData = humidity.getData();

        updateErrorStatus("TemperatureModule", tempData.valid, temperatureErrors);
        updateErrorStatus("HumidityModule", humData.valid, humidityErrors);
    } else {
        // Khi khong co mau doc duoc, khong ket luan loi nguong rieng cua tung kenh.
        resetErrorStatus(temperatureErrors);
        resetErrorStatus(humidityErrors);
    }
}

// =====================================================
// HAM PHU - Kiem tra trang thai mau CO2 moi tu SCD40
// =====================================================
void checkScd40Status() {
    SCD40Data data = scd40.getData();
    uint32_t sampleTimestamp = data.co2.timestamp;

    // Timestamp chi doi khi SCD40Module co mot lan cap nhat mau moi.
    if (sampleTimestamp == 0 && !hasProcessedScd40Sample) {
        return;
    }

    if (hasProcessedScd40Sample &&
        sampleTimestamp == lastScd40SampleTimestamp) {
        return;
    }

    lastScd40SampleTimestamp = sampleTimestamp;
    hasProcessedScd40Sample = true;

    updateErrorStatus("SCD40Module", data.co2.valid, scd40Errors);
}

// =====================================================
// HAM PHU - In tieu de CSV
// =====================================================
void printCsvHeader() {
    Serial.println(
        "timestamp_ms,"
        "temp_raw,temp_filt,temp_valid,"
        "hum_raw,hum_filt,hum_valid,"
        "co2_raw,co2_filt,co2_valid"
    );
}

// =====================================================
// HAM PHU - Lay du lieu da xu ly va ghi mot dong CSV
// =====================================================
void printCsvRow() {
    Measurement temp = temperature.getData();
    Measurement hum = humidity.getData();
    SCD40Data scd = scd40.getData();

    Serial.printf(
        "%lu,%.1f,%.1f,%d,%.1f,%.1f,%d,%.0f,%.0f,%d\n",
        static_cast<unsigned long>(millis()),
        temp.raw,
        temp.filtered,
        static_cast<int>(temp.valid),
        hum.raw,
        hum.filtered,
        static_cast<int>(hum.valid),
        scd.co2.raw,
        scd.co2.filtered,
        static_cast<int>(scd.co2.valid)
    );
}

