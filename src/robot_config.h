/*
 * robot_config.h
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */

#ifndef ROBOT_CONFIG_H_
#define ROBOT_CONFIG_H_

/* 编码器参数 */
#define ENCODER_PPR           13
#define GEAR_RATIO            30.0f
#define WHEEL_DIAMETER        65.0f    // mm
#define WHEEL_CIRCUMFERENCE   (3.14159f * WHEEL_DIAMETER)
#define DISTANCE_PER_PULSE    (WHEEL_CIRCUMFERENCE / (ENCODER_PPR * GEAR_RATIO))

/* PWM 参数 */
#define PWM_PERIOD            5000
#define MAX_SPEED_CM_S        50.0f

#endif /* ROBOT_CONFIG_H_ */
