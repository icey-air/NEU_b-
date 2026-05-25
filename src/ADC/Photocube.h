/*
 * Photocube.h
 *
 *  Created on: 2026年5月13日
 *      Author: Shawn
 */
#include "hal_data.h"
#ifndef ADC_PHOTOCUBE_H_
#define ADC_PHOTOCUBE_H_


void Photocube_Init(void);
uint16_t GRAY_ReadSingleChannel(uint8_t channel);
void GRAY_ReadAll(uint16_t *buffer);
void GRAY_ReadAll_Binary(uint8_t *binary_out);
uint8_t GRAY_IsLineDetected(uint8_t *binary_data);
float TrackSensor_GetPosition(uint8_t sensor_state[8]);
void GRAY_ReadAll_Decimal(float *decimal_out);
float TrackSensor_GetPosition_1(float sensor_state[8]);
uint16_t TASK3_Check_Line(uint8_t binary_data[8]);
#endif /* ADC_PHOTOCUBE_H_ */
