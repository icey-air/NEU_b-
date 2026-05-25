/*
 * MPU6050.c
 *
 *  Created on: 2026年5月13日
 *      Author: Shawn
 */
#include <stdint.h>
#include "TIMER/Timer.h"
#include "hal_data.h"
#include "MPU6050.h"
#include <stdbool.h>
#include <math.h>
#include "LED/LED.h"
#include "stdlib.h"
#include "USART/USART.h"

#define GYRO_SENSITIVITY_250    131.0f
#define CALIBRATION_SAMPLES     2000

/* MPU6050寄存器 */
#define MPU6050_PWR_MGMT_1      0x6B
#define MPU6050_GYRO_CONFIG     0x1B
#define MPU6050_GYRO_ZOUT_H     0x47

/* I2C通信标志 */
static volatile bool g_i2c_done = false;

/* 陀螺仪数据 */
float gyro_offset_z = 0.0f;
float yaw_angle = 0.0f;




/* I2C回调函数 */
void I2C_MPU6050_callback(i2c_master_callback_args_t *p_args)
{
    if (p_args->event == I2C_MASTER_EVENT_TX_COMPLETE ||
        p_args->event == I2C_MASTER_EVENT_RX_COMPLETE)
    {

        g_i2c_done = true;

    }
}

void MPU6050_Read(uint8_t reg, uint8_t len, uint8_t *data)
{
    R_SCI_I2C_Write(&g_i2c0_ctrl, &reg, 1, true);
    R_BSP_SoftwareDelay(2, BSP_DELAY_UNITS_MILLISECONDS);   // 等待写完成
    R_SCI_I2C_Read(&g_i2c0_ctrl, data, len, false);
    R_BSP_SoftwareDelay(2, BSP_DELAY_UNITS_MILLISECONDS);   // 等待读完成
}

void MPU6050_Write(uint8_t reg, uint8_t data)
{
    uint8_t buf[2] = {reg, data};
    R_SCI_I2C_Write(&g_i2c0_ctrl, buf, 2, false);
    R_BSP_SoftwareDelay(2, BSP_DELAY_UNITS_MILLISECONDS);
}


void MPU6050_Init(void)
{
    fsp_err_t err;
    err = R_SCI_I2C_Open(&g_i2c0_ctrl, &g_i2c0_cfg);
    if (err == FSP_SUCCESS)
    {
        LED_ON(BSP_IO_PORT_01_PIN_10);
    }

    // 验证通信
    uint8_t who;
    MPU6050_Read(0x75, 1, &who);
    UART_Printf("WHO_AM_I: 0x%02X (should be 0x68)\r\n", who);
    if (who != 0x68 && who != 0x69)
    {
        UART_Printf("MPU6050 not found! Check wiring/address.\r\n");
        while(1);
    }

    // 唤醒并设置量程
    MPU6050_Write(MPU6050_PWR_MGMT_1, 0x00);
    R_BSP_SoftwareDelay(100, BSP_DELAY_UNITS_MILLISECONDS);
    MPU6050_Write(MPU6050_GYRO_CONFIG, 0x00);   // ±250°/s
    R_BSP_SoftwareDelay(50, BSP_DELAY_UNITS_MILLISECONDS);
}

void MPU6050_Calibrate(void)
{
    uint8_t buf[2];
    int16_t GYROZ_raw;
    int32_t sum_z = 0;

    // 丢弃前 50 次，等待传感器稳定
    for (int i = 0; i < 50; i++)
    {
        MPU6050_Read(MPU6050_GYRO_ZOUT_H, 2, buf);
        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
    }

    // 采样 1000 次
    for (int i = 0; i < 1000; i++)
    {
        MPU6050_Read(MPU6050_GYRO_ZOUT_H, 2, buf);
        GYROZ_raw = (int16_t)((buf[0] << 8) | buf[1]);
        sum_z += GYROZ_raw;
        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
    }

    gyro_offset_z = (float)sum_z / 1000.0f;
    yaw_angle = 0.0f;
}

#define INTERGRAL_TERM  0.2f
void MPU6050_Update(void)
{
    uint8_t buf[2];
    int16_t GYROZ_raw;
    float GYROZ_du_per_s;

    MPU6050_Read(MPU6050_GYRO_ZOUT_H, 2, buf);
    GYROZ_raw = (int16_t)((buf[0] << 8) | buf[1]);

    GYROZ_du_per_s = (GYROZ_raw - gyro_offset_z) / GYRO_SENSITIVITY_250;

    /* 死区滤波：静止时角速度在 ±0.3°/s 以内视为 0 */
    if (GYROZ_du_per_s > -2 && GYROZ_du_per_s < 2)
    {
        GYROZ_du_per_s = 0.0f;
    }

    /* 积分累加（主循环周期 200ms） */
    yaw_angle += GYROZ_du_per_s * 0.2f;

    /* 归一化到 ±180° */
    while (yaw_angle > 180.0f)  yaw_angle -= 360.0f;
    while (yaw_angle < -180.0f) yaw_angle += 360.0f;
}


float MPU6050_GetYaw(void)
{
    return yaw_angle;
}

void YAW_callback(timer_callback_args_t *p_args)
{
    (void)p_args;

}
