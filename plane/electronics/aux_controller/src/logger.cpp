#include "logger.h"

#include <Arduino.h>
#include <freertos/queue.h>
#include <freertos/task.h>

#include "defs.h"

static QueueHandle_t logger_queue = nullptr;

void init_logger()
{
    logger_queue = xQueueCreate(LOGGER_QUEUE_SIZE, sizeof(logger_data_t));
    if (logger_queue == nullptr) {
        log_serial("unable to initialize logger queue");
        abort();
    }

    xTaskCreatePinnedToCore(tsk_logger, "logger", 4096, nullptr, 1, nullptr, APP_CPU_NUM);
    log_serial("successfully initialized logger queue");
}

void log_serial(const char* msg) { Serial.printf("[*] (%lu) %s\n", millis(), msg); }

BaseType_t log_telemetry(logger_data_t data, TickType_t ticks_to_wait)
{
    BaseType_t status = xQueueSend(logger_queue, &data, ticks_to_wait);
    if (status == errQUEUE_FULL) {
        char buff[96];
        snprintf(buff, sizeof(buff), "unable to log metric sent at %lu cause the queue is full",
                 (unsigned long)data.ts);
        log_serial(buff);
    }
    return status;
}

static void logger_data_to_ser(const logger_data_t* data)
{
    const char* event_name = get_event_name(data->type);
    Serial.printf("%s ", event_name);

    switch (data->type) {
        case I2C_SENSOR_TASK: {
            const float_vec_3d_t* accle = &data->i2c.accle;
            Serial.printf("accle X %f Y %f Z %f ", accle->x, accle->y, accle->z);

            const float_vec_3d_t* gyro = &data->i2c.gyro;
            Serial.printf("gyro X %f Y %f Z %f ", gyro->x, gyro->y, gyro->z);

            Serial.printf("altitude %f", data->i2c.altitude);
            Serial.println();
            break;
        }
        case GPS_SENSOR_TASK: {
            Serial.printf("lat %f long %f alt %f", data->gps.lat, data->gps.lng, data->gps.alt);
            Serial.println();
            break;
        }
    }
}

void tsk_logger(void* p)
{
    logger_data_t buff;

    while (true) {
        if (xQueueReceive(logger_queue, &buff, portMAX_DELAY) == pdTRUE) {
            logger_data_to_ser(&buff);
        } else {
            log_serial("unable to rcv queue item");
        };
    }
}