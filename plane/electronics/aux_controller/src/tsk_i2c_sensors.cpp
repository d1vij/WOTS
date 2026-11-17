#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Arduino.h>
#include <freertos/task.h>

#include "defs.h"
#include "tsk_i2c_sensor.h"

Adafruit_MPU6050 mpu;

void init_i2c() { 
    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL); 
    mpu.begin(I2C_ADDR_MPU6050, &Wire, I2C_ADDR_MPU6050);
}

void tsk_i2c_sensors(void* p)
{
    while (true) {

    }

    vTaskDelete(nullptr);
}