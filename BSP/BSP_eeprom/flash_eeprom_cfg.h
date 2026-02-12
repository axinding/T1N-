#ifndef FLASH_EEPROM_CFG_H
#define FLASH_EEPROM_CFG_H

#include "common.h"

#define DFLASH_EEPROM_BLOCK_COUNT           ZK_EEPROM_BLOCK_NUM
#define DFLASH_UNCONFIG_BLOCK_COUNT         (0U)
#define DFLASH_PART0_BASE_ADDRESS           ZK_EEPROM_PART0_BASE_ADDRESS
#define DFLASH_PART1_BASE_ADDRESS           ZK_EEPROM_PART1_BASE_ADDRESS
#define DFLASH_PART_SIZE                    ZK_EEPROM_PART_SIZE

typedef struct {
    uint16_t blockId;
    uint16_t size;
} flash_eeprom_block_t;

extern const flash_eeprom_block_t g_blockConfig[];
extern void Flash_Eeprom_JobErrorNotification(void);

#endif /* FLASH_EEPROM_CFG_H */



