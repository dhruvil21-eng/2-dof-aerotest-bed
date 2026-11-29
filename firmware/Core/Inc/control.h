/*
 * control.h
 *
 *  Created on: Nov 29, 2026
 *      Author: dhruvilshukla
 */

#ifndef INC_CONTROL_H_
#define INC_CONTROL_H_

#include <stdint.h>

void    control_init(void);
void    control_step(float angle);
void    control_enable(void);
void    control_disable(void);
void    control_set_setpoint(float deg);
void    control_set_gain(char term, float value);
float   control_get_setpoint(void);
uint8_t control_is_enabled(void);

#endif /* INC_CONTROL_H_ */
