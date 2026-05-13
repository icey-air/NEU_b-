/*
 * LED.c
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */
#include "hal_data.h"
void LED_ON(bsp_io_port_pin_t Pin)
{
    R_IOPORT_PinWrite(&g_ioport_ctrl, Pin, BSP_IO_LEVEL_HIGH);
}
void LED_OFF(bsp_io_port_pin_t Pin)
{
    R_IOPORT_PinWrite(&g_ioport_ctrl,Pin,BSP_IO_LEVEL_LOW);
}
void LED_BLINK(bsp_io_port_pin_t Pin)
{
    LED_ON(Pin);
    R_BSP_SoftwareDelay(500,BSP_DELAY_UNITS_MILLISECONDS);
    LED_OFF(Pin);
    R_BSP_SoftwareDelay(500,BSP_DELAY_UNITS_MILLISECONDS);
}


