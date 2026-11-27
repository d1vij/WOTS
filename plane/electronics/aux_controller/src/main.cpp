#include <Arduino.h>
#include <freertos/task.h>

#include "defs.h"
#include "logger.h"
#include "tsk_i2c_sensors.h"

void setup()
{
    Serial.begin(115200);
    init_logger();
    init_i2c_sensors();

    tone(PIN_BUZZER, 440, 300);
}

void loop() {}