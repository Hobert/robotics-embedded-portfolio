#ifndef PORTFOLIO_TELEMETRY_BUFFER_H
#define PORTFOLIO_TELEMETRY_BUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { TELEMETRY_CAPACITY = 32 };

typedef struct {
    uint8_t bytes[TELEMETRY_CAPACITY];
    size_t read_index;
    size_t count;
} TelemetryBuffer;

/* For a single task, or external synchronization when sharing a buffer. */
bool telemetry_push(TelemetryBuffer *buffer, uint8_t byte);
bool telemetry_pop(TelemetryBuffer *buffer, uint8_t *byte);

#endif
