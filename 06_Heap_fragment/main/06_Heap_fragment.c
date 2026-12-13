#include "esp_log.h"
#include "esp_heap_caps.h"
#include "esp_err.h"


void app_main(void)
{


    size_t free_sram = heap_caps_get_free_size(MALLOC_CAP_8BIT);
    size_t largest_block = heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
    size_t low_water_mark = heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT);
    ESP_LOGI("HEAP", "Free SRAM before allocation: %zu", free_sram);
    ESP_LOGI("HEAP", "Largest free block before allocation: %zu", largest_block);
    ESP_LOGI("HEAP", "Low water mark before allocation: %zu", low_water_mark);
    void *allocated[24] = {0};
    size_t rand_val;
    for (int i= 0; i < 24; i++)
    {
        rand_val = 64 + (rand() % 1985);
        allocated[i] = heap_caps_malloc(rand_val, MALLOC_CAP_8BIT);

        if (allocated[i] == NULL){
            ESP_LOGI("HEAP", "Allocation failed");
        }

    }

    low_water_mark = heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT);
    ESP_LOGI("HEAP", "Low water mark after allocation: %zu", low_water_mark);
    for (int i = 2; i < 24; i+=3)
    {
        heap_caps_free(allocated[i]);
        allocated[i] = NULL;
    }

    free_sram = heap_caps_get_free_size(MALLOC_CAP_8BIT);
    largest_block = heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);

    ESP_LOGI("HEAP", "Free SRAM after allocation: %zu", free_sram);
    ESP_LOGI("HEAP", "Largest free block after allocation: %zu", largest_block);

    bool final_info;
    final_info = heap_caps_check_integrity_all(true);
    ESP_LOGI("HEAP", "Heap integrity check: %s", final_info? "PASSED" : "FAILED");

    for (int i = 0; i < 24; i++)
    {
        if (allocated[i] != NULL)
        {
            heap_caps_free(allocated[i]);
            allocated[i] = NULL;
        }
    }
    final_info = heap_caps_check_integrity_all(true);
    ESP_LOGI("HEAP", "Heap integrity check: %s", final_info? "PASSED" : "FAILED");
}