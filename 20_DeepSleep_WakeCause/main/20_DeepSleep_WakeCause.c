#include "esp_sleep.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_event.h"
#include <stdio.h>
#include <time.h>
#include <sys/time.h>

static const char *TAG = "sleep";

// #if SOC_RTC_FAST_MEM_SUPPORTED || SOC_RTC_SLOW_MEM_SUPPORTED
// RTC_SLOW_ATTR
// #endif
static RTC_SLOW_ATTR struct timeval sleep_enter_time;



void app_main(void)
{


    struct timeval now;
    gettimeofday(&now, NULL);

    vTaskDelay(pdMS_TO_TICKS(5000));
    uint32_t causes = esp_sleep_get_wakeup_causes();
    ESP_LOGI(TAG, "Wakeup causes: %u", causes);
    if (causes & (1U << ESP_SLEEP_WAKEUP_TIMER))
    {
        long ms = (now.tv_sec - sleep_enter_time.tv_sec) * 1000 +
        (now.tv_usec - sleep_enter_time.tv_usec) / 1000;
        ESP_LOGI(TAG, "Time spent in deep sleep: %ld ms", ms);
    }
    else
    {
        ESP_LOGI(TAG,"SLeep caused by 0x%lu", (unsigned long) causes);
        if (causes & (1U << ESP_SLEEP_WAKEUP_GPIO))
        {
            ESP_LOGI(TAG, "Wakeup caused by GPIO");
        }
        else if (causes & (1U << ESP_SLEEP_WAKEUP_EXT0))
        {
            ESP_LOGI(TAG, "Wakeup caused by EXT0");
        }
        else if (causes & (1U << ESP_SLEEP_WAKEUP_EXT1))
        {
            ESP_LOGI(TAG, "Wakeup caused by EXT1");
        }
        else
        {
            ESP_LOGI(TAG, "Wakeup caused by unknown reason");
        }
    }

    vTaskDelay(pdMS_TO_TICKS(5000));

    ESP_LOGI(TAG, "Entering deep sleep for 5 seconds");
    gettimeofday(&sleep_enter_time, NULL);
    esp_sleep_enable_timer_wakeup(5000000); // Wake up after 5 seconds
    esp_deep_sleep_start();

}