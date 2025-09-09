// #include <stdio.h>

// #include "freertos/FreeRTOS.h"
// #include "freertos/task.h"
// #include "driver/gpio.h"
// #define LED_PIN GPIO_NUM_2 

//  void blink_task(void *pvParameter) {
//  gpio_pad_select_gpio(LED_PIN);
//  gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
//  while (1) {
//  gpio_set_level(LED_PIN, 1); // LED ON
//  vTaskDelay(1000 / portTICK_PERIOD_MS); // Delay for 1 second
//  gpio_set_level(LED_PIN, 0); // LED OFF
//  vTaskDelay(1000 / portTICK_PERIOD_MS); // Delay for 1 second
//  }
//  }

//   void app_main() {
//  xTaskCreate(&blink_task, "blink_task",
//  configMINIMAL_STACK_SIZE, NULL, 5, NULL);
//  }
#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED_PIN GPIO_NUM_2 

void blink_task(void *pvParameter) {
    // This line is redundant and causes an error. 
    // It should be removed.
    // gpio_pad_select_gpio(LED_PIN); 
    
    // This is the correct way to set the pin as an output.
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT); 

    while (1) {
        gpio_set_level(LED_PIN, 1); // LED ON
        vTaskDelay(1000 / portTICK_PERIOD_MS); // Delay for 1 second
        gpio_set_level(LED_PIN, 0); // LED OFF
        vTaskDelay(1000 / portTICK_PERIOD_MS); // Delay for 1 second
    }
}

void app_main() {
    xTaskCreate(&blink_task, "blink_task",
    configMINIMAL_STACK_SIZE, NULL, 5, NULL);
}