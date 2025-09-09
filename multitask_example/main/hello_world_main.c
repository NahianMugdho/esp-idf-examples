#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void task1(void *pvParameters) {
    while (1) {
        printf("Task 1 (Low Priority)\n");
        vTaskDelay(1000 / portTICK_PERIOD_MS);  // 1 second delay
    }
}

void task2(void *pvParameters) {
    while (1) {
        printf("Task 2 (High Priority)\n");
        vTaskDelay(500 / portTICK_PERIOD_MS);   // 0.5 second delay
    }
}

void app_main(void) {
    // Task create: function, name, stack size, param, priority, handle
    xTaskCreate(task1, "Task 1", 2048, NULL, 1, NULL);  // priority 1
    xTaskCreate(task2, "Task 2", 2048, NULL, 2, NULL);  // priority 2 (higher)
}
