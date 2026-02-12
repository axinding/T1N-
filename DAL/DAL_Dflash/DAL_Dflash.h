#ifndef _DAL_DFLASH_H_
#define _DAL_DFLASH_H_

#include <stdint.h>

void DAL_Dflash_Erase_Page(uint32_t Erase_Address);
void DAL_Dflash_Write(uint32_t Write_Address, uint8_t* Write_buffer, uint16_t length);
void DAL_Dflash_Read(uint32_t Read_Address, uint8_t* Read_buffer, uint16_t length);


#endif //_DAL_DFLASH_H_


