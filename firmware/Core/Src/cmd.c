/*
 * cmd.c
 *
 *  Created on: Nov 28, 2026
 *      Author: dhruvilshukla
 */

#include "cmd.h"
#include "esc.h"
#include "main.h"
#include <stdlib.h>
#include "control.h"


#define CMD_BUF_LEN 32
#define CMD_TIMEOUT_MS 1000

static volatile uint32_t last_rx_ms = 0;

static char rx_line[CMD_BUF_LEN];
static uint8_t idx = 0;
static volatile uint8_t line_ready = 0;

void cmd_rx(const uint8_t *buf, uint32_t len)
{
	last_rx_ms = HAL_GetTick();

    for (uint32_t i = 0; i < len; i++)
    {
        char c = (char)buf[i];

        if (c == 'k')                    // kill: act NOW, inside the interrupt
        {
            control_disable();
            idx = 0;
            continue;
        }

        if (c == 'h')
        	continue;

        if (line_ready)                  // main loop hasn't handled the last line yet
            continue;

        if (c == '\r' || c == '\n')      // end of command
        {
            if (idx > 0)
            {
                rx_line[idx] = '\0';
                idx = 0;
                line_ready = 1;
            }
        }
        else if (idx < CMD_BUF_LEN - 1)  // store the character
        {
            rx_line[idx++] = c;
        }
    }
}

void cmd_process(void)
{
    if (!line_ready)
        return;

    char c = rx_line[0];
    char *end;
    float v = strtof(&rx_line[1], &end);
    uint8_t has_num = (end != &rx_line[1] && *end == '\0');

    if (c == 't' && has_num && v >= 1000.0f && v <= 2000.0f)
    {
        control_disable();               // manual throttle = PID off
        esc_set_us((uint16_t)v);
    }
    else if (c == 'a')
        control_enable();                // PID on
    else if (c == 's' && has_num)
        control_set_setpoint(v);
    else if ((c == 'p' || c == 'i' || c == 'd') && has_num)
        control_set_gain(c, v);

    line_ready = 0;
}


void cmd_check_timeout(void)
{
	if (HAL_GetTick() - last_rx_ms > CMD_TIMEOUT_MS)
        esc_set_us(1000);
}





