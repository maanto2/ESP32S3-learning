#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "esp_err.h"

#define LED1_GPIO GPIO_NUM_42
#define LED2_GPIO GPIO_NUM_13

void blink_led1(void *pvParameter)
{

    ESP_ERROR_CHECK(gpio_set_direction(LED1_GPIO, GPIO_MODE_OUTPUT));
    ESP_ERROR_CHECK(gpio_set_level(LED1_GPIO, 0));
    while (1)
    {
      ESP_ERROR_CHECK(gpio_set_level(LED1_GPIO, 1));
      vTaskDelay(pdMS_TO_TICKS(500));
      ESP_ERROR_CHECK(gpio_set_level(LED1_GPIO, 0));
      vTaskDelay(pdMS_TO_TICKS(500));
    }

}

void blink_led2(void *pvParameter)
{

    ESP_ERROR_CHECK(gpio_set_direction(LED2_GPIO, GPIO_MODE_OUTPUT));
    ESP_ERROR_CHECK(gpio_set_level(LED2_GPIO, 0));
    while (1)
    {
      ESP_ERROR_CHECK(gpio_set_level(LED2_GPIO, 1));
      vTaskDelay(pdMS_TO_TICKS(1000));
      ESP_ERROR_CHECK(gpio_set_level(LED2_GPIO, 0));
      vTaskDelay(pdMS_TO_TICKS(1000));
    }

}

void app_main(void)
{
  xTaskCreatePinnedToCore(blink_led1, "blink_led1", 2048, NULL, 5, NULL,0);
  xTaskCreatePinnedToCore(blink_led2, "blink_led2", 2048, NULL, 5, NULL,1);
}