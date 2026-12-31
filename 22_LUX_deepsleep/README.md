# TSL2591 lux with a component driver

Reads and logs lux once per second using the `esp-idf-lib/tsl2591` driver and I2C. SDA is GPIO 21 and SCL is GPIO 47.

Source: [22_LUX_deepsleep.c](main/22_LUX_deepsleep.c); see also the [existing notes](main/readme.md). Despite the folder name, the current code does not enter deep sleep.
