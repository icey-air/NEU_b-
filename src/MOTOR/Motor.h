/*
 * Motor.h
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */
#include "hal_data.h"
#ifndef MOTOR_MOTOR_H_
#define MOTOR_MOTOR_H_
void Motor_Init(void);
void Motor_SetSpeed_Left(int16_t Speed);
void Motor_SetSpeed_Right(int16_t Speed);

#endif /* MOTOR_MOTOR_H_ */
