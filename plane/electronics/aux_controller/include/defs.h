#pragma once
#include <pins_arduino.h>

static const int PIN_I2C_SDA = 21;
static const int PIN_I2C_SCL = 22;

static const int PIN_BUZZER = 25;

static const int PIN_SD_CS = 5;
static const int PIN_SD_SCK = 30;
static const int PIN_SD_MISO = 31;
static const int PIN_SD_MOSI = 37;

static const int PIN_GPS_RX = 16;
static const int PIN_GPS_TX = 17;

static const int I2C_ADDR_MPU6050 = 0b1101000;  // AD0 set to 0
static const int I2C_ADDR_BMP280 = 0x76; // SDD set to 0