
#ifndef I2C_MPU6050_H_
#define I2C_MPU6050_H_



extern float gyro_offset_z;

void MPU6050_Init(void);
void MPU6050_Calibrate(void);
void MPU6050_Update(void);
float MPU6050_GetYaw(void);
void YAW_callback(timer_callback_args_t *p_args);

#endif
