#include "tsk_i2c_sensors.h"

#include <Adafruit_BMP280.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Arduino.h>
#include <freertos/task.h>

#include "defs.h"
#include "logger.h"

Adafruit_MPU6050 mpu;
Adafruit_BMP280 bmp(&Wire);

static float ground_pressure;

static void tsk_i2c_sensors(void* p)
{
    sensors_event_t accel, gyro, temp;
    TickType_t last_tick = xTaskGetTickCount();

    while (true) {
        logger_data_t data = {};

        data.ts = millis();
        data.type = LogType::I2C;

        // TODO: uncomment once i get a working mpu6050 module
        /*         mpu.getEvent(&accel, &gyro, &temp);

                data.i2c.accle.x = accel.acceleration.x;
                data.i2c.accle.y = accel.acceleration.y;
                data.i2c.accle.z = accel.acceleration.z;

                data.i2c.gyro.x = gyro.gyro.x;
                data.i2c.gyro.y = gyro.gyro.y;
                data.i2c.gyro.z = gyro.gyro.z;

                data.i2c.temp = temp.temperature;
         */
        data.i2c.altitude = bmp.readAltitude(ground_pressure);
        log(data);

        xTaskDelayUntil(&last_tick, pdMS_TO_TICKS(20));  // 50Hz in sync with mpu's rate
    }

    vTaskDelete(nullptr);
}

void init_i2c_sensors()
{
    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);

    // NOTE: this will fail cuz my ahh burned the only mpu6050 that i had
    if (!mpu.begin(I2C_ADDR_MPU6050, &Wire)) {
        log_serial("Unable to init MPU6050");
        // abort();
    };

    if (!bmp.begin(I2C_ADDR_BMP280)) {
        log_serial("Unable to init BMP280");
        abort();
    };

    // mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    // mpu.setFilterBandwidth(MPU6050_BAND_44_HZ);
    // mpu.setAccelerometerRange(MPU6050_RANGE_8_G);

    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                    Adafruit_BMP280::SAMPLING_X2,  // temp
                    Adafruit_BMP280::SAMPLING_X4,  // pressure
                    Adafruit_BMP280::FILTER_X4, Adafruit_BMP280::STANDBY_MS_1);

    float sum = 0;

    // get average readings to filter out noise at boot
    for (int i = 0; i < 20; i++) {
        sum += bmp.readPressure();
        vTaskDelay(pdMS_TO_TICKS(20));
    }

    ground_pressure = (sum / 20.0f) / 100.0f;  // divide by 100 to convert pa to hpa

    xTaskCreatePinnedToCore(tsk_i2c_sensors, "i2c sensors", 4096, nullptr, 1, nullptr, APP_CPU_NUM);
}
