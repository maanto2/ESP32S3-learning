#include "esp_log.h"
#include "esp_heap_caps.h"
#include "esp_err.h"


void app_main(void)
{
    size_t total_sram_8bit = heap_caps_get_total_size(MALLOC_CAP_8BIT);
    size_t total_sram_32bit = heap_caps_get_total_size(MALLOC_CAP_32BIT);

    size_t free_sram_8bit = heap_caps_get_free_size(MALLOC_CAP_8BIT);
    size_t free_sram_32bit = heap_caps_get_free_size(MALLOC_CAP_32BIT);
    size_t dma_sram = heap_caps_get_free_size(MALLOC_CAP_DMA);

    size_t both = heap_caps_get_free_size(MALLOC_CAP_8BIT | MALLOC_CAP_32BIT);

    ESP_LOGI("SRAM", "Total SRAM 8-bit: %zu", total_sram_8bit);
    ESP_LOGI("SRAM", "Total SRAM 32-bit: %zu", total_sram_32bit);
    ESP_LOGI("SRAM", "Free SRAM 8-bit: %zu", free_sram_8bit);
    ESP_LOGI("SRAM", "Free SRAM 32-bit: %zu", free_sram_32bit);
    ESP_LOGI("SRAM", "Free SRAM both: %zu", both);
    ESP_LOGI("SRAM", "Free SRAM DMA: %zu", dma_sram);

    void *allocated = heap_caps_malloc(4096, MALLOC_CAP_8BIT);
    if (allocated == NULL){
        ESP_LOGI("SRAM", "Allocation failed");
    }
    both = heap_caps_get_free_size(MALLOC_CAP_8BIT | MALLOC_CAP_32BIT);
    ESP_LOGI("SRAM", "Free SRAM both after malloc: %zu", both);

    free(allocated);
}

