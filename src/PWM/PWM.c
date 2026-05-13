/*
 * PWM.c
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */
#include "hal_data.h"
void TIMER3_PWM_Init(void)
{
    fsp_err_t err;
    err = R_GPT_Open(&g_timer3_ctrl, &g_timer3_cfg);
   if (FSP_SUCCESS != err) __BKPT();
   err = R_GPT_Start(&g_timer3_ctrl);
   if (FSP_SUCCESS != err) __BKPT();

}
void TIMER4_PWM_Init(void)
{
    fsp_err_t err;
    err = R_GPT_Open(&g_timer4_ctrl, &g_timer4_cfg);
   if (FSP_SUCCESS != err) __BKPT();
   err = R_GPT_Start(&g_timer4_ctrl);
   if (FSP_SUCCESS != err) __BKPT();

}
void TIMER3_PWM_Set_Duty(uint32_t Duty,gpt_io_pin_t Pin)
{
    R_GPT_DutyCycleSet(&g_timer3_ctrl, Duty, Pin);
}
void TIMER4_PWM_Set_Duty(uint32_t Duty,gpt_io_pin_t Pin)
{
    R_GPT_DutyCycleSet(&g_timer4_ctrl, Duty, Pin);
}
