#include <Arduino.h>
#include <freertos/task.h>

#include "defs.h"
#include "logger.h"
#include "tsk_i2c_sensors.h"
#include "tsk_gps.h"

void setup()
{
    Serial.begin(115200);
    init_logger();
    init_i2c_sensors();
    init_gps();

    tone(PIN_BUZZER, 440, 300);
}

void loop() {}