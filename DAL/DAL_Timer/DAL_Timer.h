#ifndef _DAL_TIMER_H_
#define _DAL_TIMER_H_

#include <stdint.h>

void DAL_Timer_Init(void);

uint32_t DAL_Check_TimeOut(uint32_t t_Start, uint32_t t_Now);




#endif //_DAL_TIMER_H_


