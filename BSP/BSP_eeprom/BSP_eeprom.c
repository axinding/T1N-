/*
*
--------------------------------------------------------------------------------------------------
|   文件名：BSP_eeprom.c
|   作  者：liyimin
|   日  期：2025-1-21
|   描  述：本质是Dflash，才用软件算法模拟的形式，将Dflash模拟成eeprom来用
|   备  注：
--------------------------------------------------------------------------------------------------
*
*/

/*************************************************************************************************
 *                                           include
 *************************************************************************************************/
#include "BSP_eeprom.h"
#include "common.h"
#include "flash_eeprom.h"
#include "flash_eeprom_cfg.h"
#include "diag_data.h"
#include "diag.h"
/*************************************************************************************************
 *                                           define
 *************************************************************************************************/
// part0和part1的起始地址必须是2K的整数倍
#if (DFLASH_PART0_BASE_ADDRESS % 2048 != 0U || DFLASH_PART1_BASE_ADDRESS % 2048 != 0U)
#error "Incorrect base address configuration"
#endif

// 单个part的大小必须大于10K，且必须是2K的整数倍
#if (DFLASH_PART_SIZE < 0x2800U || DFLASH_PART_SIZE % 2048 != 0U)
#error "Incorrect PART size configuration, the flash size for emulating eeprom must be at least 20K and\
Size must be an integer multiple of 2Kbyte"
#endif

// 超过Dflash的大小,编译会报错
#if ((DFLASH_PART1_BASE_ADDRESS + DFLASH_PART_SIZE) > (0x18000000U + CONFIG_FLASH_DFLASH_SIZE))
#error "Incorrect PART size configuration"
#endif

// 校验起始地址是否允许
#if (DFLASH_PART1_BASE_ADDRESS - DFLASH_PART0_BASE_ADDRESS != DFLASH_PART_SIZE)
#error "Incorrect part start address configuration"
#endif

/*************************************************************************************************
 *                                        static  variable
 *************************************************************************************************/

/*************************************************************************************************
 *                                           variable
 *************************************************************************************************/

/*************************************************************************************************
 *                                        static  function
 *************************************************************************************************/

/*************************************************************************************************
 *                                        function
 *************************************************************************************************/

// Block 配置    0~7是DTC
const flash_eeprom_block_t g_blockConfig[DFLASH_EEPROM_BLOCK_COUNT] = {
    //   id号           大小
    {DTC_ID0, ZK_DTC_SAVE_SIZE},
    {DTC_ID1, ZK_DTC_SAVE_SIZE},
    {DTC_ID2, ZK_DTC_SAVE_SIZE},
    {DTC_ID3, ZK_DTC_SAVE_SIZE},
    {DTC_ID4, ZK_DTC_SAVE_SIZE},
    {DTC_ID5, ZK_DTC_SAVE_SIZE},
    {DTC_ID6, ZK_DTC_SAVE_SIZE},
    {DTC_ID7, ZK_DTC_SAVE_SIZE},

    {EcuSerialNum, DID_F18C_length},
    {VinNum, DID_F190_length}

};

// 工作错误回调
void Flash_Eeprom_JobErrorNotification(void)
{
  // 这个函数是用来处理flash eeprom内部错误的，用户可以添加自己的代码，也可以留空
}

void BSP_eeprom_Init(void)
{
  FLASH_Eeprom_Init();
}

errcode_t BSP_eeprom_Write(uint16_t blockId, uint8_t *buffer)
{
  return FLASH_Eeprom_Write(blockId, buffer);
}

errcode_t BSP_eeprom_Read(uint16_t blockId, uint16_t offset, uint8_t *dataBuffer, uint16_t length)
{
  return FLASH_Eeprom_Read(blockId, offset, dataBuffer, length);
}
