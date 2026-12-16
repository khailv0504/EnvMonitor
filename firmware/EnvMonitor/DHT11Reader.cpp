#include "DHT11Reader.h"

#include <math.h>

// =====================================================
// Constructor
// Khoi tao doi tuong DHT voi chan DHT11_PIN.
// =====================================================
DHT11Reader::DHT11Reader()
    : dht_(DHT11_PIN, DHT11) {
}


// =====================================================
// begin()
// Khoi tao cam bien va trang thai module.
// =====================================================
bool DHT11Reader::begin() {

    // Khoi tao thu vien DHT.
    dht_.begin();

    // Xoa du lieu cu.
    data_ = DHT11RawData{};

    // Ghi nhan thoi diem bat dau.
    lastReadMs_ = millis();

    initialized_ = true;

    return true;
}


// =====================================================
// update()
// Doc du lieu DHT11 theo chu ky quy dinh.
// =====================================================
void DHT11Reader::update() {

    // Khong doc neu module chua duoc khoi tao.
    if (!initialized_) {
        return;
    }

    uint32_t now = millis();

    // Kiem tra chu ky doc cam bien.
    // Phep tru unsigned van hoat dong khi millis() tran so.
    if (now - lastReadMs_ < DHT11_INTERVAL_MS) {
        return;
    }

    // Cap nhat thoi diem doc gan nhat.
    lastReadMs_ = now;

    // Doc nhiet do va do am tu DHT11.
    float temperature = dht_.readTemperature();
    float humidity = dht_.readHumidity();

    // Ghi nhan timestamp cua lan doc nay.
    data_.timestamp = millis();

    // Kiem tra loi doc du lieu.
    if (isnan(temperature) || isnan(humidity)) {

        // Neu doc that bai, danh dau mau khong hop le.
        data_.temperatureRaw = NAN;
        data_.humidityRaw = NAN;
        data_.readValid = false;

        return;
    }

    // Doc thanh cong: luu du lieu tho.
    data_.temperatureRaw = temperature;
    data_.humidityRaw = humidity;

    data_.readValid = true;
}


// =====================================================
// getData()
// Tra ve mau du lieu tho moi nhat.
// =====================================================
DHT11RawData DHT11Reader::getData() const {

    return data_;
}
