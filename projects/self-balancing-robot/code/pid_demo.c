#include "PID.h"

#include <assert.h>
#include <stdio.h>

pid_value_struct angular_speed_cycle;
pid_value_struct angular_cycle;
pid_value_struct speed_cycle;

int main(void)
{
    Akebi_pid_init();
    pid_calculate(&angular_cycle, 0.0f, 5.0f);
    pid_calculate(&angular_speed_cycle, angular_cycle.output, -10.0f);
    assert(angular_cycle.output == -50.0f);
    assert(angular_speed_cycle.output == -40.0f);

    pid_value_struct integral_check = {.i_gain = 0.25f, .i_max = 1.0f, .out_max = 0.75f};
    pid_calculate(&integral_check, 2.0f, 0.0f);
    assert(integral_check.output == 0.5f);
    pid_calculate(&integral_check, 4.0f, 0.0f);
    assert(integral_check.integral == 1.0f);
    assert(integral_check.output == 0.75f);
    puts("PID: cascaded response, integral clamp, and output saturation passed.");
    return 0;
}
