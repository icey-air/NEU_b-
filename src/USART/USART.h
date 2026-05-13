/*
 * USART.h
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */

#ifndef USART_USART_H_
#define USART_USART_H_

#include "hal_data.h"
#include <stdint.h>
#include <stdbool.h>

void UART_Printf(const char *fmt, ...);

/* 初始化串口，放在 hal_entry 开头调用 */
void UART_Init(void);

/* 发送指定长度的数据，阻塞等待发送完成 */
bool UART_Send(uint8_t *data, uint16_t len);

/* 发送字符串，阻塞发送 */
bool UART_SendString(char *str);

/* 接收一个字节，阻塞等待（超时返回 0） */
uint8_t UART_ReceiveByte(uint32_t timeout_ms);

/* 接收指定长度的数据，阻塞等待（返回实际收到的字节数） */
uint16_t UART_Receive(uint8_t *buf, uint16_t len, uint32_t timeout_ms);

/* 查询是否有数据收到（非阻塞，立刻返回） */
bool UART_DataAvailable(void);

/* printf 重定向支持 */
int __io_putchar(int ch);


#endif /* USART_USART_H_ */
