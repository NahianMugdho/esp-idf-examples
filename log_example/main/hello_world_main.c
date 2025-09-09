#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "MAIN";   // log tag

void app_main(void)
{
    ESP_LOGI(TAG, "Application started ✅");

    int counter = 0;
    while (1) {
        ESP_LOGI(TAG, "Loop count: %d", counter);

        if (counter % 5 == 0) {
            ESP_LOGW(TAG, "Counter is multiple of 5!");
        }

        if (counter == 10) {
            ESP_LOGE(TAG, "Counter reached 10! Example error.");
        }

        counter++;
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}


// ESP_LOGE(TAG, "Error message");    // Error (সবচেয়ে important)
// ESP_LOGW(TAG, "Warning message");  // Warning
// ESP_LOGI(TAG, "Info message");     // General info
// ESP_LOGD(TAG, "Debug message");    // Debugging details
// ESP_LOGV(TAG, "Verbose message");  // সবচেয়ে detailed
