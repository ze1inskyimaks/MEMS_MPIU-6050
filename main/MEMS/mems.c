//
// Created by autoh on 30.12.2025.
//

#include "mems.h"

#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_err.h>
#include <esp_log.h>
#include <mpu6050.h>

#define I2C_ADDRESS_LOW     0x68
#define I2C_ADDRESS_HIGH    0x69
#define I2C_MASTER_SDA      1
#define I2C_MASTER_SCL      0

static const char *TAG = "MEMS";

esp_err_t mems_init(mems_data_t *mems_data) {

    ESP_ERROR_CHECK(mpu6050_init_desc(&mems_data->dev, I2C_ADDRESS_LOW, 0, I2C_MASTER_SDA, I2C_MASTER_SCL));

    while (1)
    {
        esp_err_t res = i2c_dev_probe(&mems_data->dev.i2c_dev, I2C_DEV_WRITE);
        if (res == ESP_OK)
        {
            ESP_LOGI(TAG, "Found MPU60x0 device");
            break;
        }
        ESP_LOGE(TAG, "MPU60x0 not found");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    ESP_ERROR_CHECK(mpu6050_init(&mems_data->dev));

    ESP_LOGI(TAG, "Accel range: %d", mems_data->dev.ranges.accel);
    ESP_LOGI(TAG, "Gyro range:  %d", mems_data->dev.ranges.gyro);

    return ESP_OK;
}

esp_err_t mems_read(mems_data_t *mems_data) {
    ESP_ERROR_CHECK(mpu6050_get_temperature(&mems_data->dev, &mems_data->temp));
    ESP_ERROR_CHECK(mpu6050_get_motion(&mems_data->dev, &mems_data->accel, &mems_data->rotation));

    /*ESP_LOGI(TAG, "**********************************************************************");
    ESP_LOGI(TAG, "Acceleration: x=%.4f   y=%.4f   z=%.4f", mems_data->accel.x, mems_data->accel.y, mems_data->accel.z);
    ESP_LOGI(TAG, "Rotation:     x=%.4f   y=%.4f   z=%.4f", mems_data->rotation.x, mems_data->rotation.y, mems_data->rotation.z);
    ESP_LOGI(TAG, "Temperature:  %.1f", mems_data->temp);*/

    return ESP_OK;
}
