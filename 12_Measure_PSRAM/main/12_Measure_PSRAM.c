#include <stdio.h>
#include "esp_log.h"
#include "esp_heap_caps.h"
#include "esp_err.h"
#include "esp_psram.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"

void mytask_psram(void *pvParameter)
{



 while (1) {


    int *psram_ptr = heap_caps_malloc(128000, MALLOC_CAP_SPIRAM);
    int64_t now = esp_timer_get_time();
    int64_t sum = 0;
    for (int i = 0; i < 128000 / sizeof(int); i++) {
        psram_ptr[i] = i;
        sum += psram_ptr[i];
        }
    int64_t elapsed = esp_timer_get_time() - now;
    ESP_LOGI("PSRAM", "Elapsed time in psram: %lld us", elapsed);
    ESP_LOGI("PSRAM", "Adress pointer = %p, in PSRAM :%d", psram_ptr, esp_ptr_external_ram(psram_ptr));
    heap_caps_free(psram_ptr);

    vTaskDelay (pdMS_TO_TICKS(1000));
 }
}

void mytask_dram(void *pvParameter)
{


    while (1) {

        int *dram_ptr   = heap_caps_malloc(128000, MALLOC_CAP_INTERNAL| MALLOC_CAP_8BIT);
        int64_t now = esp_timer_get_time();
        int64_t sum = 0;
        for (int i = 0; i < 128000 / sizeof(int); i++) {
            dram_ptr[i] = i;
            sum += dram_ptr[i];
        }
        int64_t elapsed = esp_timer_get_time() - now;
        ESP_LOGI("DRAM", "Elapsed time in dram: %lld us", elapsed);
        ESP_LOGI("DRAM", "Adress pointer = %p, in DRAM :%d", dram_ptr, esp_ptr_external_ram(dram_ptr));
        heap_caps_free(dram_ptr);

        vTaskDelay (pdMS_TO_TICKS(500));
    }
}



void app_main(void)
{

size_t psram_size = heap_caps_get_total_size(MALLOC_CAP_SPIRAM);
ESP_LOGI("PSRAM", "Total PSRAM size: %zu bytes", psram_size);

bool psram_ini = esp_psram_is_initialized();
    if (psram_ini) {
        ESP_LOGI("PSRAM", "PSRAM is initialized");
        void *psram_ptr = heap_caps_malloc(2048, MALLOC_CAP_SPIRAM);
        if (psram_ptr) {
            ESP_LOGI("PSRAM", "Successfully allocated 2048 bytes in PSRAM");
        } else {
            ESP_LOGE("PSRAM", "Failed to allocate 2048 bytes in PSRAM");
        }
        heap_caps_free(psram_ptr);
    } else {
        ESP_LOGI("PSRAM", "PSRAM is not initialized");
    }


    xTaskCreate(mytask_psram, "Psram Task", 2048, NULL, 5, NULL);
    xTaskCreate(mytask_dram, "Dram Task", 2048, NULL, 5, NULL);
}