#ifndef _BSP_PWM_H_
#define _BSP_PWM_H_

#include "ipwm_drv.h"


#define IPWM_INSTANCE           1U

/*! @brief IPWM0 channel 0 pinmux define */
#define IPWM0_CH0       GPIOC, 6U, GPIO_PIN_MUX_FUN2

/*! @brief System clock frequence define */
#define SYS_CLOCK_FREQ_MHZ      48U

/*! @brief Duty cycle persent define */
#define PERSENT_NUM             100U

/*! @brief square wave frequency(Hz) define */
#define SQUARE_WAVE_FREQ_HZ     1000000U

/*! @brief Duty cycle persent define */
#define DUTY_CYCLE_PERSENT(HIGH, LOW)   (HIGH * PERSENT_NUM / (HIGH + LOW))

/*! @brief wave frequency define */
#define WAVE_FREQ_HZ(PERIOD, PSC)       ((SYS_CLOCK_FREQ_MHZ * SQUARE_WAVE_FREQ_HZ) / (PERIOD * PSC))





#endif //_BSP_PWM_H_

