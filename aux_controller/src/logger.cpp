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

    xTaskCreatePinnedToCore(tsk_logger, "logger", (4096 + MAX_LOG_MSG_LEN), nullptr, 1, nullptr,
                            APP_CPU_NUM);
    log_serial("successfully initialized logger queue");
}

BaseType_t log(logger_data_t data, TickType_t ticks_to_wait)
{
    BaseType_t status = xQueueSend(logger_queue, &data, ticks_to_wait);
    if (status == errQUEUE_FULL) {
        char buff[96];
        // this wont be logged to sd card, since the log queue is already full
        snprintf(buff, sizeof(buff), "unable to log metric sent at %lu cause the queue is full",
                 (unsigned long)data.ts);
        log_serial(buff);
    }
    return status;
}

void log_serial(const char* msg)
{
    logger_data_t data = {};
    data.ts = millis();
    data.type = LogType::LOG;
    strncpy(data.log.msg, msg, MAX_LOG_MSG_LEN - 1);
    data.log.msg[MAX_LOG_MSG_LEN - 1] = '\0';

    log(data);
}

void log_err(const char* msg)
{
    logger_data_t data = {};
    data.ts = millis();
    data.type = LogType::ERR;
    strncpy(data.log.msg, msg, MAX_LOG_MSG_LEN - 1);
    data.log.msg[MAX_LOG_MSG_LEN - 1] = '\0';
    
    log(data);
}

void tsk_logger(void* p)
{
    logger_data_t data;
    char data_enc[MAX_LOG_MSG_LEN];

    while (true) {
        if (xQueueReceive(logger_queue, &data, portMAX_DELAY) == pdTRUE) {
            encode_log_data(&data, data_enc, MAX_LOG_MSG_LEN);
        } else {
            log_serial("unable to rcv queue item");
        };
    }
}

/**
 * returns number of bytes written to buffer
 */
size_t encode_log_data(const logger_data_t* data, char* buffer, size_t buffer_size)
{
    snprintf(buffer, buffer_size, "%lu %d", (unsigned long)data->ts, data->type);

    switch(data->type)
    {
        /**
         * Data is formatted as
         * accn_x accn_y accn_z gyro_x gyro_y gyro_z temp altitude
         */
        case LogType::I2C: {
            const float_vec_3d_t* accle = &data->i2c.accle;
            const float_vec_3d_t* gyro = &data->i2c.gyro;

            // clang-format off
            return snprintf(buffer, buffer_size,
                            "%s "
                            "%f %f %f "
                            "%f %f %f "
                            "%.2f "
                            "%.2f\n",
                            buffer, 
                            accle->x, accle->y, accle->z,
                            gyro->x, gyro->y, gyro->z,
                            data->i2c.temp,
                            data->i2c.altitude);
            // clang-format on
        }

        /**
         * Data is formatted as
         * latitude longitude altitude
         */
        case LogType::GPS: {
            return snprintf(buffer, buffer_size, "%s %f %f %.2f\n", buffer, data->gps.lat,
                            data->gps.lng, data->gps.alt);
        }

        /**
         * Data is formatted as
         * msg
         */
        case LogType::LOG:
        case LogType::ERR: {
            return snprintf(buffer, buffer_size, "%s %s\n", buffer, data->log.msg);
        }

        default: {
            return snprintf(buffer, buffer_size, "%s unknown reading type\n", buffer);
        }
    }
}