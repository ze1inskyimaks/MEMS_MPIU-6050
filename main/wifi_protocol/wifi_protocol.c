#include "wifi_protocol.h"

#include <esp_ota_ops.h>
#include <mqtt_client.h>
#include <nvs_flash.h>
#include <string.h>
#include <stdlib.h>
#include <sys/param.h>

#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_netif.h"

#define DEFAULT_SCAN_LIST_SIZE 10
#define WIFI_RECONNECT_DELAY_MS 30000

static wifi_protocol_config_t wifi_config = {0};
static EventGroupHandle_t wifi_event_group;
const int CONNECTED_BIT = BIT0;
static esp_netif_t *sta_netif = NULL;

static const char *TAG = "wifi";
static TimerHandle_t wifi_reconnect_timer;

static void wifi_reconnect_timer_cb(TimerHandle_t xTimer);

static void event_handler(void* arg, esp_event_base_t event_base,
                                int32_t event_id, void* event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        xTimerStart(wifi_reconnect_timer, 0);
        esp_wifi_connect();
    } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        ESP_LOGW(TAG, "WiFi disconnected");
        xEventGroupClearBits(wifi_event_group, CONNECTED_BIT);

        if (xTimerIsTimerActive(wifi_reconnect_timer) == pdFALSE) {
            xTimerStart(wifi_reconnect_timer, 0);
        }
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        ESP_LOGI(TAG, "got ip:" IPSTR, IP2STR(&event->ip_info.ip));
        xEventGroupSetBits(wifi_event_group, CONNECTED_BIT);

        if (xTimerIsTimerActive(wifi_reconnect_timer)) {
            xTimerStop(wifi_reconnect_timer, 0);
        }
    }
}

esp_err_t wifi_config_init(wifi_protocol_config_t *config) {
    if (config == NULL) {
        ESP_LOGE(TAG, "config is null");
        return ESP_ERR_INVALID_ARG;
    }

    wifi_config = *config;

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_ERROR_CHECK(esp_netif_init());
    wifi_event_group = xEventGroupCreate();
    if (wifi_event_group == NULL) {
        ESP_LOGE(TAG, "Failed to create event group");
        return ESP_FAIL;
    }

    wifi_reconnect_timer = xTimerCreate(
        "wifi_reconnect_timer",
        pdMS_TO_TICKS(WIFI_RECONNECT_DELAY_MS),
        pdFALSE,
        NULL,
        wifi_reconnect_timer_cb
    );

    if (wifi_reconnect_timer == NULL) {
        ESP_LOGE(TAG, "Failed to create WiFi reconnect timer");
        return ESP_FAIL;
    }
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    sta_netif = esp_netif_create_default_wifi_sta();
    assert(sta_netif);

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK( esp_wifi_init(&cfg) );
    ESP_ERROR_CHECK( esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL) );
    ESP_ERROR_CHECK( esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &event_handler, NULL) );
    ESP_ERROR_CHECK( esp_wifi_set_storage(WIFI_STORAGE_RAM) );

    wifi_config_t wifi_config_non_protocol = {0};
    strncpy((char *)wifi_config_non_protocol.sta.ssid, config->wifi_ssid, sizeof(wifi_config_non_protocol.sta.ssid));
    strncpy((char *)wifi_config_non_protocol.sta.password, config->wifi_password, sizeof(wifi_config_non_protocol.sta.password));

    ESP_LOGI(TAG, "Setting WiFi configuration SSID %s...", wifi_config_non_protocol.sta.ssid);
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config_non_protocol));

    ESP_ERROR_CHECK(esp_wifi_start());

    return ESP_OK;
}

bool wifi_is_connected(void) {
    return (xEventGroupGetBits(wifi_event_group) & CONNECTED_BIT) != 0;
}

static void wifi_reconnect_timer_cb(TimerHandle_t xTimer)
{
    ESP_LOGI(TAG, "Retrying WiFi connection...");
    esp_wifi_connect();
}