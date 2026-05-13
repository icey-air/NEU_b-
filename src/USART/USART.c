#include "hal_data.h"
#include "USART.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>    // ← vsnprintf
#include <stdlib.h>

void UART_Printf(const char *fmt, ...)
{
    char buf[128];           // 栈缓冲区，够用
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    UART_SendString(buf);
}










/* 发送完成标志 */
static volatile bool tx_complete = false;

/* 接收 FIFO */
#define UART_RX_BUF_SIZE 128
static uint8_t rx_buf[UART_RX_BUF_SIZE];
static volatile uint16_t rx_head = 0;
static volatile uint16_t rx_tail = 0;

/* FIFO 辅助函数 */
static inline bool rx_fifo_is_empty(void)
{
    return (rx_head == rx_tail);
}

static inline bool rx_fifo_is_full(void)
{
    return ((rx_head + 1) % UART_RX_BUF_SIZE) == rx_tail;
}

static void rx_fifo_put(uint8_t ch)
{
    if (!rx_fifo_is_full())
    {
        rx_buf[rx_head] = ch;
        rx_head = (rx_head + 1) % UART_RX_BUF_SIZE;
    }
}

static uint8_t rx_fifo_get(void)
{
    uint8_t ch = rx_buf[rx_tail];
    rx_tail = (rx_tail + 1) % UART_RX_BUF_SIZE;
    return ch;
}

/* UART3 中断回调 */
void uart3_callback(uart_callback_args_t *p_args)
{
    switch (p_args->event)
    {
        case UART_EVENT_TX_COMPLETE:
            tx_complete = true;
            break;

        case UART_EVENT_RX_CHAR:
            rx_fifo_put((uint8_t)p_args->data);
            {
                volatile static uint8_t next_ch;
                R_SCI_UART_Read(&g_uart3_ctrl, (uint8_t *)&next_ch, 1);
            }
            break;

        default:
            break;
    }
}

/* 初始化 UART3 */
void UART_Init(void)
{
    fsp_err_t err;

    err = R_SCI_UART_Open(&g_uart3_ctrl, &g_uart3_cfg);
    if (FSP_SUCCESS != err) { while (1); }

    {
        volatile static uint8_t first_ch;
        err = R_SCI_UART_Read(&g_uart3_ctrl, (uint8_t *)&first_ch, 1);
        if (FSP_SUCCESS != err) { while (1); }
    }
}

/* 发送数据 */
bool UART_Send(uint8_t *data, uint16_t len)
{
    fsp_err_t err;

    tx_complete = false;
    err = R_SCI_UART_Write(&g_uart3_ctrl, data, len);
    if (FSP_SUCCESS != err) return false;

    while (tx_complete == false);
    return true;
}

/* 发送字符串 */
bool UART_SendString(char *str)
{
    return UART_Send((uint8_t *)str, strlen(str));
}

/* 接收一个字节 */
uint8_t UART_ReceiveByte(uint32_t timeout_ms)
{
    uint32_t tick_start = 0;

    while (rx_fifo_is_empty())
    {
        if (timeout_ms > 0)
        {
            R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
            tick_start++;
            if (tick_start >= timeout_ms) return 0;
        }
    }
    return rx_fifo_get();
}

/* 接收指定长度 */
uint16_t UART_Receive(uint8_t *buf, uint16_t len, uint32_t timeout_ms)
{
    uint16_t count = 0;
    uint32_t tick_start = 0;

    while (count < len)
    {
        if (!rx_fifo_is_empty())
        {
            buf[count++] = rx_fifo_get();
            tick_start = 0;
        }
        else
        {
            if (timeout_ms > 0)
            {
                R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
                tick_start++;
                if (tick_start >= timeout_ms) break;
            }
        }
    }
    return count;
}

/* 查询是否有数据 */
bool UART_DataAvailable(void)
{
    return !rx_fifo_is_empty();
}

