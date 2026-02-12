#ifndef _BSP_DFLASH_H_
#define _BSP_DFLASH_H_

#include <stdint.h>
#include "flash_drv.h"


void BSP_Dflash_Erase_Page(uint32_t Erase_Address);
void BSP_Dflash_Write(uint32_t Write_Address, uint8_t* Write_buffer, uint16_t length);
void BSP_Dflash_Read(uint32_t Read_Address, uint8_t* Read_buffer, uint16_t length);


#endif //_BSP_DFLASH_H_


