#include "esp_timer.h"
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

TaskHandle_t xHandle = NULL;
void my_busy_task( void * pvParameters )
        {
            configASSERT( ( ( uint32_t ) pvParameters ) == 1 );

            for( ;; )
            {
                int64_t before_busy = esp_timer_get_time();
                while (esp_timer_get_time() - before_busy < 100000) { }   // 50 ms of busy work
                vTaskDelay(pdMS_TO_TICKS(100));
                int64_t after_busy = esp_timer_get_time();
                ESP_LOGI("e02", "busy_time_us=%lld", after_busy - before_busy);
            }
        }


void app_main(void)
{
    TickType_t previous = xTaskGetTickCount();
    int64_t start = esp_timer_get_time();
    int64_t last_wake = start;

    xTaskCreatePinnedToCore(my_busy_task, "busy", 2048, (void *) 1, 10, &xHandle, 0);
    while (1)
    {
        vTaskDelayUntil(&previous, pdMS_TO_TICKS(1000));
        ESP_LOGI("e02", "period_us=%lld, tick=%lu",
            esp_timer_get_time()-start,
        (xTaskGetTickCount()%1000000));

        int64_t before_loop = esp_timer_get_time();
        for (volatile int i = 0; i < 1000000; i++);
        int64_t after_loop = esp_timer_get_time();
        ESP_LOGI("e02", "loop_time_us=%lld", after_loop - before_loop);


        last_wake = after_loop;

    }
}
