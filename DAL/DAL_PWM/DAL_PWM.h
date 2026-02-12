#ifndef _DAL_PWM_H_
#define _DAL_PWM_H_

#include <stdint.h>


extern void PWM_HW_Init(void);

extern void PWM_Knob_B_SetValue(uint16_t value);
extern void PWM_LED_I_SetValue(uint16_t value);
extern void PWM_LED_B_SetValue(uint16_t value);

#endif //_DAL_PWM_H_


