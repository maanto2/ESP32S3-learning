#include "esp_log.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_heap_caps.h"


void app_main(void)
{
    size_t free_heap = heap_caps_get_free_size(MALLOC_CAP_DEFAULT);
    size_t min_free_heap = heap_caps_get_minimum_free_size(MALLOC_CAP_DEFAULT);
    size_t largest_free_block = heap_caps_get_largest_free_block(MALLOC_CAP_DEFAULT);
    size_t total_heap = heap_caps_get_total_size(MALLOC_CAP_DEFAULT);

    ESP_LOGI("HEAP_MEMORY", "Free heap size: %u bytes", free_heap);
    ESP_LOGI("HEAP_MEMORY", "Minimum free heap size: %u bytes", min_free_heap);
    ESP_LOGI("HEAP_MEMORY", "Largest free block: %u bytes", largest_free_block);
    ESP_LOGI("HEAP_MEMORY", "Total heap size: %u bytes", total_heap);
}