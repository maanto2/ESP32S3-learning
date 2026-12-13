#include "esp_log.h"
#include "esp_err.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/temperature_sensor.h"

void busy_task(void *pvParameters)
{
    while (1) {
        int64_t start = esp_timer_get_time();
        while (esp_timer_get_time() - start < 1000000) {
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void busy_task_2(void *pvParameters)
{
    while (1) {
        int64_t start = esp_timer_get_time();
        while (esp_timer_get_time() - start < 1000000) {
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}



void app_main(void)
{
    xTaskCreatePinnedToCore(busy_task, "busy_task", 2048, NULL, 5, NULL, 0);
    xTaskCreatePinnedToCore(busy_task_2, "busy_task_2", 2048, NULL, 5, NULL, 1);
    temperature_sensor_config_t config = TEMPERATURE_SENSOR_CONFIG_DEFAULT(20,50);
    temperature_sensor_handle_t temp_sensor;
    ESP_ERROR_CHECK(temperature_sensor_install(&config, &temp_sensor));
    ESP_ERROR_CHECK(temperature_sensor_enable(temp_sensor));

    while (1) {
        float temperature;
        ESP_ERROR_CHECK(temperature_sensor_get_celsius(temp_sensor, &temperature));
        ESP_LOGI("TEMP_SENSOR", "Temperature: %.2f°C", temperature);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }



}


