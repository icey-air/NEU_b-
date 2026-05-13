/*
 * Timer.c
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */
#include "hal_data.h"
#include "ENCODER/Encoder.h"
#include "LED/LED.h"
/* ===== 初始化 GPT1 ===== */



void Timer1_Init(void)
{
    fsp_err_t err;
    err = R_GPT_Open(&g_timer1_ctrl, &g_timer1_cfg);
    if (FSP_SUCCESS != err) { __BKPT(); }
    err = R_GPT_Start(&g_timer1_ctrl);
    if (FSP_SUCCESS != err) { __BKPT(); }
}

/* ===== 初始化 GPT2 ===== */
void Timer2_Init(void)
{
    fsp_err_t err;
    err = R_GPT_Open(&g_timer2_ctrl, &g_timer2_cfg);
    if (FSP_SUCCESS != err) { __BKPT(); }
    err = R_GPT_Start(&g_timer2_ctrl);
    if (FSP_SUCCESS != err) { __BKPT(); }
}



void PID_callback(timer_callback_args_t *p_args)
{
    if (TIMER_EVENT_CYCLE_END == p_args->event)
    {
        static uint16_t tick = 0;
        tick++;
        if (tick >= 10)   // 每 10ms
        {
            tick = 0;
            LED_ON(BSP_IO_PORT_01_PIN_04);
            Encoder_UpdateSpeed();   // 更新左右轮实际速度
            // 这里放左电机 PID 计算
        }
    }
}

/* ===== GPT2 1ms 中断回调 ===== */

