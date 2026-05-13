/*
 * ADC.c
 *
 *  Created on: 2026年5月13日
 *      Author: Shawn
 */
#include "hal_data.h"
#include <stdbool.h>
#include <stdint.h>
//P002做ADC口
// 这个全局标志位非常重要，它告诉主程序“ADC转换已经完成，可以读数据了”
static volatile bool adc_done = false;
void ADC_callback(adc_callback_args_t *p_args)
{
    FSP_PARAMETER_NOT_USED(p_args); // 避免编译器报警
    adc_done = true;
}

void ADC_Init(void)
{
    fsp_err_t err;

    err = R_ADC_Open(&g_adc0_ctrl, &g_adc0_cfg);
    if (FSP_SUCCESS != err) { __BKPT(); }

    err = R_ADC_ScanCfg(&g_adc0_ctrl, &g_adc0_channel_cfg);
    if (FSP_SUCCESS != err) { __BKPT(); }
}

uint16_t ADC_Read(adc_channel_t channel)
{
    uint16_t val = 0;

    adc_done = false;
    R_ADC_ScanStart(&g_adc0_ctrl);
    while (!adc_done);
    R_ADC_Read(&g_adc0_ctrl, channel, &val);

    return val;
}
