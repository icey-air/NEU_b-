/*
 * MPU6050.c
 *
 *  Created on: 2026年5月13日
 *      Author: Shawn
 */
#include <stdbool.h>
#include "hal_data.h"
#include "TIMER/Timer.h"

#define MPU6050_ADDR      0x68    // 7位地址
#define GYRO_XOUT_H        1
#define GYRO_YOUT_H        2
#define GYRO_ZOUT_H       0x47
#define ACCEL_XOUT_H      0x3B
/* 陀螺仪灵敏度：±2000°/s → 16.4 LSB/(°/s) */
#define GYRO_SCALE        16.4f

/* 互补滤波系数：0.98 依赖陀螺仪，0.02 依赖加速度计 */
#define ALPHA             0.98f

static float yaw = 0.0f;          // 航向角（度）
static uint32_t last_time = 0;    // 上次积分时间


void MPU6050_Init(void)
{
    fsp_err_t err;

    /* 打开 I2C */


    err = R_IIC_MASTER_Open(&g_i2c0_ctrl, &g_i2c0_cfg);
    if (FSP_SUCCESS != err) { __BKPT(); }

    /* 唤醒 MPU6050（退出睡眠） */
    uint8_t tx[2] = {0x6B, 0x00};
    err = R_IIC_MASTER_Write(&g_i2c0_ctrl, tx, 2, false);
    if (FSP_SUCCESS != err) { __BKPT(); }
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);

    /* 设置陀螺仪量程 ±2000°/s */
    tx[0] = 0x1B; tx[1] = 0x18;
    err = R_IIC_MASTER_Write(&g_i2c0_ctrl, tx, 2, false);
    if (FSP_SUCCESS != err) { __BKPT(); }
    R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);

    last_time = 0;
}


void MPU6050_Read_GyroZ(int16_t *gz)
{
    uint8_t reg = GYRO_ZOUT_H;
    uint8_t buf[2];

    R_IIC_MASTER_Write(&g_i2c0_ctrl, &reg, 1, true);
    R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MICROSECONDS);
    R_IIC_MASTER_Read(&g_i2c0_ctrl, buf, 2, false);

    *gz = (int16_t)((buf[0] << 8) | buf[1]);
}


void MPU6050_Read_AccelXY(int16_t *ax_raw, int16_t *ay_raw)
{
    uint8_t reg = ACCEL_XOUT_H;   // 0x3B，加速度计起始地址
    uint8_t buf[4];               // X高、X低、Y高、Y低

    /* 先发寄存器地址，restart=true */
    R_IIC_MASTER_Write(&g_i2c0_ctrl, &reg, 1, true);
    R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MICROSECONDS);

    /* 再读 4 个字节 */
    R_IIC_MASTER_Read(&g_i2c0_ctrl, buf, 4, false);

    *ax_raw = (int16_t)((buf[0] << 8) | buf[1]);
    *ay_raw = (int16_t)((buf[2] << 8) | buf[3]);
}

/**
 * 获取融合后的航向角（直接输出，在 1ms 中断里定期调用）
 * 用法：在你的 10ms 定时中断里调用 MPU6050_Get_Yaw(&yaw_deg)
 */
//TIMER2的中断

void YAW_callback(timer_callback_args_t *p_args)
{
    if (TIMER_EVENT_CYCLE_END == p_args->event)
    {
        // 状态机、MPU6050 读数等
        static uint16_t tick = 0;


        int16_t gz_raw, ax_raw, ay_raw;
        float gz_rate, accel_angle;

            MPU6050_Read_GyroZ(&gz_raw);
            MPU6050_Read_AccelXY(&ax_raw, &ay_raw);
            gz_rate = gz_raw / GYRO_SCALE;   // 角速度 °/s
            accel_angle = atan2f((float)ay_raw, (float)ax_raw) * 180.0f / 3.14159f;

                tick++;
                if (tick >= 10)   // 每 10ms
                {
                    tick = 0;
                    /* 互补滤波 */
                    yaw= 0.98f * (yaw + gz_rate * 0.01f) + 0.02f * accel_angle;


                }

    }
}
float MPU6050_GetYaw(void)
{
    return yaw;
}
//航向PID?
void I2C_mpu6050_callback(i2c_master_callback_args_t *p_args)
{


    (void)p_args;  // 暂不使用
}
