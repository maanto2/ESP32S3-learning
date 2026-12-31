# FreeRTOS inter-task communication

A sensor task reads a DHT22 on GPIO 13 and sends temperature and humidity to an LED task through a FreeRTOS queue. The LED task turns GPIO 42 on when the received temperature exceeds 25 C.

Source: [29_RTOS_interTask_comm.c](main/29_RTOS_interTask_comm.c). Requires the `esp-idf-lib/dht` component and a suitable pull-up on the DHT22 data line.
