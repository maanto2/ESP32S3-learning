#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_random.h"

#define LED1_GPIO GPIO_NUM_42
//#define LED2_GPIO GPIO_NUM_13

typedef enum {
    TASK_ACTIVE,
    TASK_SUSPENDED,
    TASK_DELETED
} task_state_t;

void blink_led1(void *pvParameter)
{

    while (1)
    {
      ESP_ERROR_CHECK(gpio_set_level(LED1_GPIO, 1));
      vTaskDelay(pdMS_TO_TICKS(500));
      ESP_ERROR_CHECK(gpio_set_level(LED1_GPIO, 0));
      vTaskDelay(pdMS_TO_TICKS(500));
    }

}


void app_main(void)
{
    ESP_ERROR_CHECK(gpio_set_direction(LED1_GPIO, GPIO_MODE_OUTPUT));
    ESP_ERROR_CHECK(gpio_set_level(LED1_GPIO, 0));
    TaskHandle_t xHandle_1 = NULL;
    uint32_t number = 0;
    task_state_t task_state = TASK_ACTIVE;

    if (xTaskCreatePinnedToCore(blink_led1, "blink_led1", 2048, NULL, 5, &xHandle_1,0) != pdPASS)
     {
         ESP_LOGE("ERROR", "Failed to create blink_led1 task");
         return;
     }
    while(1)
    {
        number = esp_random() % 11;  // 0 through 10, inclusive
        if (number == 0 && task_state == TASK_ACTIVE)
        {

            ESP_LOGI("INFO", "Suspending task because number is 0");
            vTaskSuspend(xHandle_1);
            task_state = TASK_SUSPENDED;
            ESP_ERROR_CHECK(gpio_set_level(LED1_GPIO, 0));
        }
        else if (number == 10 && (task_state == TASK_ACTIVE || task_state == TASK_SUSPENDED))
        {
            ESP_LOGI("INFO", "Deleteing task because number is 10");
            vTaskDelete(xHandle_1);
            xHandle_1 = NULL;
            task_state = TASK_DELETED;
            ESP_ERROR_CHECK(gpio_set_level(LED1_GPIO, 0));
        }
        else
        {
            if (task_state == TASK_ACTIVE)
            {
                ESP_LOGI("INFO", "Task is active, doing nothing");
            }
            else if (task_state == TASK_SUSPENDED)
            {
                ESP_LOGI("INFO", "Resuming suspended task");
                vTaskResume(xHandle_1);
                task_state = TASK_ACTIVE;
            }
            else
            {
                ESP_LOGI("INFO", "Task is not active,  creating again");
                if (xTaskCreatePinnedToCore(blink_led1, "blink_led1", 2048, NULL, 5, &xHandle_1,0) != pdPASS)
                {
                    ESP_LOGE("ERROR", "Failed to create blink_led1 task");
                    return;
                }
                task_state = TASK_ACTIVE;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }


}
