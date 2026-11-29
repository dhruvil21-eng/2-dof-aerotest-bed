/*
 * control.c
 *
 *  Created on: Nov 29, 2026
 *      Author: dhruvilshukla
 */

#include "control.h"
#include "pid.h"
#include "esc.h"
#include "main.h"

#define HOVER_US      1370.0f   // open-loop hover throttle,
#define DT_S          0.01f     // control period, s (100 Hz)
#define I_LIMIT_US    100.0f    // max I term, us
#define SP_MIN_DEG   -20.0f     // setpoint limits, deg (stops are at about -50 and +32)
#define SP_MAX_DEG    20.0f

static pid_ctrl_t pitch_pid;
static volatile uint8_t enabled = 0;
static float setpoint = 0.0f;
static float last_angle = 0.0f;

void control_init(void)
{
    pid_init(&pitch_pid, 2.0f, 0.0f, 0.0f, I_LIMIT_US);
}

void control_step(float angle)
{
    last_angle = angle;
    if (!enabled)
        return;

    float u = HOVER_US + pid_update(&pitch_pid, setpoint, angle, DT_S);
    if (u < 1000.0f) u = 1000.0f;
    if (u > 2000.0f) u = 2000.0f;

    __disable_irq();
    if (enabled)
        esc_set_us((uint16_t)u);
    __enable_irq();
}

void control_enable(void)
{
    pid_reset(&pitch_pid, last_angle);
    enabled = 1;
}

void control_disable(void)
{
    enabled = 0;
    esc_set_us(1000);
}

void control_set_setpoint(float deg)
{
    if (deg < SP_MIN_DEG) deg = SP_MIN_DEG;
    if (deg > SP_MAX_DEG) deg = SP_MAX_DEG;
    setpoint = deg;
}

void control_set_gain(char term, float value)
{
    if (value < 0.0f)
        return;
    if (term == 'p') pitch_pid.kp = value;
    if (term == 'i') pitch_pid.ki = value;
    if (term == 'd') pitch_pid.kd = value;
}

float control_get_setpoint(void)
{
    return setpoint;
}

uint8_t control_is_enabled(void)
{
    return enabled;
}



