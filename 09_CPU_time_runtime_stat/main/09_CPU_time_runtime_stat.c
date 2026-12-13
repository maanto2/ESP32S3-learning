#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

TaskHandle_t myTask1Handle = NULL;
TaskHandle_t myTask2Handle = NULL;

void myTask1(void* pvParameters)
{

    static char pcWriteBuffer[1024];
    for (;;)
    {
        ESP_LOGI("myTask1", "Running");
        vTaskGetRunTimeStats(pcWriteBuffer);
        ESP_LOGI("myTask1", "Run Time Stats:\n%s", pcWriteBuffer);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void myTask2(void* pvParameters)
{
    for (;;)
    {
        ESP_LOGI("myTask2", "Running");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    xTaskCreate(myTask1, "myTask1", 2048, NULL, 1, &myTask1Handle);
    xTaskCreatePinnedToCore(myTask2, "myTask2", 2048, NULL, 10, &myTask2Handle, 1);
    TaskStatus_t myTask1Status;
    TaskStatus_t myTask2Status;

    vTaskGetInfo(myTask1Handle, &myTask1Status, pdTRUE, eInvalid);
    vTaskGetInfo(myTask2Handle, &myTask2Status, pdTRUE, eInvalid);

    ESP_LOGI("myTask1", "Task1 State: %d", myTask1Status.eCurrentState);
    ESP_LOGI("myTask2", "Task2 State: %d", myTask2Status.eCurrentState);

}