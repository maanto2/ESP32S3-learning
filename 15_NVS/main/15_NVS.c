#include "nvs.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


void app_main(void)
{

    // Initialize NVS
    esp_err_t nvs_err = nvs_flash_init();
    if(nvs_err != ESP_OK) {
        ESP_LOGE("NVS", "Failed to initialize NVS");
        return;
    }

    //NVS open
    nvs_handle_t my_handle;
    esp_err_t open_err = nvs_open("counter", NVS_READWRITE, &my_handle);
    if(open_err != ESP_OK) {
        ESP_LOGE("NVS", "Failed to open NVS handle");
        return;
    }

    // Read the counter value from NVS
    int32_t counter = 0;
    esp_err_t read_err = nvs_get_i32(my_handle, "counter", &counter);
    if(read_err == ESP_ERR_NVS_NOT_FOUND)
    {
        counter = 0; // Initialize counter if not found
    } else if(read_err != ESP_OK) {
        ESP_LOGE("NVS", "Failed to read counter value");
    }

    counter++;

    esp_err_t set_err = nvs_set_i32(my_handle, "counter", counter);
    if(set_err != ESP_OK) {
        ESP_LOGE("NVS", "Failed to set counter value");
    }

    // commit the usage
    esp_err_t commit_err = nvs_commit(my_handle);
    if(commit_err != ESP_OK) {
        ESP_LOGE("NVS", "Failed to commit changes");
    }

    // Erase all NVS data
/*     esp_err_t nvs_erase_all_err = nvs_erase_all(my_handle);
    if(nvs_erase_all_err != ESP_OK) {
        ESP_LOGE("NVS", "Failed to erase all NVS data");
    } */

    //close
    nvs_close(my_handle);

while (1) {
    ESP_LOGI("NVS", "Counter value: %ld", (long)counter);
    vTaskDelay(pdMS_TO_TICKS(2000));
}

}