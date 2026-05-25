/*
 * task1.c
 *
 *  Created on: 2026年5月13日
 *      Author: Shawn
 */
//1.绕场地走一圈 （t<15s）
//dead code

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
#include "PID/PID.h"

#define LED_PIN BSP_IO_PORT_02_PIN_00
#define BUZZER_PIN BSP_IO_PORT_02_PIN_01
#define FIXED_SPEED 30
#define CHANGE_SPEED 5//如果写死用这个宏
#define FIXED_ONE_DISTANCE 100//cm
#define TURNNING_TIME_MAX 3
#define TERM 0.01
#define K_TAKS1 0.1

//extern uint8_t task_id;

float car_distance;
float change_speed;

uint8_t turnnig_time =0;
volatile int16_t speed_left_target=FIXED_SPEED;//全局变量 最好后续把速度都表上任务1 2 3 4作区分
volatile int16_t speed_right_target=FIXED_SPEED;

PID_t Position_TASK1;

//uint16_t white[8]={161,271,253,279,250,309,230,170};
//uint16_t black[8]={94,95,97,95,97,99,97,99};


uint16_t raw_data_TASK1[8];
uint8_t binary_data_TASK1[8];

void TASK1_Init(void)
{

    Motor_Init();
    LED_ON(LED_PIN);
    Buzzer_ON(BUZZER_PIN);
    Encoder_Init();
    Photocube_Init();
    Timer1_Init();
    Position_TASK1.Target=0;

    Position_TASK1.Kp=0.5f
            ;
    Position_TASK1.Ki=0.0f;
    Position_TASK1.Kd=0.1f;
    Position_TASK1.ErrorIntmax=0;
    Position_TASK1.ErrorIntmin=0;
    Position_TASK1.Outmax=0;
    Position_TASK1.Outmin=0;
}

void TASK1_Start(void)
{


    GRAY_ReadAll(raw_data_TASK1);
    GRAY_ReadAll_Binary(binary_data_TASK1);


}



