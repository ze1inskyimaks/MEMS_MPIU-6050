//
// Created by autoh on 30.12.2025.
//

#ifndef MEMS_MPU_6050_ESP_C3_MEMS_H
#define MEMS_MPU_6050_ESP_C3_MEMS_H
#include <esp_err.h>
#include <mpu6050.h>

typedef struct {
    mpu6050_dev_t dev;
    float temp;
    mpu6050_acceleration_t accel;
    mpu6050_rotation_t rotation;
} mems_data_t;

esp_err_t mems_init(mems_data_t *mems_data);
esp_err_t mems_read(mems_data_t *mems_data);

#endif //MEMS_MPU_6050_ESP_C3_MEMS_H