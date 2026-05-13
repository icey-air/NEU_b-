/*
 * PID.h
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */

#ifndef PID_PID_H_
#define PID_PID_H_

typedef struct
{
    float Kp;
    float Ki;
    float Kd;
    float Error0;
    float Error1;
    float ErrorInt;
    float Out;
    float Target;
    float Actual;
    float ErrorIntmax;
    float ErrorIntmin;
    float Outmax;
    float Outmin;
}PID_t;

void PID_Init(PID_t *PID ,float Kp,float Ki,float Kd,float Outmax,float Outmin,float ErrorIntmax,float ErrorIntmin);
void PID_Update(PID_t* PID);


#endif /* PID_PID_H_ */
