/*
 * task1.c
 *
 *  Created on: 2026年5月13日
 *      Author: Shawn
 */
//1.绕场地走一圈 （t<15s）
//通过转弯次数来判断走没走完成
#include "hal_data.h"
#include "LED/LED.h"
#include "MOTOR/Motor.h"
#include "USART/USART.h"
#include "ENCODER/Encoder.h"
#include "TIMER/Timer.h"
#include "PWM/PWM.h"
#include "I2C/MPU6050.h"
#include "ADC/Photocube.h"
#include "BUZZER/Buzzer.h"


#define LED_PIN BSP_IO_PORT_02_PIN_00
#define BUZZER_PIN BSP_IO_PORT_02_PIN_01
#define FIXED_SPEED 30

void TASK1_Start(void)
{
    Motor_Init();
    LED_ON(LED_PIN);
    Buzzer_ON(BUZZER_PIN);

    while(1)
    {
    Motor_SetSpeed_Left(FIXED_SPEED);
    Motor_SetSpeed_Left(FIXED_SPEED);
    }
}

