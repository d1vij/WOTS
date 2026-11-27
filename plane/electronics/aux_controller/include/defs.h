#pragma once

inline constexpr int PIN_I2C_SDA = 21;
inline constexpr int PIN_I2C_SCL = 22;

inline constexpr int PIN_BUZZER = 25;

inline constexpr int PIN_SD_CS = 5;
inline constexpr int PIN_SD_SCK = 30;
inline constexpr int PIN_SD_MISO = 31;
inline constexpr int PIN_SD_MOSI = 37;

inline constexpr int PIN_GPS_RX = 16;
inline constexpr int PIN_GPS_TX = 17;

inline constexpr int I2C_ADDR_MPU6050 = 0x68;  // AD0 set to 0
inline constexpr int I2C_ADDR_BMP280 = 0x77;        // SDD set to 0

inline constexpr int LOGGER_QUEUE_SIZE = 100;