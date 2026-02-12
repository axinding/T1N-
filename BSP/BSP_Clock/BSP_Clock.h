#ifndef _BSP_CLOCK_H_
#define _BSP_CLOCK_H_

#include <stdint.h>
#include "clock_drv.h"

extern clock_config_t clockConfig;

void BSP_Clock_Init(void);
uint32_t BSP_Clock_GetFreq(void);

#endif //_BSP_CLOCK_H_

