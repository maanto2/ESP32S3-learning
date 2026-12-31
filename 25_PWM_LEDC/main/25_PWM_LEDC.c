#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"
#include "esp_err.h"
#include "esp_log.h"
#include "driver/gpio.h"


#define BUTTON_GPIO GPIO_NUM_6
#define LED_GPIO GPIO_NUM_13

void gpio_button_config(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BUTTON_GPIO),
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .mode = GPIO_MODE_INPUT
    };

    ESP_ERROR_CHECK(gpio_config(&io_conf));
}

void gpio_led_config(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE
    };

    ESP_ERROR_CHECK(gpio_config(&io_conf));
}


void app_main(void)
{
    gpio_button_config();
    gpio_led_config();

    while(1)
    {
        int button_state = gpio_get_level(BUTTON_GPIO);
        if (button_state == 1)
        {
            gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
            gpio_set_level(LED_GPIO, 1);
        }
        else
        {
            //gpio_set_level(LED_GPIO, 0);
            gpio_set_direction(LED_GPIO, GPIO_MODE_INPUT);
        }
        vTaskDelay(pdMS_TO_TICKS(10)); // Add a small delay to debounce the button and reduce CPU usage
    }


}