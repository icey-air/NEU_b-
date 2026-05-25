/*
 * PWM.c
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */
#include "hal_data.h"

static uint32_t g_period_counts_timer3 = 0;
static uint32_t g_period_counts_timer4 = 0;

void TIMER3_PWM_Init(void)
{
    fsp_err_t err;
      err = R_GPT_Open(&g_timer3_ctrl, &g_timer3_cfg);
      if (FSP_SUCCESS != err) __BKPT();

      // 初始化时获取并缓存
      timer_info_t info;
      R_GPT_InfoGet(&g_timer3_ctrl, &info);
      g_period_counts_timer3 = info.period_counts;

      err = R_GPT_Start(&g_timer3_ctrl);
      if (FSP_SUCCESS != err) __BKPT();

}
void TIMER4_PWM_Init(void)
{
    fsp_err_t err;
          err = R_GPT_Open(&g_timer4_ctrl, &g_timer4_cfg);
          if (FSP_SUCCESS != err) __BKPT();

          // 初始化时获取并缓存
          timer_info_t info;
          R_GPT_InfoGet(&g_timer4_ctrl, &info);
          g_period_counts_timer4 = info.period_counts;

          err = R_GPT_Start(&g_timer4_ctrl);
          if (FSP_SUCCESS != err) __BKPT();

}
void TIMER3_PWM_Set_Duty(float duty_percent, gpt_io_pin_t Pin)
{
    // 直接使用缓存值
    uint32_t duty_cycle_counts = (uint32_t)((float)g_period_counts_timer3 * duty_percent / 100.0f);
        R_GPT_DutyCycleSet(&g_timer3_ctrl, duty_cycle_counts, Pin);
}

void TIMER4_PWM_Set_Duty(float duty_percent, gpt_io_pin_t Pin)
{
    // 直接使用缓存值
    uint32_t duty_cycle_counts = (uint32_t)((float)g_period_counts_timer4 * duty_percent / 100.0f);
        R_GPT_DutyCycleSet(&g_timer4_ctrl, duty_cycle_counts, Pin);
}
