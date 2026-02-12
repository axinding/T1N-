#ifndef _DAL_EEPROM_H_
#define _DAL_EEPROM_H_

#include <stdint.h>
#include "errcodes.h"

void DAL_eeprom_Init(void);
errcode_t DAL_eeprom_Write(uint16_t blockId, uint8_t* buffer);
errcode_t DAL_eeprom_Read(uint16_t blockId, uint16_t offset, uint8_t* dataBuffer, uint16_t length);

void appl_eeprom_clear_prat_task(void);

#endif //_DAL_EEPROM_H_


