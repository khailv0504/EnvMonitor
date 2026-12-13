#pragma once

#include <stdint.h>
#include <math.h>

// Ket qua xu ly cua mot thong so do
struct Measurement {
    float raw = NAN;
    float filtered = NAN;
    uint32_t timestamp = 0;
    bool valid = false;
};

// Mau du lieu tho do DHT11Reader thu nhan trong mot lan doc
struct DHT11RawData {
    float temperatureRaw = NAN;
    float humidityRaw = NAN;
    uint32_t timestamp = 0;
    bool readValid = false;
};

// Du lieu do va xu ly tu module SCD40
struct SCD40Data {
    Measurement co2;
    Measurement temperature;
    Measurement humidity;
};
