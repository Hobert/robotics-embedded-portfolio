#include "telemetry_buffer.h"

#include <assert.h>
#include <stdio.h>

int main(void)
{
    TelemetryBuffer buffer = {0};
    uint8_t byte;
    assert(!telemetry_pop(&buffer, &byte));

    for (unsigned i = 0; i < TELEMETRY_CAPACITY; ++i) {
        assert(telemetry_push(&buffer, (uint8_t)i));
    }
    assert(!telemetry_push(&buffer, 0));

    for (unsigned i = 0; i < TELEMETRY_CAPACITY; ++i) {
        assert(telemetry_pop(&buffer, &byte));
        assert(byte == i);
        assert(telemetry_push(&buffer, (uint8_t)(i + TELEMETRY_CAPACITY)));
    }
    for (unsigned i = 0; i < TELEMETRY_CAPACITY; ++i) {
        assert(telemetry_pop(&buffer, &byte));
        assert(byte == i + TELEMETRY_CAPACITY);
    }
    assert(!telemetry_pop(&buffer, &byte));
    puts("Telemetry FIFO: empty, full, ordering, and wraparound checks passed.");
    return 0;
}
