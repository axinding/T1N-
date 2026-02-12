#ifndef _DAL_PMC_H_
#define _DAL_PMC_H_

#include <stdint.h>



uint8_t appl_read_then_get_kl15(void); 
void read_kl15_state(uint8_t * ptr);
void mcu_enter_low_power_mode(void);





















#endif 

