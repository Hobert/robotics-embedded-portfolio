/* Standalone lab example for an environment sensor and a serial console. */
#include <stdint.h>
#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

typedef struct {
    TickType_t timestamp;
    int32_t milli_celsius;
} TemperatureSample;

/* Implement these two hooks for the lab board. The logger owns the console. */
extern int32_t read_temperature_milli_celsius(void);
extern void print_temperature_sample(TickType_t timestamp, int32_t milli_celsius);

void temperature_sample_task(void *queue_context)
{
    QueueHandle_t queue = (QueueHandle_t)queue_context;
    TickType_t wake_time = xTaskGetTickCount();
    TickType_t period = pdMS_TO_TICKS(250);
    if (period == 0) {
        period = 1;
    }
    for (;;) {
        TemperatureSample sample = {
            .timestamp = xTaskGetTickCount(),
            .milli_celsius = read_temperature_milli_celsius(),
        };
        /* Create a queue of length one so it always retains the latest sample. */
        xQueueOverwrite(queue, &sample);
        vTaskDelayUntil(&wake_time, period);
    }
}

void temperature_log_task(void *queue_context)
{
    QueueHandle_t queue = (QueueHandle_t)queue_context;
    TemperatureSample sample;
    for (;;) {
        if (xQueueReceive(queue, &sample, portMAX_DELAY) == pdPASS) {
            print_temperature_sample(sample.timestamp, sample.milli_celsius);
        }
    }
}
