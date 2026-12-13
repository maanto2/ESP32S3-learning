#include <stdio.h>
#include "esp_chip_info.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_idf_version.h"


void app_main(void)
{

    esp_chip_info_t info;
    esp_chip_info(&info);

    const esp_partition_t *running = esp_ota_get_runnning_partition();

    ESP_LOGI("APP", "Chip model: %d", info.model);
    ESP_LOGI("APP", "Chip cores: %d", info.cores);
    ESP_LOGI("APP", "Chip revision: %d", info.revision);
    ESP_LOGI("APP", "IDF version: %s", esp_get_idf_version());

    ESP_LOGI("APP", "IDF=%s partition=%s offset=0x%lx",
        esp_get_idf_version(), running->label, running->address);

}
