#pragma once

#include <stdint.h>

#include "SensorData.h"

// =====================================================
// TemperatureModule
//
// Nhiem vu:
// - Nhan du lieu nhiet do tho tu DHT11Reader.
// - Kiem tra tinh hop le cua du lieu.
// - Loc nhieu bang Moving Average (MA).
// - Cung cap ket qua qua Measurement.
// =====================================================

class TemperatureModule {
public:

    // Khoi tao module.
    bool begin();

    // Nhan va xu ly mot mau DHT11RawData.
    void update(const DHT11RawData& sample);

    // Lay ket qua do nhiet do.
    Measurement getData() const;

private:

    // Kich thuoc cua so Moving Average.
    static constexpr uint8_t MA_WINDOW_SIZE = 5;

    // Bo dem luu cac mau nhiet do gan nhat.
    float maBuffer_[MA_WINDOW_SIZE] = {};

    // Tong cac gia tri trong cua so.
    float maSum_ = 0.0f;

    // Vi tri ghi tiep theo trong buffer.
    uint8_t maIndex_ = 0;

    // So luong mau hien co trong buffer.
    uint8_t maCount_ = 0;

    // Ket qua xu ly nhiet do.
    Measurement temperatureData_;

    // Kiem tra gia tri nhiet do co hop le khong.
    bool isValidTemperature(float temperature) const;

    // Them mau moi va tinh trung binh truot.
    float applyMovingAverage(float temperature);

    // Reset trang thai bo loc.
    void resetFilter();
};
