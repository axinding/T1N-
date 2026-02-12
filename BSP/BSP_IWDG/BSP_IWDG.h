#ifndef _BSP_IWDG_H_
#define _BSP_IWDG_H_

#include <stdint.h>
#include "wdg_drv.h"

#define WDG_REFRESHFUNC                   1U

#define WDG_REFRESHINTIME                 1U
#define WDG_REFRESHDELAYTIME              3U


void BSP_IWDG_Init(void);
void BSP_IWDG_Feed(void);


#endif //_BSP_IWDG_H_

