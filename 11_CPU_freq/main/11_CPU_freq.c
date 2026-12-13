#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/temperature_sensor.h"
#include "esp_pm.h"
#include "esp_err.h"
#include "esp_private/esp_clk.h"

void myTask(void* pvParameters)
{

    esp_pm_lock_type_t lock_type = ESP_PM_CPU_FREQ_MAX;
    esp_pm_lock_handle_t lock;
    esp_err_to_name(esp_pm_lock_create(lock_type,0, "my_lock", &lock));
    for (;;)
    {
        ESP_LOGI("myTask", "Running");
        uint32_t cpu_freq_hz = esp_clk_cpu_freq();
        esp_pm_lock_acquire(lock);
        ESP_LOGI("With lock", "Current CPU frequency: %d", cpu_freq_hz);
        vTaskDelay(pdMS_TO_TICKS(1000));
        esp_pm_lock_release(lock);
        vTaskDelay(pdMS_TO_TICKS(10000));
        esp_pm_dump_locks(stdout);
        cpu_freq_hz = esp_clk_cpu_freq();
        ESP_LOGI("RTOS", "Without lock: %lu Hz", (unsigned long)cpu_freq_hz);
    }
}

void app_main(void)
{
    xTaskCreate(myTask, "myTask", 2048, NULL, 1, NULL);

    esp_pm_config_t pm_config = {
        .max_freq_mhz = 80,
        .min_freq_mhz = 80,
        .light_sleep_enable = false
    };
    esp_err_t result = esp_pm_configure(&pm_config);
    if (result != ESP_OK) {
        ESP_LOGE("app_main", "Failed to configure power management");
    }


    esp_pm_config_t current_pm_config;
    int check = esp_pm_get_configuration(&current_pm_config);
    if (check != ESP_OK) {
        esp_err_to_name(check); // This will convert the error code to a readable string
    }
    else {
        ESP_LOGI("app_main", "Current power management configuration: max_freq_mhz=%d, min_freq_mhz=%d, light_sleep_enable=%d",
                 current_pm_config.max_freq_mhz,
                 current_pm_config.min_freq_mhz,
                 current_pm_config.light_sleep_enable);
    }


}




