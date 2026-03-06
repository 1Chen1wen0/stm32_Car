#include "stdint.h"
#ifndef __MOTOR_H
#define __MOTOR_H

void MotorInit(void);
void Motor_SetPWM(uint8_t n,int8_t Speed);


#endif
