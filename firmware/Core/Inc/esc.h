/*
 * esc.h
 *
 *  Created on: Nov 22, 2026
 *      Author: dhruvilshukla
 */

#ifndef INC_ESC_H_
#define INC_ESC_H_

#include <stdint.h>

void esc_init(void);
void esc_set_us(uint16_t us);
uint16_t esc_get_us(void);


#endif /* INC_ESC_H_ */
