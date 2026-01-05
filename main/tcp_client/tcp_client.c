
#include "tcp_client.h"
#include "esp_log.h"
#include "lwip/sockets.h"
#include "lwip/netdb.h"

#define SERVER_HOST "192.168.0.106"
#define SERVER_PORT 1234

static const char *TAG = "TCP_CLIENT";
static int tcp_socket = -1;
static bool tcp_connected = false;

esp_err_t net_init(void)
{
    if (tcp_connected) {
        return ESP_OK;
    }

    struct addrinfo hints = {
        .ai_family = AF_INET,
        .ai_socktype = SOCK_STREAM
    };

    struct addrinfo *res;
    if (getaddrinfo(SERVER_HOST, NULL, &hints, &res) != 0) {
        ESP_LOGE(TAG, "DNS failed");
        return ESP_FAIL;
    }

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port   = htons(SERVER_PORT),
        .sin_addr   =
            ((struct sockaddr_in *)res->ai_addr)->sin_addr
    };

    freeaddrinfo(res);

    tcp_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_IP);
    if (tcp_socket < 0) {
        ESP_LOGE(TAG, "Socket create failed");
        return ESP_FAIL;
    }

    if (connect(tcp_socket,
        (struct sockaddr *)&addr,
        sizeof(addr)) != 0) {
        ESP_LOGE(TAG, "Connect failed");
        close(tcp_socket);
        tcp_socket = -1;
        return ESP_FAIL;
        }

    tcp_connected = true;
    ESP_LOGI(TAG, "Network ready");
    return ESP_OK;
}

int net_get_socket(void)
{
    return tcp_socket;
}

bool net_is_connected(void)
{
    return tcp_connected;
}

void net_disconnect(void)
{
    if (tcp_socket >= 0) {
        close(tcp_socket);
        tcp_socket = -1;
    }
    tcp_connected = false;
}