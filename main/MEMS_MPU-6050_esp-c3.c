#include <esp_log.h>
#include <i2cdev.h>
#include <tcp_client.h>
#include <mems.h>
#include <nvs_flash.h>
#include <wifi_protocol.h>

static const char *TAG = "MEMS";

static mems_data_t mems_data = {0};
static wifi_protocol_config_t mqtt_and_wifi_config = {
    .wifi_ssid = "nagirna",
    .wifi_password = "123456789",
};

void app_main(void)
{
    //ESP_ERROR_CHECK(nvs_flash_init());

    ESP_ERROR_CHECK(wifi_config_init(&mqtt_and_wifi_config));

    ESP_ERROR_CHECK(i2cdev_init());
    ESP_ERROR_CHECK(mems_init(&mems_data));

    while (1) {
        mems_read(&mems_data);

        ESP_LOGI(TAG, "**********************************************************************");
        ESP_LOGI(TAG, "Acceleration: x=%.4f   y=%.4f   z=%.4f", mems_data.accel.x, mems_data.accel.y, mems_data.accel.z);
        ESP_LOGI(TAG, "Rotation:     x=%.4f   y=%.4f   z=%.4f", mems_data.rotation.x, mems_data.rotation.y, mems_data.rotation.z);
        ESP_LOGI(TAG, "Temperature:  %.1f", mems_data.temp);

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
