/*
 * pid.h
 *
 *  Created on: Nov 29, 2026
 *      Author: dhruvilshukla
 */

#ifndef INC_PID_H_
#define INC_PID_H_

typedef struct
{
    float kp;          // proportional gain, us per deg
    float ki;          // integral gain, us per (deg*s)
    float kd;          // derivative gain, us per (deg/s)
    float i_limit;     // max size of the I term, us
    float i_term;      // accumulated I term, us
    float prev_meas;   // angle from the last update, deg
} pid_ctrl_t;

void  pid_init(pid_ctrl_t *p, float kp, float ki, float kd, float i_limit);
void  pid_reset(pid_ctrl_t *p, float meas);
float pid_update(pid_ctrl_t *p, float setpoint, float meas, float dt);


#endif /* INC_PID_H_ */
