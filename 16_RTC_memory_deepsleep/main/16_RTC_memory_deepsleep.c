#include <stdio.h>
#include "esp_sleep.h"
#include "esp_attr.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "led_strip.h"

#define LED_GPIO GPIO_NUM_48
RTC_DATA_ATTR int bootCount = 0;

void app_main(void)
{



     //led strip initialization (if needed)

     led_strip_handle_t led_strip;
     led_strip_config_t strip_config = {
         .strip_gpio_num = LED_GPIO,
         .max_leds = 1,
     };

    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = 10000000,
        .mem_block_symbols = 64,
        .flags.with_dma = false,
    };



    esp_err_t ret = led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip);
    if (ret != ESP_OK) {
        printf("Failed to initialize LED strip\n");
        return;
    }

    bootCount++;
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);

    led_strip_set_pixel(led_strip, 0, 255, 0, 0);   // R, G, B (keep it dim)
    led_strip_refresh(led_strip);
    vTaskDelay(pdMS_TO_TICKS(2000));
    led_strip_clear(led_strip);


    printf("Boot count: %d\n", bootCount);
    esp_sleep_enable_timer_wakeup(100000);
    printf("Entering deep sleep\n");
    vTaskDelay(pdMS_TO_TICKS(1000)); // Delay for a short period to allow the message to be printed before deep sleep

    esp_deep_sleep_start();
}