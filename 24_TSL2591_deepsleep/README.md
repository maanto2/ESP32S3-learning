# TSL2591 deep-sleep wakeup

Uses the sensor's active-low interrupt to wake the ESP32 through EXT1. It reads light levels, waits until CH0 falls below 1000, clears the interrupt, and returns to deep sleep.

Source: [24_TSL2591_deepsleep.c](main/24_TSL2591_deepsleep.c). Connect SDA to GPIO 21, SCL to GPIO 47, and INT to GPIO 13.
