#include "telemetry_buffer.h"

bool telemetry_push(TelemetryBuffer *buffer, uint8_t byte)
{
    if (buffer->count == TELEMETRY_CAPACITY) {
        return false;
    }
    size_t write_index = (buffer->read_index + buffer->count) % TELEMETRY_CAPACITY;
    buffer->bytes[write_index] = byte;
    ++buffer->count;
    return true;
}

bool telemetry_pop(TelemetryBuffer *buffer, uint8_t *byte)
{
    if (buffer->count == 0) {
        return false;
    }
    *byte = buffer->bytes[buffer->read_index];
    buffer->read_index = (buffer->read_index + 1) % TELEMETRY_CAPACITY;
    --buffer->count;
    return true;
}
