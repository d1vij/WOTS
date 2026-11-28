#include <Arduino.h>
#include <freertos/task.h>

#include "defs.h"
#include "logger.h"
#include "tsk_gps.h"
#include "tsk_i2c_sensors.h"
#include "sd_card.h"

void setup()
{
    Serial.begin(115200);

    init_logger();
    // init_sd_card();
    init_i2c_sensors();
    init_gps();

    tone(PIN_BUZZER, 440, 300);
}

void loop() {}