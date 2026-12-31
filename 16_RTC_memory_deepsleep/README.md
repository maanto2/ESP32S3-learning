# RTC memory and deep sleep

Increments a boot counter retained in RTC memory, flashes an addressable LED on GPIO 48, and enters timer-based deep sleep.

Source: [16_RTC_memory_deepsleep.c](main/16_RTC_memory_deepsleep.c). Requires a compatible LED and the `led_strip` component.
