/*
 * Motor.c
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */
#include "hal_data.h"
#include "PWM/PWM.h"
#include <math.h>

/* 编码器参数 */
#define ENCODER_PPR           13
#define GEAR_RATIO            30.0f
#define WHEEL_DIAMETER        65.0f    // mm
#define WHEEL_CIRCUMFERENCE   (3.14159f * WHEEL_DIAMETER)
#define DISTANCE_PER_PULSE    (WHEEL_CIRCUMFERENCE / (ENCODER_PPR * GEAR_RATIO))

/* PWM 参数 */
#define PWM_PERIOD            5000
#define MAX_SPEED_CM_S        50.0f

/* GPT 输出口 */
#define PWM_LEFT_A    GPT_IO_PIN_GTIOCA   // GPT4 A = 左电机 AIN1
#define PWM_LEFT_B    GPT_IO_PIN_GTIOCB   // GPT4 B = 左电机 AIN2
#define PWM_RIGHT_A   GPT_IO_PIN_GTIOCA   // GPT3 A = 右电机 BIN1
#define PWM_RIGHT_B   GPT_IO_PIN_GTIOCB   // GPT3 B = 右电机 BIN2


void Motor_Init(void)
{
    TIMER3_PWM_Init();
    TIMER4_PWM_Init();
}

void Motor_SetSpeed_Left(float Speed_cm_s)
{
    uint32_t pwm_value;
    float duty;

    /* 限幅 */
    if (Speed_cm_s > MAX_SPEED_CM_S)   Speed_cm_s = MAX_SPEED_CM_S;
    if (Speed_cm_s < -MAX_SPEED_CM_S)  Speed_cm_s = -MAX_SPEED_CM_S;

    /* cm/s → 占空比百分比 */
    duty = (Speed_cm_s / MAX_SPEED_CM_S) * 100.0f;

    if (duty > 0)
        {
            /* 正转 */
            pwm_value = (uint32_t)(duty / 100.0f * PWM_PERIOD);
            TIMER4_PWM_Set_Duty(pwm_value, PWM_LEFT_A);
            TIMER4_PWM_Set_Duty(0,         PWM_LEFT_B);
        }
        else if (duty < 0)
        {
            /* 反转 */
            pwm_value = (uint32_t)((-duty) / 100.0f * PWM_PERIOD);
            TIMER4_PWM_Set_Duty(0,         PWM_LEFT_A);
            TIMER4_PWM_Set_Duty(pwm_value, PWM_LEFT_B);
        }
        else
        {
            /* 停止 */
            TIMER4_PWM_Set_Duty(0, PWM_LEFT_A);
            TIMER4_PWM_Set_Duty(0, PWM_LEFT_B);
        }
}

void Motor_SetSpeed_Right(float Speed_cm_s)
{
    uint32_t pwm_value;
    float duty;

    if (Speed_cm_s > MAX_SPEED_CM_S)   Speed_cm_s = MAX_SPEED_CM_S;
    if (Speed_cm_s < -MAX_SPEED_CM_S)  Speed_cm_s = -MAX_SPEED_CM_S;

    duty = (Speed_cm_s / MAX_SPEED_CM_S) * 100.0f;

    if (duty > 0)
        {
            pwm_value = (uint32_t)(duty / 100.0f * PWM_PERIOD);
            TIMER3_PWM_Set_Duty(pwm_value, PWM_RIGHT_A);
            TIMER3_PWM_Set_Duty(0,         PWM_RIGHT_B);
        }
        else if (duty < 0)
        {
            pwm_value = (uint32_t)((-duty) / 100.0f * PWM_PERIOD);
            TIMER3_PWM_Set_Duty(0,         PWM_RIGHT_A);
            TIMER3_PWM_Set_Duty(pwm_value, PWM_RIGHT_B);
        }
        else
        {
            TIMER3_PWM_Set_Duty(0, PWM_RIGHT_A);
            TIMER3_PWM_Set_Duty(0, PWM_RIGHT_B);
        }
}
