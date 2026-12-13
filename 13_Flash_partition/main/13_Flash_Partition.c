#include "stdio.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_flash.h"
#include "esp_err.h"
#include "esp_partition.h"



void app_main(void)
{
   esp_flash_t *chip =esp_flash_default_chip;
   uint32_t out_size;
   esp_err_t err = esp_flash_init(chip);
   if (err != ESP_OK) {
       ESP_LOGE("FLASH", "Failed to initialize flash");
       return;
   }
   esp_err_t value  = esp_flash_get_size(chip, &out_size);

   if (value == ESP_OK) {
       ESP_LOGI("FLASH", "Flash size: %lu", out_size);
   } else {
       ESP_LOGE("FLASH", "Failed to get flash size");
   }

esp_partition_iterator_t it =
    esp_partition_find(ESP_PARTITION_TYPE_ANY, ESP_PARTITION_SUBTYPE_ANY, NULL);

    while (it!= NULL)
    {
            const esp_partition_t *partition = esp_partition_get(it);
            ESP_LOGI("FLASH", "Found Parititon : %s, address :0x%08lx,size :%lu",partition->label, partition->address,partition->size);
            it = esp_partition_next(it);
    }
    esp_partition_iterator_release(it);



}