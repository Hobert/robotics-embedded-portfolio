/* Presets from Servo.c in the archived TC264 wheel-leg project. */
#include <stdint.h>

/* Use a signed 16-bit type to preserve the archived values above 127. */
const int16_t Leg_height[3][4] = {
    { 90,  90,  75,  90},
    { 20, 160, 145,  20},
    {-50, 230, 205, -50},
};
