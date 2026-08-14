#include <stdio.h>
#include "driver/uart.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "nvs_flash.h"


static const char *TAG = "WIFI";

#define UART_PORT UART_NUM_0
#define BUF_SIZE 1024

#define WIFI_SSID      "TIM-26562689"
#define WIFI_PASSWORD  "9SEcS94DGK7kbF3d4ESfu4D5"

static void wifi_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START)
    {
        ESP_ERROR_CHECK(esp_wifi_connect());
    }
    if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
    {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;

        printf("Wi-Fi connected!\n");
        printf("IP address: " IPSTR "\n", IP2STR(&event->ip_info.ip));
    }
}

void app_main(void)
{
    printf("Starting Wi-Fi application...\n");

    esp_err_t ret = nvs_flash_init();

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
        ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        printf("Erasing NVS...\n");
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }

    ESP_ERROR_CHECK(ret);

    printf("NVS initialized.\n");

    printf("Initializing network interface...\n");

    ESP_ERROR_CHECK(esp_netif_init());

    printf("Network interface initialized.\n");

    ESP_ERROR_CHECK(esp_event_loop_create_default());

    printf("Creating Wi-Fi station interface...\n");
    
    esp_netif_create_default_wifi_sta();
    
    printf("Wi-Fi station interface created.\n");
    
    printf("Initialization complete.\n");

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();

    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    printf("Wi-Fi driver initialized.\n");

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));

    wifi_config_t wifi_config = 
    {
        .sta = {
            .ssid = WIFI_SSID,
            .password = WIFI_PASSWORD,
        },
    };

    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));

    printf("Wi-Fi configuration set.\n");

    ESP_ERROR_CHECK(
        esp_event_handler_register(
            WIFI_EVENT,
            ESP_EVENT_ANY_ID,
            &wifi_event_handler,
            NULL
        )
    );

    ESP_ERROR_CHECK(
        esp_event_handler_register(
            IP_EVENT,
            IP_EVENT_STA_GOT_IP,
            &wifi_event_handler,
            NULL
        )
    );

    ESP_ERROR_CHECK(esp_wifi_start());

    printf("Wi-Fi started.\n");


}