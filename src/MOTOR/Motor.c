/*
 * Motor.c (TB6612 版本)
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */
#include "hal_data.h"
#include "PWM/PWM.h"
#include <math.h>

/* 编码器参数 */
#define ENCODER_PPR           (13*30)
#define GEAR_RATIO            30.0f
#define WHEEL_DIAMETER        65.0f    // mm
#define WHEEL_CIRCUMFERENCE   (3.14159f * WHEEL_DIAMETER)
#define DISTANCE_PER_PULSE    (WHEEL_CIRCUMFERENCE / (ENCODER_PPR * GEAR_RATIO))

/* PWM 参数 */
//#define PWM_PERIOD            5000
#define MAX_SPEED_CM_S        50.0f

/* ===== TB6612 引脚定义 ===== */
/* 左电机 */
#define PWM_LEFT         GPT_IO_PIN_GTIOCB   // GPT4 A = PWMA
#define LEFT_IN1_PIN     BSP_IO_PORT_03_PIN_02
#define LEFT_IN2_PIN     BSP_IO_PORT_03_PIN_01

/* 右电机 */
#define PWM_RIGHT        GPT_IO_PIN_GTIOCB   // GPT3 A = PWMB
#define RIGHT_IN1_PIN    BSP_IO_PORT_01_PIN_11
#define RIGHT_IN2_PIN    BSP_IO_PORT_01_PIN_12

/* 如果还有 STBY 引脚，也在这里定义 */
// #define STBY_PIN     BSP_IO_PORT_XX_PIN_XX


void Motor_Init(void)
{
    TIMER3_PWM_Init();
    TIMER4_PWM_Init();
    /* 如果有 STBY，拉高使能 */
    // R_IOPORT_PinWrite(&g_ioport_ctrl, STBY_PIN, BSP_IO_LEVEL_HIGH);
}

void Motor_SetSpeed_Left(float Speed_cm_s)
{
    float duty;

    /* 限幅 */
    if (Speed_cm_s > MAX_SPEED_CM_S)   Speed_cm_s = MAX_SPEED_CM_S;
    if (Speed_cm_s < -MAX_SPEED_CM_S)  Speed_cm_s = -MAX_SPEED_CM_S;

    /* cm/s → 占空比百分比 */
    duty = (Speed_cm_s / MAX_SPEED_CM_S) * 100.0f;

    if (duty > 0)
    {
        /* 正转：IN1=H, IN2=L */
        R_IOPORT_PinWrite(&g_ioport_ctrl, LEFT_IN1_PIN, BSP_IO_LEVEL_HIGH);
        R_IOPORT_PinWrite(&g_ioport_ctrl, LEFT_IN2_PIN, BSP_IO_LEVEL_LOW);
        TIMER4_PWM_Set_Duty(duty, PWM_LEFT);
    }
    else if (duty < 0)
    {
        /* 反转：IN1=L, IN2=H */
        R_IOPORT_PinWrite(&g_ioport_ctrl, LEFT_IN1_PIN, BSP_IO_LEVEL_LOW);
        R_IOPORT_PinWrite(&g_ioport_ctrl, LEFT_IN2_PIN, BSP_IO_LEVEL_HIGH);
        TIMER4_PWM_Set_Duty(-duty, PWM_LEFT);
    }
    else
    {
        /* 停止：IN1=L, IN2=L，PWM=0 */
        R_IOPORT_PinWrite(&g_ioport_ctrl, LEFT_IN1_PIN, BSP_IO_LEVEL_LOW);
        R_IOPORT_PinWrite(&g_ioport_ctrl, LEFT_IN2_PIN, BSP_IO_LEVEL_LOW);
        TIMER4_PWM_Set_Duty(0, PWM_LEFT);
    }
}

void Motor_SetSpeed_Right(float Speed_cm_s)
{
    float duty;

        /* 限幅 */
        if (Speed_cm_s > MAX_SPEED_CM_S)   Speed_cm_s = MAX_SPEED_CM_S;
        if (Speed_cm_s < -MAX_SPEED_CM_S)  Speed_cm_s = -MAX_SPEED_CM_S;

        /* cm/s → 占空比百分比 */
        duty = (Speed_cm_s / MAX_SPEED_CM_S) * 100.0f;

        if (duty > 0)
        {
            /* 正转：IN1=H, IN2=L */
            R_IOPORT_PinWrite(&g_ioport_ctrl, RIGHT_IN1_PIN, BSP_IO_LEVEL_HIGH);
            R_IOPORT_PinWrite(&g_ioport_ctrl, RIGHT_IN2_PIN, BSP_IO_LEVEL_LOW);
            TIMER3_PWM_Set_Duty(duty, PWM_RIGHT);
        }
        else if (duty < 0)
        {
            /* 反转：IN1=L, IN2=H */
            R_IOPORT_PinWrite(&g_ioport_ctrl, RIGHT_IN1_PIN, BSP_IO_LEVEL_LOW);
            R_IOPORT_PinWrite(&g_ioport_ctrl, RIGHT_IN2_PIN, BSP_IO_LEVEL_HIGH);
            TIMER3_PWM_Set_Duty(-duty, PWM_RIGHT);
        }
        else
        {
            /* 停止：IN1=L, IN2=L，PWM=0 */
            R_IOPORT_PinWrite(&g_ioport_ctrl, RIGHT_IN1_PIN, BSP_IO_LEVEL_LOW);
            R_IOPORT_PinWrite(&g_ioport_ctrl, RIGHT_IN2_PIN, BSP_IO_LEVEL_LOW);
            TIMER3_PWM_Set_Duty(0, PWM_RIGHT);
        }
}
