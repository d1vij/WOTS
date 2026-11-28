#pragma once

#include <freertos/FreeRTOS.h>

enum LOG_EVENT_TYPE { I2C_SENSOR_TASK, GPS_SENSOR_TASK };

inline const char* get_event_name(LOG_EVENT_TYPE event_type)
{
    switch (event_type) {
        case I2C_SENSOR_TASK:
            return "I2C_SENSOR_TASK";
        case GPS_SENSOR_TASK:
            return "GPS_SENSOR_TASK";
        default:
            return "unknown";
    }
}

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

struct logger_data_t {
    LOG_EVENT_TYPE type;
    unsigned long ts;
    union {
        log_value_i2c_t i2c;
        log_value_gps_t gps;
    };
};

void init_logger();

void log_serial(const char* msg);
BaseType_t log_telemetry(logger_data_t data, TickType_t ticks_to_wait = 0UL);

void tsk_logger(void* p);