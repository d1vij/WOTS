#pragma once

#include <freertos/FreeRTOS.h>

#include "defs.h"

struct float_vec_3d_t {
    float x, y, z;
};

// from Adafruit_Sensor.h
struct log_value_i2c_t {
    float_vec_3d_t accle;

    float_vec_3d_t gyro;

    float temp;  // in degree celcius

    float altitude;  // in meters
};

struct log_value_gps_t {
    float lat, lng, alt;
};

struct log_value_log_t {
    char msg[MAX_LOG_MSG_LEN];
};

enum class LogType {
    I2C,
    GPS,
    LOG,
    ERR
};

struct logger_data_t {
    LogType type;
    unsigned long ts;
    union {
        log_value_i2c_t i2c;
        log_value_gps_t gps;
        log_value_log_t log;
    };
};

inline const char* get_event_name(LogType event_type)
{
    switch (event_type) {
        case LogType::I2C:
            return "I2C";
        case LogType::GPS:
            return "GPS";
        case LogType::LOG:
            return "LOG";
        case LogType::ERR:
            return "ERR";
        default:
            return "unknown";
    }
}

void init_logger();

void log_serial(const char* msg);
BaseType_t log(logger_data_t data, TickType_t ticks_to_wait = 0UL);

void tsk_logger(void* p);

/**
 * encodes logger_data_t into a string buffer
 * each line in the file is a space separated ascii string, with the first word being the timestamp
 * in milliseconds and second word indicating the reading type.
 */
size_t encode_log_data(const logger_data_t* data, char* buffer, size_t buffer_size);