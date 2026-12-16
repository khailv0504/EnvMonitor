#include "TemperatureModule.h"

#include <math.h>

#include "Config.h"

// =====================================================
// begin()
// Khoi tao trang thai module va bo loc.
// =====================================================
bool TemperatureModule::begin() {

    resetFilter();

    // Khoi tao ket qua ban dau.
    temperatureData_ = Measurement{};

    return true;
}


// =====================================================
// update()
// Nhan du lieu tu DHT11Reader va xu ly nhiet do.
// =====================================================
void TemperatureModule::update(const DHT11RawData& sample) {

    // Cap nhat du lieu tho va timestamp.
    temperatureData_.raw = sample.temperatureRaw;
    temperatureData_.timestamp = sample.timestamp;

    // Kiem tra ket qua giao tiep DHT11.
    if (!sample.readValid) {

        temperatureData_.valid = false;

        // Khong dua mau loi vao bo loc.
        // Giu nguyen gia tri filtered truoc do.
        return;
    }

    // Kiem tra gia tri nhiet do.
    if (!isValidTemperature(sample.temperatureRaw)) {

        temperatureData_.valid = false;

        // Khong dua gia tri ngoai nguong vao bo loc.
        return;
    }

    // Ap dung bo loc Moving Average.
    temperatureData_.filtered =
        applyMovingAverage(sample.temperatureRaw);

    // Danh dau mau hien tai hop le.
    temperatureData_.valid = true;
}


// =====================================================
// isValidTemperature()
// Kiem tra nhiet do co nam trong gioi han cho phep.
// =====================================================
bool TemperatureModule::isValidTemperature(
    float temperature
) const {

    if (isnan(temperature)) {
        return false;
    }

    if (temperature < DHT11_TEMP_MIN ||
        temperature > DHT11_TEMP_MAX) {
        return false;
    }

    return true;
}


// =====================================================
// applyMovingAverage()
// Them mau moi vao buffer va tinh trung binh truot.
// =====================================================
float TemperatureModule::applyMovingAverage(
    float temperature
) {

    // Neu buffer da day, loai bo mau cu nhat.
    if (maCount_ == MA_WINDOW_SIZE) {

        maSum_ -= maBuffer_[maIndex_];

    } else {

        // Tang so luong mau khi buffer chua day.
        maCount_++;
    }

    // Ghi mau moi vao vi tri hien tai.
    maBuffer_[maIndex_] = temperature;

    // Cap nhat tong cac mau.
    maSum_ += temperature;

    // Di chuyen den vi tri tiep theo.
    maIndex_++;

    if (maIndex_ >= MA_WINDOW_SIZE) {
        maIndex_ = 0;
    }

    // Tinh gia tri trung binh.
    return maSum_ / maCount_;
}


// =====================================================
// resetFilter()
// Xoa trang thai bo loc.
// =====================================================
void TemperatureModule::resetFilter() {

    for (uint8_t i = 0; i < MA_WINDOW_SIZE; i++) {
        maBuffer_[i] = 0.0f;
    }

    maSum_ = 0.0f;
    maIndex_ = 0;
    maCount_ = 0;
}


// =====================================================
// getData()
// Tra ve ket qua nhiet do.
// =====================================================
Measurement TemperatureModule::getData() const {

    return temperatureData_;
}

