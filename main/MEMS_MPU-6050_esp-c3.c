#include <esp_log.h>
#include <i2cdev.h>
#include <tcp_client.h>
#include <mems.h>
#include <nvs_flash.h>
#include <wifi_protocol.h>
#include <lwip/sockets.h>

static const char *TAG = "MEMS";

static mems_data_t mems_data = {0};
static wifi_protocol_config_t mqtt_and_wifi_config = {
    .wifi_ssid = "nagirna",
    .wifi_password = "123456789",
};

void app_main(void)
{
    ESP_ERROR_CHECK(wifi_config_init(&mqtt_and_wifi_config));

    ESP_ERROR_CHECK(i2cdev_init());
    ESP_ERROR_CHECK(mems_init(&mems_data));

    while (1) {
        if (wifi_is_connected() && !net_is_connected()) {
            ESP_LOGI(TAG, "Trying to init TCP...");
            net_init();
        }

        if (!wifi_is_connected() && net_is_connected()) {
            ESP_LOGW(TAG, "WiFi lost, closing TCP");
            net_disconnect();
        }

        if (wifi_is_connected() && net_is_connected()) {

            if (mems_read(&mems_data) == ESP_OK) {

                int sock = net_get_socket();
                if (sock < 0) {
                    net_disconnect();
                    continue;
                }

                char tx_buf[128];

                int len = snprintf(tx_buf, sizeof(tx_buf),
                    "{\"ax\":%.4f,\"ay\":%.4f,\"az\":%.4f,"
                    "\"gx\":%.4f,\"gy\":%.4f,\"gz\":%.4f,"
                    "\"t\":%.1f}\n",
                    mems_data.accel.x, mems_data.accel.y, mems_data.accel.z,
                    mems_data.rotation.x, mems_data.rotation.y, mems_data.rotation.z,
                    mems_data.temp
                );

                int ret = send(sock, tx_buf, len, 0);

                if (ret < 0) {
                    ESP_LOGE(TAG, "Send failed, TCP disconnected");
                    net_disconnect();
                }
            }
        }
        else {
            if (mems_read(&mems_data) == ESP_OK) {
                ESP_LOGI(TAG, "Serial connection!");
            }
        }

        ESP_LOGI(TAG, "**********************************************************************");
        ESP_LOGI(TAG, "Acceleration: x=%.4f   y=%.4f   z=%.4f", mems_data.accel.x, mems_data.accel.y, mems_data.accel.z);
        ESP_LOGI(TAG, "Rotation:     x=%.4f   y=%.4f   z=%.4f", mems_data.rotation.x, mems_data.rotation.y, mems_data.rotation.z);
        ESP_LOGI(TAG, "Temperature:  %.1f", mems_data.temp);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
