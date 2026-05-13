/*
 * Encoder.h
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */

#ifndef ENCODER_ENCODER_H_
#define ENCODER_ENCODER_H_

void Encoder_Init(void);
int32_t Encoder_GetPulse_Left(void);
int32_t Encoder_GetPulse_Right(void);
void Encoder_Reset_Left(void);
void Encoder_Reset_Right(void);
float Encoder_GetSpeed_Left(void);    // 返回 cm/s
float Encoder_GetSpeed_Right(void);
void Encoder_UpdateSpeed(void);
#endif /* ENCODER_ENCODER_H_ */
