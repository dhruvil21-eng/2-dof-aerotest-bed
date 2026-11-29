/*
 * cmd.h
 *
 *  Created on: Nov 28, 2026
 *      Author: dhruvilshukla
 */

#ifndef INC_CMD_H_
#define INC_CMD_H_

#include <stdint.h>

void cmd_rx(const uint8_t *buf, uint32_t len);   // called from USB interrupt
void cmd_process(void);                          // called from main loop
void cmd_check_timeout(void);


#endif /* INC_CMD_H_ */
