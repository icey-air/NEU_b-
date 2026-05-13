/*
 * Encoder.c
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */
#include  "hal_data.h"

/* 编码器参数 */
#define ENCODER_PPR           13
#define GEAR_RATIO            30.0f
#define WHEEL_DIAMETER        65.0f    // mm
#define WHEEL_CIRCUMFERENCE   (3.14159f * WHEEL_DIAMETER)
#define DISTANCE_PER_PULSE    (WHEEL_CIRCUMFERENCE / (ENCODER_PPR * GEAR_RATIO))

/* PWM 参数 */
#define PWM_PERIOD            5000
#define MAX_SPEED_CM_S        50.0f

#define LEFT_ENCODER_A_PIN    BSP_IO_PORT_01_PIN_01   // P101 → IRQ1
#define LEFT_ENCODER_B_PIN    BSP_IO_PORT_01_PIN_00   // P100 → IRQ2
#define RIGHT_ENCODER_A_PIN   BSP_IO_PORT_00_PIN_00   // P000 → IRQ6
#define RIGHT_ENCODER_B_PIN   BSP_IO_PORT_00_PIN_01   // P001 → IRQ7


static volatile int32_t left_pulse  = 0;
static volatile int32_t right_pulse = 0;
/* 左编码器回调（IRQ0 A相 + IRQ1 B相 共用） */
/* 左编码器回调 */
/* 上一次的脉冲数，用来算增量 */
static int32_t last_left  = 0;
static int32_t last_right = 0;
 volatile float actual_speed_left  = 0.0f;
 volatile float actual_speed_right = 0.0f;
/* 在 1ms 定时中断里每 10ms 调一次这个更新函数 */
void Encoder_UpdateSpeed(void)
{
    int32_t cur_left  = left_pulse;
    int32_t cur_right = right_pulse;

    int32_t delta_left  = cur_left  - last_left;
    int32_t delta_right = cur_right - last_right;

    last_left  = cur_left;
    last_right = cur_right;

    /* 10ms 内走的距离 (mm) → 速度 (mm/s) → 速度 (cm/s) */
    actual_speed_left  = (delta_left  * DISTANCE_PER_PULSE * 100.0f) / 0.01f;  // cm/s
    actual_speed_right = (delta_right * DISTANCE_PER_PULSE * 100.0f) / 0.01f;
}


void encoder_left_callback(external_irq_callback_args_t *p_args)
{
    bsp_io_level_t level_b, level_a;

    if (p_args->channel == 1)  // IRQ1 = 左 A 相
    {
        R_IOPORT_PinRead(&g_ioport_ctrl, LEFT_ENCODER_B_PIN, &level_b);
        if (level_b == BSP_IO_LEVEL_HIGH)
            left_pulse++;
        else
            left_pulse--;
    }
    else if (p_args->channel == 2)  // IRQ2 = 左 B 相
    {
        R_IOPORT_PinRead(&g_ioport_ctrl, LEFT_ENCODER_A_PIN, &level_a);
        if (level_a == BSP_IO_LEVEL_LOW)
            left_pulse++;
        else
            left_pulse--;
    }
}

/* 右编码器回调 */
void encoder_right_callback(external_irq_callback_args_t *p_args)
{
    bsp_io_level_t level_b, level_a;

    if (p_args->channel == 6)  // IRQ6 = 右 A 相
    {
        R_IOPORT_PinRead(&g_ioport_ctrl, RIGHT_ENCODER_B_PIN, &level_b);
        if (level_b == BSP_IO_LEVEL_HIGH)
            right_pulse++;
        else
            right_pulse--;
    }
    else if (p_args->channel == 7)  // IRQ7 = 右 B 相
    {
        R_IOPORT_PinRead(&g_ioport_ctrl, RIGHT_ENCODER_A_PIN, &level_a);
        if (level_a == BSP_IO_LEVEL_LOW)
            right_pulse++;
        else
            right_pulse--;
    }
}

void Encoder_Init(void)
{
    fsp_err_t err;

    err = R_ICU_ExternalIrqOpen(&g_encoder_left_a_ctrl, &g_encoder_left_a_cfg);
    if (FSP_SUCCESS != err) { __BKPT(); }
    err = R_ICU_ExternalIrqEnable(&g_encoder_left_a_ctrl);
    if (FSP_SUCCESS != err) { __BKPT(); }

    err = R_ICU_ExternalIrqOpen(&g_encoder_left_b_ctrl, &g_encoder_left_b_cfg);
    if (FSP_SUCCESS != err) { __BKPT(); }
    err = R_ICU_ExternalIrqEnable(&g_encoder_left_b_ctrl);
    if (FSP_SUCCESS != err) { __BKPT(); }

    err = R_ICU_ExternalIrqOpen(&g_encoder_right_a_ctrl, &g_encoder_right_a_cfg);
    if (FSP_SUCCESS != err) { __BKPT(); }
    err = R_ICU_ExternalIrqEnable(&g_encoder_right_a_ctrl);
    if (FSP_SUCCESS != err) { __BKPT(); }

    err = R_ICU_ExternalIrqOpen(&g_encoder_right_b_ctrl, &g_encoder_right_b_cfg);
    if (FSP_SUCCESS != err) { __BKPT(); }
    err = R_ICU_ExternalIrqEnable(&g_encoder_right_b_ctrl);
    if (FSP_SUCCESS != err) { __BKPT(); }
}

int32_t Encoder_GetPulse_Left(void)
{
    return left_pulse;
}

int32_t Encoder_GetPulse_Right(void)
{
    return right_pulse;
}

void Encoder_Reset_Left(void)
{
    left_pulse = 0;
}

void Encoder_Reset_Right(void)
{
    right_pulse = 0;
}
float Encoder_GetSpeed_Left(void)
{
    return actual_speed_left;
}

float Encoder_GetSpeed_Right(void)
{
    return actual_speed_right;
}
