/*
 * PWM.h
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */

#ifndef PWM_PWM_H_
#define PWM_PWM_H_

void TIMER3_PWM_Init(void);
void TIMER4_PWM_Init(void);
void TIMER3_PWM_Set_Duty(uint32_t Duty,gpt_io_pin_t Pin);
void TIMER4_PWM_Set_Duty(uint32_t Duty,gpt_io_pin_t Pin);
#endif /* PWM_PWM_H_ */
