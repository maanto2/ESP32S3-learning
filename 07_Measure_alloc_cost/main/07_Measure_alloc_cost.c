#include "esp_log.h"
#include "esp_heap_caps.h"
#include "esp_err.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"




static void allocater(char * label, size_t before)
{
    size_t now = esp_get_free_heap_size();
    ESP_LOGI("budget","%s consumed %lld", label, (long long)before - (long long)now);
}

void myTask(void* pvParameters)
{
    size_t before = (size_t)pvParameters;
    int size = 10;
    for (;;)
    {
        int *p = malloc(size * sizeof(int));
        vTaskDelay(pdMS_TO_TICKS(1000));
        allocater("in task", before);
        void *all[24];

    }
}

void app_main(void)
{
    size_t before = esp_get_free_heap_size();
    allocater("app_main start", before);

    xTaskCreate(myTask, "myTask", 2048, (void*)before, 5, NULL);
    allocater("after myTask creation", before);

}