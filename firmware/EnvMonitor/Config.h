#pragma once
#include <stdint.h>

// ===== Chan ket noi =====
constexpr uint8_t DHT11_PIN = 4;

constexpr uint8_t I2C_SDA_PIN = 21;
constexpr uint8_t I2C_SCL_PIN = 22;

// ===== Cau hinh I2C =====
constexpr uint8_t SCD40_I2C_ADDRESS = 0x62;
constexpr uint32_t I2C_FREQUENCY_HZ = 100000;

// ===== Serial =====
constexpr uint32_t SERIAL_BAUD = 115200;

// ===== Chu ky hoat dong (ms) =====
constexpr uint32_t DHT11_INTERVAL_MS = 2000;
constexpr uint32_t SCD40_INTERVAL_MS = 5000;
constexpr uint32_t LOG_INTERVAL_MS = 5000;

// ===== Nguong hop le =====
constexpr float DHT11_TEMP_MIN = 0.0f;
constexpr float DHT11_TEMP_MAX = 50.0f;

constexpr float DHT11_HUM_MIN = 20.0f;
constexpr float DHT11_HUM_MAX = 90.0f;

constexpr float SCD40_CO2_MAX = 2000.0f;

// ===== Xu ly loi =====
constexpr uint8_t ERROR_WARN_COUNT = 5;
