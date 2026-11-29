/*
 * pid.c
 *
 *  Created on: Nov 29, 2026
 *      Author: dhruvilshukla
 */


#include "pid.h"

void pid_init(pid_ctrl_t *p, float kp, float ki, float kd, float i_limit)
{
    p->kp = kp;
    p->ki = ki;
    p->kd = kd;
    p->i_limit = i_limit;
    pid_reset(p, 0.0f);
}

void pid_reset(pid_ctrl_t *p, float meas)
{
    p->i_term = 0.0f;
    p->prev_meas = meas;
}

float pid_update(pid_ctrl_t *p, float setpoint, float meas, float dt)
{
    float error = setpoint - meas;                    // deg

    float p_term = p->kp * error;                     // us

    p->i_term += p->ki * error * dt;                  // us
    if (p->i_term >  p->i_limit) p->i_term =  p->i_limit;
    if (p->i_term < -p->i_limit) p->i_term = -p->i_limit;

    float rate = (meas - p->prev_meas) / dt;          // deg/s
    p->prev_meas = meas;
    float d_term = -p->kd * rate;                     // us

    return p_term + p->i_term + d_term;               // us
}



