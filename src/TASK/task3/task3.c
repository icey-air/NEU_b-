/*
 * task3.c
 *
 *  Created on: 2026年5月14日
 *      Author: Shawn
 */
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
#include "USART/Bluetooth.h"

#define LED_PIN BSP_IO_PORT_02_PIN_00
#define BUZZER_PIN BSP_IO_PORT_02_PIN_01
#define FIXED_SPEED 30
#define CHANGE_SPEED 5//如果写死用这个宏
#define FIXED_ONE_DISTANCE 100//cm
#define TURNNING_TIME_MAX 3
#define TERM 0.01
#define K_TAKS3 0.1


//extern uint8_t task_id;

PID_t Position_TASK3;

extern volatile float actual_speed_left;
extern volatile float actual_speed_right;


extern float distance;
extern float car_speed;
extern uint8_t binary_data[8];


//循迹的位置模拟量数组
extern float current_position_raw[8];
//循迹的位置模拟量数组
extern uint8_t binary_data[8];

float distanceX[3]={0,0,0};

float L1;//需要extern
float L2;//需要extern


#define HAVELINE 8//需要再次声明

uint8_t MEET_LINE_FLAG[3]={0,0,0};//需要extern

uint8_t L1L2_OK_FLAG=0;//需要extern


void TASK3_Init(void)
{
Motor_Init();
//LED_Init();
//Buzzer_Init();
Bluetooth_Init();
Encoder_Init();
L1=0.0;
L2=0.0;

}

void TASK3_Start(void)//while
{
GRAY_ReadAll_Decimal(current_position_raw);
GRAY_ReadAll_Binary(binary_data);
if(TASK3_Check_Line(binary_data)==HAVELINE)
{
//检测三条黑线的算法
   for(uint8_t i=1;i<=2;i++)
  {

     if(MEET_LINE_FLAG[i-1]==0&&MEET_LINE_FLAG[i]==0)
     {
     MEET_LINE_FLAG[i-1]=1;
     break;
     }
    else if(MEET_LINE_FLAG[i-1]==1&&MEET_LINE_FLAG[i]==0)
     {
     MEET_LINE_FLAG[i]=1;
     break;
     }
    else if(MEET_LINE_FLAG[i-1]==1&&MEET_LINE_FLAG[i]==1)
     {

     }

  }
   //
   if(L1L2_OK_FLAG==1)
   {
       Bluetooth_Printf("L1:%.2f,L2:%.2f",L1,L2);
   }

}

}


void TASK3_Interrupt(void)//IRQ  直接放在IQR 这个函数后面放PID
{
  car_speed=(actual_speed_left+actual_speed_right)/2.0;

  distance+=car_speed*0.02;
  //计算L1L2的算法
  for(uint8_t i=0;i<3;i++)
   {
     if(MEET_LINE_FLAG[i]==1)
      {
       distanceX[i]=distance;
       MEET_LINE_FLAG[i]=2;
      }
    }
 L1=distanceX[1]-distanceX[0];
 L2=distanceX[2]-distanceX[1];
//
  if(L1!=0.0&&L2!=0.0)
  {
   L1L2_OK_FLAG=1;
  }

}















