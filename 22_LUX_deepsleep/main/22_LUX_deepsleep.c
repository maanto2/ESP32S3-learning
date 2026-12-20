#include "esp_log.h"
#include "driver/gpio.h"
#include "esp_sleep.h"
#include "tsl2591.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "i2cdev.h"
#include "string.h"

#define TAG "LUX_DEEPSLEEP"
#define SDA_PIN GPIO_NUM_21
#define SCL_PIN GPIO_NUM_47


void read_lux(void *pvParameters)
{
    while(1)
    {
        tsl2591_t *sensor = (tsl2591_t *)pvParameters;
        float lux;
        esp_err_t err = tsl2591_get_lux(sensor, &lux);
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "Failed to read lux");
        } else {
            ESP_LOGI(TAG, "Lux: %f", lux);
        }
        vTaskDelay(pdMS_TO_TICKS(1000)); // Delay for 1 second
    }
}

void app_main(void)
{

    static tsl2591_t sensor;
    ESP_ERROR_CHECK(i2cdev_init());

    // Initialize the TSL2591 sensor descriptor
    esp_err_t init_err = tsl2591_init_desc(&sensor, I2C_NUM_0, SDA_PIN, SCL_PIN);
    if (init_err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize TSL2591 sensor");
        return;
    }

    //initialize the TSL2591 sensor
    esp_err_t init_sensor_err = tsl2591_init(&sensor);
    if (init_sensor_err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize TSL2591 sensor");
        return;


    }

    // Start reading lux values
    xTaskCreate(read_lux, "read_lux_task", 4096, &sensor, 5, NULL);


}