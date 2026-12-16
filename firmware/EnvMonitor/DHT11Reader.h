#pragma once

#include <Arduino.h>
#include <DHT.h>

#include "Config.h"
#include "SensorData.h"

class DHT11Reader {
public:

    // Constructor
    DHT11Reader();

    // Khoi tao cam bien va module.
    bool begin();

    // Doc du lieu theo chu ky.
    void update();

    // Lay mau du lieu tho moi nhat.
    DHT11RawData getData() const;

private:

    DHT dht_;

    bool initialized_ = false;

    uint32_t lastReadMs_ = 0;

    DHT11RawData data_;
};
