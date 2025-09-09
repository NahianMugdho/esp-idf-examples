#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"

#define BLINK_GPIO 2

// Queue handle (global)
QueueHandle_t xQueue;

// Task 1: LED Blink
void led_task(void *pvParameter) {
    gpio_reset_pin(BLINK_GPIO);
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);

    int state = 0;
    while (1) {
        state = !state;
        gpio_set_level(BLINK_GPIO, state);
        printf("LED: %s\n", state ? "ON" : "OFF");

        // send state to queue
        xQueueSend(xQueue, &state, portMAX_DELAY);

        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

// Task 2: UART Logger (read from queue)
void uart_task(void *pvParameter) {
    int rx_state;
    while (1) {
        if (xQueueReceive(xQueue, &rx_state, portMAX_DELAY)) {
            printf("UART Task received LED state: %s\n", rx_state ? "ON" : "OFF");
        }
    }
}

// Main entry
void app_main(void) {
    // Create queue (size = 5 elements, each element = sizeof(int))
    xQueue = xQueueCreate(5, sizeof(int));

    if (xQueue != NULL) {
        // Create two tasks
        xTaskCreate(&led_task, "led_task", 2048, NULL, 5, NULL);
        xTaskCreate(&uart_task, "uart_task", 2048, NULL, 6, NULL);
    } else {
        printf("Queue creation failed!\n");
    }
}
