#include "SCD40Module.h"

#include <Arduino.h>
#include <Wire.h>
#include <SensirionI2cScd4x.h>
#include "Config.h"

namespace {
// Các khoảng chờ nội bộ cho giao thức SCD4x. Chừa 1 ms cho độ phân giải millis().
constexpr uint32_t BOOT_MS = 1001;
constexpr uint32_t STOP_MS = 501;
constexpr uint32_t RESPONSE_MS = 2;
constexpr uint32_t POLL_MS = 50;
constexpr uint32_t READY_GRACE_MS = 1000;
constexpr uint8_t MAX_IO_ERRORS = 3;
static_assert(SCD40_INTERVAL_MS > STOP_MS, "SCD40 interval too short");

// Tách gửi và nhận để không chờ chuyển đổi trong update().
// Sensirion Core đóng gói lệnh, kiểm tra độ dài và CRC của từng từ 16 bit.
bool sendCommand(uint16_t command) {
    uint8_t buffer[2];
    auto frame = SensirionI2CTxFrame::createWithUInt16Command(
        command, buffer, sizeof(buffer));
    return SensirionI2CCommunication::sendFrame(
        SCD40_I2C_ADDRESS, frame, Wire) == 0;
}

void setMeasurement(Measurement& m, float raw, uint32_t nowMs, bool valid) {
    m.raw = raw;
    m.timestamp = nowMs;
    m.valid = valid;
    // Chỉ cập nhật filtered khi có kết quả hợp lệ.
}
}  // namespace

bool SCD40Module::begin() {
    data_ = SCD40Data{};
    resetFilter();
    ioErrors_ = 0;
    // Cho phép báo ngay lần START đầu tiên bị lỗi, kể cả khi millis() vừa tràn.
    cycleStartMs_ = millis() - SCD40_INTERVAL_MS;

    // Khi vừa cấp nguồn có thể chưa có ACK. Vẫn thử khởi động trong update().
    Wire.beginTransmission(SCD40_I2C_ADDRESS);
    const bool detected = Wire.endTransmission() == 0;
    schedule(State::Stop, BOOT_MS);
    return detected;
}

void SCD40Module::schedule(State next, uint32_t waitMs) {
    state_ = next;
    stateSinceMs_ = millis();
    waitMs_ = waitMs;
}

void SCD40Module::update() {
    const uint32_t nowMs = millis();
    // Phép trừ không dấu vẫn đúng khi millis() tràn.
    if (state_ == State::Off || nowMs - stateSinceMs_ < waitMs_) {
        return;
    }

    switch (state_) {
    case State::Stop:
        // STOP có thể bị từ chối nếu cảm biến đã dừng. Vẫn thử START.
        sendCommand(SCD4X_STOP_PERIODIC_MEASUREMENT_CMD_ID);
        schedule(State::Start, STOP_MS);
        break;

    case State::Start:
        if (!sendCommand(SCD4X_START_PERIODIC_MEASUREMENT_CMD_ID)) {
            // Nếu vừa báo lỗi đọc, không đếm thêm lỗi START cùng chu kỳ.
            if (millis() - cycleStartMs_ >= SCD40_INTERVAL_MS) {
                publishFailure();
            }
            schedule(State::Stop, SCD40_INTERVAL_MS - STOP_MS);
            break;
        }
        ioErrors_ = 0;
        cycleStartMs_ = millis();
        schedule(State::CheckReady, SCD40_INTERVAL_MS);
        break;

    case State::CheckReady:
        if (!sendCommand(SCD4X_GET_DATA_READY_STATUS_RAW_CMD_ID)) {
            failCycle(false);
        } else {
            schedule(State::ReceiveStatus, RESPONSE_MS);
        }
        break;

    case State::ReceiveStatus: {
        uint8_t buffer[3];
        SensirionI2CRxFrame frame(buffer, sizeof(buffer));
        uint16_t status = 0;
        if (SensirionI2CCommunication::receiveFrame(
                SCD40_I2C_ADDRESS, sizeof(buffer), frame, Wire) != 0 ||
            frame.getUInt16(status) != 0) {
            failCycle(false);
        } else if ((status & 0x07ffU) == 0) {
            // Một lần hỏi trạng thái chưa sẵn sàng chưa phải một mẫu lỗi.
            if (millis() - cycleStartMs_ >= SCD40_INTERVAL_MS + READY_GRACE_MS) {
                failCycle(true);
            } else {
                schedule(State::CheckReady, POLL_MS);
            }
        } else if (!sendCommand(SCD4X_READ_MEASUREMENT_RAW_CMD_ID)) {
            failCycle(false);
        } else {
            schedule(State::ReceiveSample, RESPONSE_MS);
        }
        break;
    }

    case State::ReceiveSample:
        readSample();
        break;

    case State::Off:
        break;
    }
}

void SCD40Module::readSample() {
    uint8_t buffer[9];
    SensirionI2CRxFrame frame(buffer, sizeof(buffer));
    uint16_t ppm = 0, rawTemp = 0, rawHum = 0;
    if (SensirionI2CCommunication::receiveFrame(
            SCD40_I2C_ADDRESS, sizeof(buffer), frame, Wire) != 0 ||
        frame.getUInt16(ppm) != 0 || frame.getUInt16(rawTemp) != 0 ||
        frame.getUInt16(rawHum) != 0) {
        failCycle(false);
        return;
    }

    const uint32_t nowMs = millis();
    ioErrors_ = 0;
    const bool valid = ppm > 0 && ppm <= SCD40_CO2_MAX;
    // Giữ đúng số đo ngoài ngưỡng để phân biệt với lỗi truyền dữ liệu.
    setMeasurement(data_.co2, static_cast<float>(ppm), nowMs, valid);
    if (valid) {
        data_.co2.filtered = applyFilter(ppm);
    } else {
        resetFilter();
    }

    // Hai kênh tham khảo dùng trực tiếp kết quả giải mã, không lọc thêm.
    const float temp = SensirionI2cScd4x::signalTemperature(rawTemp);
    const float hum = SensirionI2cScd4x::signalRelativeHumidity(rawHum);
    setMeasurement(data_.temperature, temp, nowMs, !isnan(temp));
    setMeasurement(data_.humidity, hum, nowMs, !isnan(hum));
    if (data_.temperature.valid) data_.temperature.filtered = temp;
    if (data_.humidity.valid) data_.humidity.filtered = hum;

    // Giữ nhịp 5 s từ lúc START, không cộng dồn thời gian giao dịch.
    // Nếu cảm biến chậm hoặc loop bị gián đoạn, lấy mốc mới, không đọc bù.
    cycleStartMs_ += SCD40_INTERVAL_MS;
    if (nowMs - cycleStartMs_ >= POLL_MS) {
        cycleStartMs_ = nowMs;
    }
    schedule(State::CheckReady, SCD40_INTERVAL_MS - (nowMs - cycleStartMs_));
}

void SCD40Module::publishFailure() {
    const uint32_t nowMs = millis();
    cycleStartMs_ = nowMs;
    setMeasurement(data_.co2, NAN, nowMs, false);
    setMeasurement(data_.temperature, NAN, nowMs, false);
    setMeasurement(data_.humidity, NAN, nowMs, false);
    resetFilter();
}

void SCD40Module::failCycle(bool restart) {
    publishFailure();
    // Bộ đếm này chỉ phục hồi thiết bị. EnvMonitor.ino quản lý cảnh báo.
    if (restart || ++ioErrors_ >= MAX_IO_ERRORS) {
        ioErrors_ = 0;
        schedule(State::Stop, 0);
    } else {
        schedule(State::CheckReady, SCD40_INTERVAL_MS);
    }
}

void SCD40Module::resetFilter() {
    sum_ = 0;
    index_ = 0;
    count_ = 0;
}

float SCD40Module::applyFilter(uint16_t ppm) {
    if (count_ == WINDOW_SIZE) {
        sum_ -= window_[index_];
    } else {
        ++count_;
    }
    window_[index_] = ppm;
    sum_ += ppm;
    index_ = (index_ + 1) % WINDOW_SIZE;
    return static_cast<float>(sum_) / count_;
}

SCD40Data SCD40Module::getData() const {
    return data_;
}
