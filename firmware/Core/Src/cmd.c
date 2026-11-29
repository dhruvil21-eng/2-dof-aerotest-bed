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
            esc_set_us(1000);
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

    if (rx_line[0] == 't')               // t<us>
    {
        char *end;
        long us = strtol(&rx_line[1], &end, 10);
        if (end != &rx_line[1] && *end == '\0')   // a real number, nothing after it
            esc_set_us((uint16_t)us);             // esc_set_us clamps to 1000-1200
    }

    line_ready = 0;                      // ready for the next command
}


void cmd_check_timeout(void)
{
	if (HAL_GetTick() - last_rx_ms > CMD_TIMEOUT_MS)
        esc_set_us(1000);
}


