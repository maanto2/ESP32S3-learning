#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/temperature_sensor.h"

void myTask(void* pvParameters)
{
    for (;;)
    {
        ESP_LOGI("myTask", "Running");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void)
{
    xTaskCreate(myTask, "myTask", 2048, NULL, 1, NULL);
}

