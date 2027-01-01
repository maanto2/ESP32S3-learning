#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_random.h"


void task1 (void *pvParameters)
{
     SemaphoreHandle_t semaphore_bin = (SemaphoreHandle_t) pvParameters;
     while(1)
     {
        if (xSemaphoreTake(semaphore_bin, portMAX_DELAY)==pdTRUE)
        {
            ESP_LOGI("Task1", "Semaphore taken");
            for (int i =0 ; i<10; i++)
            {
                ESP_LOGI("Task1", "Iteration %d", i);
            }
        }
     }
}

void task2 (void *pvParameters)
{
    SemaphoreHandle_t semaphore_bin = (SemaphoreHandle_t) pvParameters;
     while(1)
     {
        int number = esp_random() % 11;  // 0 through 10, inclusive
        if (number > 5)
        {
            ESP_LOGI("Task2", "Semaphore given, Number: %d", number);
            xSemaphoreGive(semaphore_bin);

        }
        else{
            ESP_LOGI("Task2", "Semaphore not given, Number: %d", number);
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}


void app_main(void)
{
    SemaphoreHandle_t semaphore_bin = xSemaphoreCreateBinary();
    if (semaphore_bin == NULL) {
        ESP_LOGE("APP_MAIN", "Failed to create semaphore");
        return;
    }
    xTaskCreatePinnedToCore(task1, "task1", 2048, (void *)semaphore_bin, 2, NULL, 0);
    xTaskCreatePinnedToCore(task2, "task2", 2048, (void *)semaphore_bin, 2, NULL, 0);

}
