/*
 * ADC.h
 *
 *  Created on: 2026年5月13日
 *      Author: Shawn
 */

#ifndef ADC_ADC_H_
#define ADC_ADC_H_

void ADC_Init(void);
uint16_t ADC_Read(adc_channel_t channel);

#endif /* ADC_ADC_H_ */
