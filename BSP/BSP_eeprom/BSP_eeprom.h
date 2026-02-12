#ifndef _BSP_EEPROM_H_
#define _BSP_EEPROM_H_

#include <stdint.h>
#include "flash_drv.h"


void BSP_eeprom_Init(void);

errcode_t BSP_eeprom_Write(uint16_t blockId, uint8_t* buffer);
errcode_t BSP_eeprom_Read(uint16_t blockId, uint16_t offset, uint8_t* dataBuffer, uint16_t length);


#endif //_BSP_EEPROM_H_


