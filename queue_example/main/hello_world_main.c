#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

QueueHandle_t xQueue;

void sender_task(void *pvParameters) {
    int count = 0;
    while (1) {
        printf("Sender: sending %d\n", count);
        xQueueSend(xQueue, &count, portMAX_DELAY);
        count++;
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void receiver_task(void *pvParameters) {
    int rxInt;
    while (1) {
        if (xQueueReceive(xQueue, &rxInt, portMAX_DELAY)) {
            printf("Receiver: got %d\n", rxInt);
        }
    }
}

void app_main(void) {
    // Queue তৈরি (capacity 5, প্রতিটি item int)
    xQueue = xQueueCreate(5, sizeof(int));

    if (xQueue != NULL) {
        xTaskCreate(sender_task, "Sender", 2048, NULL, 2, NULL);
        xTaskCreate(receiver_task, "Receiver", 2048, NULL, 1, NULL);
    }
}
