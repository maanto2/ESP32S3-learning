#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_log.h"
#include "esp_err.h"


void task1 (void *pvParameters)
{
     SemaphoreHandle_t mutex = (SemaphoreHandle_t) pvParameters;
     while(1)
     {
        if (xSemaphoreTake(mutex, portMAX_DELAY)==pdTRUE)
        {
            ESP_LOGI("Task1", "Mutex locked");
            for (int i =0 ; i<10; i++)
            {
                ESP_LOGI("Task1", "Iteration %d", i);
                vTaskDelay(pdMS_TO_TICKS(10));
            }
            xSemaphoreGive(mutex);
            ESP_LOGI("Task1", "Mutex released");
        }
/*         ESP_LOGI("Task1", "Running without mutex");
        for (int i =0 ; i<10; i++)
        {
            ESP_LOGI("Task1", "Iteration %d", i);
            vTaskDelay(pdMS_TO_TICKS(100));
        } */


     }
}

void task2 (void *pvParameters)
{
    SemaphoreHandle_t mutex = (SemaphoreHandle_t) pvParameters;
     while(1)
     {
        if (xSemaphoreTake(mutex, portMAX_DELAY)==pdTRUE)
        {
            ESP_LOGI("Task2", "Mutex locked");
            for (int i =0 ; i<10; i++)
            {
                ESP_LOGI("Task2", "Iteration %d", i);
                vTaskDelay(pdMS_TO_TICKS(10));
            }
            xSemaphoreGive(mutex);
            ESP_LOGI("Task2", "Mutex released");
            vTaskDelay(pdMS_TO_TICKS(10));
        }
/*        ESP_LOGI("Task2", "Running without mutex");
       for (int i =0 ; i<10; i++)
       {
           ESP_LOGI("Task2", "Iteration %d", i);
           vTaskDelay(pdMS_TO_TICKS(100));
       } */
     }
}


void task3 (void *pvParameters)
{
     while(1)
     {

        for (volatile int i =0 ; i<1000000; i++)
        {
            ESP_LOGI("Task3", "Iteration %d", i);
            vTaskDelay(pdMS_TO_TICKS(10));
        }

     }
}
void app_main(void)
{
    SemaphoreHandle_t mutex = xSemaphoreCreateMutex();
    if (mutex == NULL) {
        ESP_LOGE("APP_MAIN", "Failed to create mutex");
        return;
    }
    xTaskCreatePinnedToCore(task1, "task1", 2048, (void *)mutex, 2, NULL, 0);
    xTaskCreatePinnedToCore(task3, "task3", 2048, NULL, 4, NULL, 0);
    xTaskCreatePinnedToCore(task2, "task2", 2048, (void *)mutex, 8, NULL, 0);

}
