#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_sleep.h"
#include "stdio.h"
#include "esp_timer.h"
#include"stdbool.h"
#include "esp_rom_sys.h"


static const char *TAG = "DTH22";
#define DHT22_PIN GPIO_NUM_2



// wait for GPIO level to reach the specified level within the timeout
static bool wait_for_level(int level, int timeout_ms)
{
    int64_t start_time = esp_timer_get_time();

    while (gpio_get_level(DHT22_PIN) != level)
    {
        if ((esp_timer_get_time() - start_time) / 1000 > timeout_ms)
        {
            return false;
        }
    }

    return true;
}


//Read 40 bits of data from DHT22 sensor
//send a LOW signal to initiate communication with the sensor 800us
//DTH responds with 80us LOW followed by 80us HIGH before sending data
//Sequenece 80us low, 80us high, 50us low, then data bits follow

esp_err_t dht22_read (float *temperature, float *humidity)
{

    uint8_t data[5] = {0};

    gpio_set_direction(DHT22_PIN , GPIO_MODE_OUTPUT_OD);

    gpio_set_level(DHT22_PIN,0);
    esp_rom_delay_us(1000); // wait for 800us

    gpio_set_level(DHT22_PIN, 1);

    gpio_set_direction(DHT22_PIN, GPIO_MODE_INPUT);

    //waiting for sensor to respond

    if (!wait_for_level(0,100))
        return ESP_ERR_TIMEOUT;

    if (!wait_for_level(1,100))
        return ESP_ERR_TIMEOUT;

    if (!wait_for_level(0,50))
        return ESP_ERR_TIMEOUT;

    //read 40 bits of data

    for (int i=0 ; i<40; i++)
    {
        if (!wait_for_level (1,100))
            return ESP_ERR_TIMEOUT;

        //measure the length of the high signal to determine if the bit is 0 or 1
        int64_t start_time = esp_timer_get_time();

        if (!wait_for_level (0,100))
            return ESP_ERR_TIMEOUT;

        int64_t duration = esp_timer_get_time() - start_time;

        uint8_t bit = (duration >50) ? 1 : 0;
        data[i/ 8] <<= 1;
        data[i/ 8] |= bit;

    }

    //checksum
    uint8_t checksum = data[0] + data[1] + data[2] + data[3];
    if (checksum != data[4])
        return ESP_ERR_INVALID_CRC;

    //calculate temperature and humidity

    uint16_t raw_humidity = (data[0] << 8) | data[1];
    uint16_t raw_temperature = (data[2] << 8) | data[3];

    *humidity = raw_humidity /10.0f;

    bool negative = raw_temperature & 0x8000;

    raw_temperature &= 0x7FFF;
    *temperature = raw_temperature / 10.0f;
    if (negative)
        *temperature = -*temperature;

    return ESP_OK;

}

void app_main(void)
{


    gpio_set_pull_mode(
        DHT22_PIN,
        GPIO_PULLUP_ONLY
    );

    float temperature = 0.0f;
    float humidity = 0.0f;

    while(1) {
        esp_err_t ret = dht22_read(&temperature, &humidity);
        if (ret == ESP_OK) {
            ESP_LOGI(TAG, "Temperature: %.1f°C, Humidity: %.1f%%", temperature, humidity);
        } else {
            ESP_LOGE(TAG, "Failed to read from DHT22 sensor");
            ESP_LOGE(TAG, "Error code: %s", esp_err_to_name(ret));
        }
        vTaskDelay(pdMS_TO_TICKS(2000)); // Delay for 2 seconds before next read
    }
}

