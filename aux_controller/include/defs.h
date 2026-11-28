#pragma once

inline constexpr int PIN_I2C_SDA = 21;
inline constexpr int PIN_I2C_SCL = 22;

inline constexpr int PIN_BUZZER = 25;

inline constexpr int PIN_SD_CS   = 5;
inline constexpr int PIN_SD_SCK  = 18;
inline constexpr int PIN_SD_MISO = 19;
inline constexpr int PIN_SD_MOSI = 23;

inline constexpr int PIN_GPS_RX = 17;
inline constexpr int PIN_GPS_TX = 16;

inline constexpr int I2C_ADDR_MPU6050 = 0x68;
inline constexpr int I2C_ADDR_BMP280 = 0x77;

inline constexpr int LOGGER_QUEUE_SIZE = 100;
inline constexpr int MAX_LOG_MSG_LEN = 1024; // number of characters including null term