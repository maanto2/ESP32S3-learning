#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_sleep.h"
#include "driver/i2c_master.h"
#include "esp_err.h"
#include <inttypes.h>

#define SDA_PIN GPIO_NUM_21
#define SCL_PIN GPIO_NUM_47

#define TSL2591_CMD       0x80
#define TSL2591_NORMAL    0x20
#define TSL2591_ATIME_200MS 200
#define TSL2591_AGAIN_MEDIUM 25




void app_main(void)
{

    ESP_LOGI("MAIN", "USB test");
    vTaskDelay(pdMS_TO_TICKS(1000));

    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << SDA_PIN) | (1ULL << SCL_PIN),
        .mode = GPIO_MODE_INPUT_OUTPUT_OD,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);

    i2c_master_bus_handle_t i2c_bus ;
    i2c_master_dev_handle_t sensor;
    //i2c bus configuration
    i2c_master_bus_config_t i2c_conf = {
        .sda_io_num = SDA_PIN,
        .scl_io_num = SCL_PIN,
        .i2c_port = I2C_NUM_0,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = 1,
    };

   ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_conf, &i2c_bus));


    i2c_device_config_t i2c_dev_conf = {
        .device_address = 0x29,
        .scl_speed_hz = 100000,
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
    };

    //add device to I2C bus
    ESP_ERROR_CHECK(i2c_master_bus_add_device(i2c_bus, &i2c_dev_conf, &sensor));

    uint8_t device_id;
    uint8_t command = TSL2591_CMD | TSL2591_NORMAL | 0x12 ;
    ESP_ERROR_CHECK(i2c_master_transmit_receive(
        sensor, &command, 1, &device_id, 1, 1000));

    ESP_LOGI("TSL2591", "Sensor ID: 0x%02" PRIx8, device_id);
    vTaskDelay(pdMS_TO_TICKS(3000));

    // the command register bit 7 =1 indicates a command transaction
    // the bits 6:5 indicate the type of command (normal, special function, etc.)
    // the bits 4:0 indicate the register address within the device, in this case
    // the register address 0x00 corresponds to the ENABLE register
    // writing 0x03 to the ENABLE register powers on the sensor and enables the ADC

    uint8_t enable_command = TSL2591_CMD | TSL2591_NORMAL | 0x00;  // 0xA0
    uint8_t enable_value = 0x03;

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

    //as per datasheet, setting a AGAIN of 01 (medium gain) and ATIME 200ms (001)
    // the control register at address 0x01 is used to set the gain and integration time
    // writing 0x01 sets the gain to medium (01) and the integration time to 200ms (001)

    uint8_t control_command = TSL2591_CMD | TSL2591_NORMAL | 0x01;  // 0xA1
    uint8_t gain_value = 0x01;

    uint8_t gain_buffer[2] = {control_command, gain_value};
    ESP_ERROR_CHECK(i2c_master_transmit(
        sensor,
        gain_buffer,
        sizeof(gain_buffer),
        1000
    ));

    while(1)
    {
        // reading the channel 0 and channel 1 data from the sensor
        // the channel 0 data is stored in registers 0x14 (low byte) and 0x15 (high byte)
        // the channel 1 data is stored in registers 0x16 (low byte) and 0x17 (high byte)

    uint8_t ch_command = TSL2591_CMD | TSL2591_NORMAL | 0x14;  // 0xA0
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

    vTaskDelay(pdMS_TO_TICKS(1000));

    }


}