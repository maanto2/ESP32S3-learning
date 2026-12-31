# FreeRTOS task states

Uses random values to suspend, resume, delete, and recreate a task blinking an LED on GPIO 42. A zero suspends an active task; 10 deletes an active or suspended task.

Source: [28_FreeRTOS2.c](main/28_FreeRTOS2.c). With the current conditions, another zero resumes a suspended task; a deleted task is recreated on the next iteration.
