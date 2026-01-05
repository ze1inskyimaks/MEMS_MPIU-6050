//
// Created by autoh on 02.01.2026.
//

#ifndef MEMS_MPU_6050_ESP_C3_TCP_CLIENT_H
#define MEMS_MPU_6050_ESP_C3_TCP_CLIENT_H
#include <esp_err.h>

esp_err_t net_init(void);
int  net_get_socket(void);
bool net_is_connected(void);
void net_disconnect(void);
#endif //MEMS_MPU_6050_ESP_C3_TCP_CLIENT_H