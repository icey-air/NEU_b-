#include "Bluetooth.h"
#include <string.h>
#include <stdbool.h>

static volatile bool tx_done = false;

#define BT_RX_BUF_SIZE 128
static uint8_t rx_buf[BT_RX_BUF_SIZE];
static volatile uint16_t rx_head = 0;
static volatile uint16_t rx_tail = 0;

/* FIFO */
static inline bool rx_fifo_empty(void) { return (rx_head == rx_tail); }
static inline bool rx_fifo_full(void)  { return ((rx_head + 1) % BT_RX_BUF_SIZE) == rx_tail; }

static void rx_fifo_put(uint8_t ch)
{
    if (!rx_fifo_full()) {
        rx_buf[rx_head] = ch;
        rx_head = (rx_head + 1) % BT_RX_BUF_SIZE;
    }
}

static uint8_t rx_fifo_get(void)
{
    uint8_t ch = rx_buf[rx_tail];
    rx_tail = (rx_tail + 1) % BT_RX_BUF_SIZE;
    return ch;
}

/* 回调 */
void bluetooth_callback(uart_callback_args_t *p_args)
{
    switch (p_args->event) {
        case UART_EVENT_TX_COMPLETE:
            tx_done = true;
            break;
        case UART_EVENT_RX_CHAR:
            rx_fifo_put((uint8_t)p_args->data);
            {
                volatile static uint8_t next;
                R_SCI_UART_Read(&g_uart_bt_ctrl, (uint8_t *)&next, 1);
            }
            break;
        default: break;
    }
}

/* 初始化 */
void Bluetooth_Init(void)
{
    fsp_err_t err;

    err = R_SCI_UART_Open(&g_uart_bt_ctrl, &g_uart_bt_cfg);
    if (FSP_SUCCESS != err) { while(1); }

    volatile static uint8_t first;
    err = R_SCI_UART_Read(&g_uart_bt_ctrl, (uint8_t *)&first, 1);
    if (FSP_SUCCESS != err) { while(1); }
}

/* 发送字节 */
bool Bluetooth_Send(uint8_t *data, uint16_t len)
{
    tx_done = false;
    if (FSP_SUCCESS != R_SCI_UART_Write(&g_uart_bt_ctrl, data, len))
        return false;
    while (!tx_done);
    return true;
}

/* 发送字符串 */
bool Bluetooth_SendString(char *str)
{
    return Bluetooth_Send((uint8_t *)str, strlen(str));
}

/* 接收一个字节 */
uint8_t Bluetooth_ReceiveByte(uint32_t timeout_ms)
{
    uint32_t t = 0;
    while (rx_fifo_empty()) {
        if (timeout_ms > 0) {
            R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
            if (++t >= timeout_ms) return 0;
        }
    }
    return rx_fifo_get();
}

/* 查询是否有数据 */
bool Bluetooth_DataAvailable(void)
{
    return !rx_fifo_empty();
}
