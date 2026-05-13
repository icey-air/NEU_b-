/*
 * Buzzer.c
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */
#include "hal_data.h"
void Buzzer_ON(bsp_io_port_pin_t Pin)
{
    R_IOPORT_PinWrite(&g_ioport_ctrl, Pin, BSP_IO_LEVEL_HIGH);
    R_BSP_SoftwareDelay(1000,BSP_DELAY_UNITS_MILLISECONDS);
    R_IOPORT_PinWrite(&g_ioport_ctrl, Pin, BSP_IO_LEVEL_LOW);
}


