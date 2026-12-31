#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "freertos/queue.h"
#include "dht.h"


#define LED1_GPIO GPIO_NUM_42
#define DHT22 GPIO_NUM_13


typedef struct
{
    float temperature;
    float humidity;
} sensor_data_t;


void sensor_task(void *pvParameters)
{
    QueueHandle_t _sensor_data_queue = (QueueHandle_t) pvParameters;
    sensor_data_t sensor_data;
    while(1)
        {
            esp_err_t dht_error =dht_read_float_data(DHT_TYPE_AM2301, DHT22,
                &sensor_data.humidity, &sensor_data.temperature);
            vTaskDelay(pdMS_TO_TICKS(100));
            if (dht_error != ESP_OK) {
                ESP_LOGE("SENSOR_TASK", "DHT read error: %s", esp_err_to_name(dht_error));
            }
            else {
                ESP_LOGI("SENSOR_TASK", "Temperature: %.2f, Humidity: %.2f",
                    sensor_data.temperature, sensor_data.humidity);
            }
            xQueueSend(_sensor_data_queue, &sensor_data, portMAX_DELAY);
            vTaskDelay(pdMS_TO_TICKS(2000)); // Delay for 2 seconds before reading again
        }


}

void led_task(void *pvParameters)
{
    QueueHandle_t _sensor_data_queue = (QueueHandle_t) pvParameters;
    sensor_data_t sensor_data;
    ESP_ERROR_CHECK(gpio_set_direction(LED1_GPIO, GPIO_MODE_OUTPUT));
    while(1)
    {
        if (xQueueReceive(_sensor_data_queue, &sensor_data, portMAX_DELAY) == pdTRUE)
        {
            if (sensor_data.temperature >25.0)
            {
                gpio_set_level(LED1_GPIO, 1);
            }
            else
            {
                gpio_set_level(LED1_GPIO, 0);
            }
        }
    }
}

void app_main(void)

{
    QueueHandle_t sensor_data_queue;
    sensor_data_queue = xQueueCreate(5, sizeof(sensor_data_t));

    xTaskCreatePinnedToCore(sensor_task, "sensor_task", 2048, (void *)sensor_data_queue, 5, NULL, 0);
    xTaskCreatePinnedToCore(led_task, "led_task", 2048, (void *)sensor_data_queue, 5, NULL, 1);

}
