#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_sleep.h"
#include "driver/i2c_master.h"
#include "esp_err.h"
#include <inttypes.h>
#include <stdbool.h>
#include "driver/rtc_io.h"

#define SDA_PIN GPIO_NUM_21
#define SCL_PIN GPIO_NUM_47
#define INT_PIN GPIO_NUM_13

#define TSL2591_CMD       0x80
#define TSL2591_NORMAL    0x20
#define TSL2591_ATIME_200MS 200
#define TSL2591_AGAIN_MEDIUM 25

#define TAG "TSL2591"


// not needed as EXT1_wakeup will handle the interrupt from the sensor
// interrupt handler for the GPIO pin connected to the sensor's interrupt line

// static volatile bool int_triggered = false;
// static void IRAM_ATTR gpio_isr_handler( void *arg)
// {
//     int_triggered = true;
// }


// this is used for normal gpio interrupt handling
// void init_gpio(void)
// {

//     gpio_config_t io_conf = {
//         .pin_bit_mask = (1ULL << INT_PIN),
//         .mode = GPIO_MODE_INPUT,
//         .pull_up_en = GPIO_PULLUP_ENABLE,
//         .pull_down_en = GPIO_PULLDOWN_DISABLE,
//         .intr_type = GPIO_INTR_NEGEDGE,
//     };

//     ESP_ERROR_CHECK(gpio_config(&io_conf));
//     // ESP_ERROR_CHECK(gpio_install_isr_service(0));
//     // ESP_ERROR_CHECK(gpio_isr_handler_add(INT_PIN, gpio_isr_handler, NULL));

// }

void configure_rtc_gpio(void)
{
    bool valid =rtc_gpio_is_valid_gpio(INT_PIN);
    if (!valid) {
        ESP_LOGE(TAG, "Invalid RTC GPIO: %d", INT_PIN);
        return;
    }

    ESP_ERROR_CHECK(rtc_gpio_init(INT_PIN));
    ESP_ERROR_CHECK(rtc_gpio_set_direction(INT_PIN, RTC_GPIO_MODE_INPUT_ONLY));
    ESP_ERROR_CHECK(rtc_gpio_set_direction_in_sleep(INT_PIN, RTC_GPIO_MODE_INPUT_ONLY));
    ESP_ERROR_CHECK(rtc_gpio_pullup_en(INT_PIN));
    ESP_ERROR_CHECK(rtc_gpio_pulldown_dis(INT_PIN));

}

void init_i2c(i2c_master_bus_handle_t *i2c_bus, i2c_master_dev_handle_t *sensor)
{


    //i2c bus configuration
    i2c_master_bus_config_t i2c_conf = {
        .sda_io_num = SDA_PIN,
        .scl_io_num = SCL_PIN,
        .i2c_port = I2C_NUM_0,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = 1,
    };

    i2c_device_config_t i2c_dev_conf = {
        .device_address = 0x29,
        .scl_speed_hz = 100000,
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
    };

    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_conf, i2c_bus));
    ESP_ERROR_CHECK(i2c_master_bus_add_device(*i2c_bus, &i2c_dev_conf, sensor));

}


void init_tsl2591(i2c_master_dev_handle_t sensor)
{
    uint8_t device_id;
    uint8_t command = TSL2591_CMD | TSL2591_NORMAL | 0x12 ;

    ESP_ERROR_CHECK(i2c_master_transmit_receive(
        sensor, &command, 1, &device_id, 1, 1000));

    ESP_LOGI(TAG, "Sensor ID: 0x%02" PRIx8, device_id);
}

void configure_gain_tsl2591(i2c_master_dev_handle_t sensor)
{
        //as per datasheet, setting a AGAIN of 00 (low gain) and ATIME 200ms (001)
    // the control register at address 0x01 is used to set the gain and integration time
    // writing 0x01 sets the gain to low (00) and the integration time to 200ms (001)

    uint8_t control_command = TSL2591_CMD | TSL2591_NORMAL | 0x01;  // 0xA1
    uint8_t gain_value = 0x01;

    uint8_t gain_buffer[2] = {control_command, gain_value};
    ESP_ERROR_CHECK(i2c_master_transmit(
        sensor,
        gain_buffer,
        sizeof(gain_buffer),
        1000
    ));

}

void configure_tsl2591(i2c_master_dev_handle_t sensor)
{
    // the command register bit 7 =1 indicates a command transaction
    // the bits 6:5 indicate the type of command (normal, special function, etc.)
    // the bits 4:0 indicate the register address within the device, in this case
    // the register address 0x00 corresponds to the ENABLE register
    // writing 0x03 to the ENABLE register powers on the sensor and enables the ADC
    // adding 1 on AIEN to enable the interrupt for the sensor
    uint8_t enable_command = TSL2591_CMD | TSL2591_NORMAL | 0x00;  // 0xA0
    uint8_t enable_value = 0x03 | 0x10; // setting AIEN bit to enable interrupt

    uint8_t tx_data[] = {
        enable_command,
        enable_value
    };

    ESP_ERROR_CHECK(i2c_master_transmit(
        sensor,
        tx_data,
        sizeof(tx_data),
        1000
    ));


}



void configure_persist_tsl2591(i2c_master_dev_handle_t sensor)
{
    uint8_t persistance = TSL2591_CMD | TSL2591_NORMAL | 0x0C;  // 0xAC
    uint8_t persisit_data = 0x03; // setting persistence to 3

    uint8_t tx_data_pers[] = {
        persistance,
        persisit_data
    };

    ESP_ERROR_CHECK(i2c_master_transmit(
        sensor,
        tx_data_pers,
        sizeof(tx_data_pers),
        1000
    ));
}


void configure_threshold_tsl2591(i2c_master_dev_handle_t sensor)
{
    uint8_t ALS_threshold_data[5] = {
        TSL2591_CMD | TSL2591_NORMAL | 0x04,  // 0xA4
        0x00,  // AIL TL
        0x00,  // AIL TH
        0xE8,   // AIH TL
        0x03  // AIH TH
    };


    ESP_ERROR_CHECK(i2c_master_transmit(
        sensor,
        ALS_threshold_data,
        sizeof(ALS_threshold_data),
        1000
    ));
}


uint16_t read_light_sensor(i2c_master_dev_handle_t sensor)
{

    // reading the channel 0 and channel 1 data from the sensor
    // the channel 0 data is stored in registers 0x14 (low byte) and 0x15 (high byte)
    // the channel 1 data is stored in registers 0x16 (low byte) and 0x17 (high byte)
    uint8_t ch_command = TSL2591_CMD | TSL2591_NORMAL | 0x14;  // 0xB4
    uint8_t data[4] = {0};
    ESP_ERROR_CHECK(
        i2c_master_transmit_receive(
            sensor,
            &ch_command,
            1,
            data,
            sizeof(data),
            1000
        )
    );
    uint16_t ch0 = ((uint16_t)data[1] << 8) | data[0];
    uint16_t ch1 = ((uint16_t)data[3] << 8) | data[2];
    ESP_LOGI("TSL2591", "CH0: 0x%04" PRIx16, ch0);
    ESP_LOGI("TSL2591", "CH1: 0x%04" PRIx16, ch1);

    if (ch0 == 0xFFFF || ch1 == 0xFFFF || ch0 == 0 || ch0 <= ch1)
    {
        ESP_LOGW("TSL2591", "Invalid or saturated reading");
    }
    else
    {
        float cpl = (200.0f * 1.0f) / 408.0f;

        float lux = ((float)(ch0 - ch1) *
                    (1.0f - ((float)ch1 / (float)ch0))) / cpl;

        ESP_LOGI("TSL2591", "Lux: %.2f", lux);
    }
    return ch0;
}

void clear_tsl2591_interrupt(i2c_master_dev_handle_t sensor)
{
    uint8_t clear_als_interrupt = 0xE6; //ALS clear
    ESP_ERROR_CHECK(i2c_master_transmit(
        sensor,
        &clear_als_interrupt,
        1,
        1000
    ));
    ESP_LOGI("TSL2591", "INT pin level: %d", rtc_gpio_get_level(INT_PIN));
}

void configure_wakeup(void)
{
    uint64_t wakeup_mask = 1ULL << INT_PIN;
    ESP_ERROR_CHECK(esp_sleep_enable_ext1_wakeup(wakeup_mask, ESP_EXT1_WAKEUP_ANY_LOW));
    ESP_LOGI(TAG, "Wakeup configured for INT_PIN: %d", INT_PIN);
}

void enter_deep_sleep(void)
{
    ESP_LOGI(TAG, "Entering deep sleep...");
    esp_deep_sleep_start();
}



void app_main(void)
{

    //variable to check CH0 level
    uint16_t ch0_level = 0;
    uint16_t THRESHOLD_CH0 = 1000; // example threshold value for CH0

    i2c_master_bus_handle_t i2c_bus ;
    i2c_master_dev_handle_t sensor;

    // initialize the GPIO for the interrupt pin
    // init_gpio();

    // configure the RTC GPIO for wakeup
    configure_rtc_gpio();

    // initialize the I2C bus
    init_i2c(&i2c_bus,&sensor);

    // initialize the sensor device handle
    init_tsl2591(sensor);


    if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_EXT1)
        {
            ESP_LOGI(TAG, "Wakeup from EXT1 detected");
            vTaskDelay(pdMS_TO_TICKS(300)); //small delay to allow sensor stabilization
            // read the initial light sensor values
            // run on powerup and deep sleep
            ch0_level = read_light_sensor(sensor);

            //clear any existing ALS interrupt
            // run on powerup and deep sleep
            clear_tsl2591_interrupt(sensor);
        }
    else
    {
        ESP_LOGI(TAG, "Powerup detected, initializing sensor...");
        // configure the gain for the sensor
        configure_gain_tsl2591(sensor);

        // configure the persistence setting for the sensor
        configure_persist_tsl2591(sensor);

        // configure the threshold settings for the sensor
        configure_threshold_tsl2591(sensor);

        // configure the sensor with initial settings
        configure_tsl2591(sensor);

        vTaskDelay(pdMS_TO_TICKS(1000));

        //Read initial light sensor values
        ch0_level = read_light_sensor(sensor);

    }

    while (ch0_level >= THRESHOLD_CH0)
    {
        vTaskDelay(pdMS_TO_TICKS(300)); // small delay to allow sensor stabilization
        ch0_level = read_light_sensor(sensor);
    }
    clear_tsl2591_interrupt(sensor);
    // configure wakeup source for deep sleep
    configure_wakeup();
    // enter deep sleep
    enter_deep_sleep();

}