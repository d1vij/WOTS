#include "tsk_gps.h"

#include <Arduino.h>
#include <TinyGPSPlus.h>
#include <freertos/task.h>

#include "defs.h"
#include "logger.h"

static TinyGPSPlus gps;
static HardwareSerial gpsSerial(2);

void tsk_gps(void*)
{
    while (true) {
        // Serial.printf("chars %lu  ok %lu  bad %lu  sats %u valid %d\n", gps.charsProcessed(),
        //               gps.passedChecksum(), gps.failedChecksum(), gps.satellites.value(),
        //               gps.satellites.isValid());
        bool updated = false;

        while (gpsSerial.available()) {
            auto read = gpsSerial.read();
            // Serial.write(read);
            if (gps.encode(read)) {
                updated = true;
            }
        }

        if (updated && gps.location.isValid() && gps.location.isUpdated()) {
            logger_data_t data = {};
            data.ts = millis();
            data.type = LOG_EVENT_TYPE::GPS_SENSOR_TASK;

            data.gps.lat = gps.location.lat();
            data.gps.lng = gps.location.lng();
            data.gps.alt = gps.altitude.meters();

            log_telemetry(data);
        }

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void init_gps()
{
    gpsSerial.setRxBufferSize(1024);
    gpsSerial.begin(9600, SERIAL_8N1, PIN_GPS_RX, PIN_GPS_TX);
    xTaskCreatePinnedToCore(tsk_gps, "gps", 4096, nullptr, 1, nullptr, APP_CPU_NUM);
}