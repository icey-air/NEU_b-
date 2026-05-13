/*
 * MPU6050.h
 *
 *  Created on: 2026年5月13日
 *      Author: Shawn
 */

#ifndef I2C_MPU6050_H_
#define I2C_MPU6050_H_

void MPU6050_Init(void);
void MPU6050_Read_GyroZ(int16_t *gz);
void MPU6050_Read_AccelXY(int16_t *ax_raw, int16_t *ay_raw);
float MPU6050_GetYaw(void);
#endif /* I2C_MPU6050_H_ */
