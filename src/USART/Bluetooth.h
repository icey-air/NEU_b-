/*
 * Bluetooth.h
 *
 *  Created on: 2026年5月13日
 *      Author: Shawn
 */

#ifndef USART_BLUETOOTH_H_
#define USART_BLUETOOTH_H_

#include "hal_data.h"
#include <stdint.h>
#include <stdbool.h>
void Bluetooth_Printf(const char *fmt, ...);
void Bluetooth_Init(void);
bool Bluetooth_Send(uint8_t *data, uint16_t len);
bool Bluetooth_SendString(char *str);
uint8_t Bluetooth_ReceiveByte(uint32_t timeout_ms);
bool Bluetooth_DataAvailable(void);


#endif /* USART_BLUETOOTH_H_ */
