#include "esp_sleep.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


static const char *TAG = "sleep";

void app_main(void)
{

    uint64_t wakeup_time = 5 * 1000000; // 5 seconds in microseconds
    uint64_t now = 0;
    uint64_t elapsed = 0 ;

    while(1) {
        vTaskDelay(5000 / portTICK_PERIOD_MS); // Give some time for the log to be printed before entering sleep
        ESP_LOGI(TAG, "Enabling timer wakeup for %" PRIu64 " microseconds", wakeup_time);
        ESP_ERROR_CHECK(esp_sleep_enable_timer_wakeup(wakeup_time));

        ESP_LOGI(TAG, "Entering light sleep mode");


        now = esp_timer_get_time();
        esp_light_sleep_start();
        elapsed = esp_timer_get_time() - now;
        ESP_LOGI(TAG, "Woke up from light sleep");


        vTaskDelay(5000 / portTICK_PERIOD_MS);
        ESP_LOGI(TAG, "Elapsed time: %" PRIu64 " microseconds", elapsed);
        ESP_LOGI(TAG, "Wakeup cause : %d", esp_sleep_get_wakeup_causes());
    }



}