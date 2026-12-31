# LED and button

Polls a button on GPIO 6. When pressed, it drives GPIO 13 high; when released, it changes the LED pin to input.

Source: [25_LED_BUTTON.c](main/25_LED_BUTTON.c). The released pin is high-impedance rather than actively driven low.
