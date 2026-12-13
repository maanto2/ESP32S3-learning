#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"


void myTask1(void* pvParameters)
{
    for (;;)
    {
        ESP_LOGI("myTask1", "Running");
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
    xTaskCreate(myTask1, "myTask1", 2048, NULL, 5, NULL);
    xTaskCreate(myTask2, "myTask2", 4096, NULL, 5, NULL);

    UBaseType_t  numTasks = uxTaskGetNumberOfTasks();
    TaskStatus_t tasks[20];
    UBaseType_t count = uxTaskGetSystemState(tasks, 20, NULL);

    ESP_LOGI("app_main", "Number of tasks: %u", (unsigned int)numTasks);
    if (count >0 )
    {
        for (UBaseType_t i = 0; i < count; i++)
        {
            ESP_LOGI("app_main", "Taskname : %s, Task Prio : %u, Water Mark : %u",
                 tasks[i].pcTaskName, (unsigned int)tasks[i].uxCurrentPriority, (unsigned int)tasks[i].usStackHighWaterMark);
        }
    }

}