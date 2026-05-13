/*
 * PID.c
 *
 *  Created on: 2026年5月12日
 *      Author: Shawn
 */
#include "PID/PID.h"


void PID_Init(PID_t *PID ,float Kp,float Ki,float Kd,float Outmax,float Outmin,float ErrorIntmax,float ErrorIntmin)
{
    PID->Kp=Kp;
    PID->Ki=Ki;
    PID->Kd=Kd;
    PID->Outmax=Outmax;
    PID->Outmin=Outmin;
    PID->ErrorIntmax=ErrorIntmax;
    PID->ErrorIntmin=ErrorIntmin;

    PID->Error0 = 0;
        PID->Error1 = 0;
        PID->ErrorInt = 0;
        PID->Out = 0;
}

void PID_Update(PID_t* PID)
{
    PID->Error0=PID->Error1;
    PID->Error1=PID->Target- PID->Actual;
    PID->ErrorInt += PID->Error1;

    if(PID->ErrorInt>=PID->ErrorIntmax){PID->ErrorInt=PID->ErrorIntmax;}
    if(PID->ErrorInt<=PID->ErrorIntmin){PID->ErrorInt=PID->ErrorIntmin;}

    PID->Out=PID->Kp * PID->Error1 + PID->Ki * PID->ErrorInt + PID->Kd * (PID->Error1-PID->Error0);

    if(PID->Out>=PID->Outmax){PID->Out=PID->Outmax;}
    if(PID->Out<=PID->Outmin){PID->Out=PID->Outmin;}
}



