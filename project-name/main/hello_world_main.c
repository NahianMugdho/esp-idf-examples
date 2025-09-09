#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define BLINK_GPIO 2   // আপনার ESP32 board-এর LED pin (সাধারণত GPIO2)

void app_main(void)
{
    // GPIO configure
    gpio_reset_pin(BLINK_GPIO);
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);

    int state = 0;
    while (1) {
        // Toggle LED
        gpio_set_level(BLINK_GPIO, state);
        printf("LED is now: %s\n", state ? "ON" : "OFF");

        state = !state;  // উল্টে দিন
        vTaskDelay(1000 / portTICK_PERIOD_MS); // 1 সেকেন্ড delay
    }
}
