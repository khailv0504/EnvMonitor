#pragma once

#include <stdint.h>
#include "SensorData.h"

class SCD40Module {
public:
    // Chương trình chính đã khởi tạo Wire. Kết quả cho biết cảm biến có ACK.
    bool begin();
    void update();
    SCD40Data getData() const;

private:
    enum class State : uint8_t {
        Off, Stop, Start, CheckReady, ReceiveStatus, ReceiveSample
    };

    State state_ = State::Off;
    uint32_t stateSinceMs_ = 0;
    uint32_t waitMs_ = 0;
    uint32_t cycleStartMs_ = 0;
    uint8_t ioErrors_ = 0;
    SCD40Data data_;

    // Trung bình trượt của tối đa ba mẫu CO2 hợp lệ.
    static constexpr uint8_t WINDOW_SIZE = 3;
    uint16_t window_[WINDOW_SIZE] = {};
    uint32_t sum_ = 0;
    uint8_t index_ = 0;
    uint8_t count_ = 0;

    void schedule(State next, uint32_t waitMs);
    void readSample();
    void publishFailure();
    void failCycle(bool restart);
    void resetFilter();
    float applyFilter(uint16_t ppm);
};
