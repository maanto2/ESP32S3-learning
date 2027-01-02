#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_random.h"
#include "driver/gpio.h"

#define LED_PIN GPIO_NUM_42
#define BUTTON_PIN GPIO_NUM_6

static int counter = 0;
// ISR handler
static void IRAM_ATTR gpio_isr_handler( void *arg)
 {
     SemaphoreHandle_t semaphore_bin = (SemaphoreHandle_t) arg;
     BaseType_t xHigherPriorityTaskWoken = pdFALSE;
     xSemaphoreGiveFromISR(semaphore_bin, &xHigherPriorityTaskWoken);
     if (xHigherPriorityTaskWoken == pdTRUE) {
         portYIELD_FROM_ISR();
     }
 }


void led_config(void)
{
    gpio_config_t io_config ={
        .pin_bit_mask = (1ULL << LED_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_config);
 }

 void button_config(void)
 {
    gpio_config_t io_config ={
        .pin_bit_mask = (1ULL << BUTTON_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_NEGEDGE,
    };
    gpio_config(&io_config);
 }

 void led_task(void *pvParameters)
 {
    //i will add
    SemaphoreHandle_t semaphore_bin = (SemaphoreHandle_t) pvParameters;
    while (1) {
        ESP_LOGI("LED_TASK", "Waiting for semaphore");
        if (xSemaphoreTake(semaphore_bin, portMAX_DELAY) == pdTRUE) {
            ESP_LOGI("LED_TASK", "Semaphore taken, toggling LED");
            // Toggle the LED
            counter++;
            ESP_LOGI("LED_TASK", "Counter value: %d", counter);
            gpio_set_level(LED_PIN, 1);
            vTaskDelay(pdMS_TO_TICKS(100));
            gpio_set_level(LED_PIN, 0);
            vTaskDelay(pdMS_TO_TICKS(100));
        }


 }
}


void app_main(void)
{
    led_config();
    button_config();

    SemaphoreHandle_t semaphore_bin = xSemaphoreCreateBinary();
    if (semaphore_bin == NULL) {
        ESP_LOGE("APP_MAIN", "Failed to create semaphore");
        return;
    }

    gpio_install_isr_service(0);
    gpio_isr_handler_add(BUTTON_PIN, gpio_isr_handler, (void *)semaphore_bin);
    xTaskCreate(led_task, "led_task", 2048, (void *)semaphore_bin, 5, NULL);
    ESP_LOGI("APP_MAIN", "Setup complete");

}
