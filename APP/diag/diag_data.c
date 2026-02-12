/*
************************************************************************************************
*   File Name       :appl_diag_did.c
************************************************************************************************
*   Description     :This is the .c file for
*
************************************************************************************************
*   Revision History:
*
*   Version       Date         Initials     CR#           Descriptions
*   ---------   -----------  ------------  ----------  ---------------
*   1.0                                      N/A         Original
*
*
************************************************************************************************
*/

/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
#include "appl_can.h"
#include "appl_hall_hw.h"
#include "diag_data.h"
#include <string.h>
#include "DAL_eeprom.h"
#include "BSP_eeprom.h"
#include "DAL_Dflash.h"
#include "DAL_IWDG.h"
#include "BSP_Dflash.h"
#include "diag.h"
#include "common.h"
#include "Dcm.h"
const GLUINT8 DID_VehManSparePartNum[14] __attribute__((aligned(4))) = {'1', '5', '6', '0', '0', '0', '4', '2', '8', 'A', 'A', ' ', ' '};                       /* 0xF187 13byte */
GLUINT8 DID_SysSupplier[3] = {'7', 'E', 'Q'};                                                                                                                   /* 0xF18A  */
GLUINT8 DID_EcuSerialNum[16] __attribute__((aligned(4))) = {0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20};    /* 0xF18C 16byte*/
GLUINT8 DID_Vin[17] __attribute__((aligned(4))) = {0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20}; /* 0xF190 17bytes */
const GLUINT8 DID_HwVersionNum[10] = {'0', '.', '0', '.', '2', ' ', ' ', ' ', ' ', ' '};                                                                        /* 0xF191 */
GLUINT8 DID_SwVersionNum[10] = {'0', '1', '.', '0', '0', '.', '0', '0', ' ', ' '};                                                                              /* 0xF194 */
GLUINT8 DID_InternalSwVersionNum[16] = {'T', '1', 'N', ' ', ' ', 'I', 'M', ' ', 'S', 'W', '0', '4', ' ', ' ', ' ', ' '};                                        /* 0x1001 */
GLUINT8 DID_PowerVoltage[2] = {0x20, 0x20};                                                                                                                     /* 0xFD00 */

GLUINT8 DID_hall_sensor_active_state[1] = {0x00}; /* 0xCF10 */
GLUINT8 DID_park_button_advalue[1] = {0x00};      /* 0xCF12 */
GLUINT8 DID_warning_sts[1] = {0x00};              /* 0xCF13 */

/**************************************************************************************************
 * PUBLIC FUNCTION
 **************************************************************************************************/
/***************************************************************************************************
 * Function Name:    diag_data_init
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_data_init(void)
{
  diag_data_eeprom_init();
}

/**************************************************************************************************
 * PUBLIC FUNCTION
 **************************************************************************************************/
/***************************************************************************************************
 * Function Name:    diag_data_eeprom_init
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_data_eeprom_init(void)
{
  uint8 size = 0;
  size = sizeof(need_save);
  DAL_Dflash_Read(BootAndAPPUse_Addr, (uint8_t *)&need_save, size); // 读出首地址为0x1800F800的一页数据

  if ((0x55 != need_save.FristEepinit[0]) && (0xAA != need_save.FristEepinit[1])) // 判断是否首次上电
  {

    // 把初始化的数据传给need_save
    need_save.PgrmCounter[0] = 0x0;
    need_save.PgrmAttempCounter[0] = 0x0;
    need_save.FristEepinit[0] = 0x55; // 初始化首次上电Dflash标志位
    need_save.FristEepinit[1] = 0xAA;
    DAL_IWDG_Feed();                                                   // 喂狗
    DAL_Dflash_Erase_Page(BootAndAPPUse_Addr);                         // 擦除首地址为0x1800F800的一页数据
    DAL_Dflash_Write(BootAndAPPUse_Addr, (uint8_t *)&need_save, size); // 写入数据
    DAL_IWDG_Feed();                                                   // 喂狗
  }
}

/***************************************************************************************************
 * Function Name:    diag_data_read_EcuSerialNum
 *
 * Description:      This function is read Ecu Serial Number 0xF18C 16bytes
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_data_read_EcuSerialNum(void)
{
  DAL_eeprom_Read(EcuSerialNum, NO_OFFSET, ((uint8_t *)(void *)&DID_EcuSerialNum), 16);
}

/***************************************************************************************************
 * Function Name:    diag_data_write_EcuSerialNum
 *
 * Description:      This function is write Ecu Serial Number 0xF18C 16bytes
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_data_write_EcuSerialNum(void)
{
  DAL_eeprom_Write(EcuSerialNum, (uint8_t *)((void *)&DID_EcuSerialNum));
}

/***************************************************************************************************
 * Function Name:    diag_data_read_Vin
 *
 * Description:      This function is read VIN  0xF190 17bytes
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_data_read_Vin(void)
{
  DAL_eeprom_Read(VinNum, NO_OFFSET, ((uint8_t *)(void *)&DID_Vin), 17);
}
/***************************************************************************************************
 * Function Name:    diag_data_write_Vin
 *
 * Description:      This function is write VIN  0xF190 17bytes
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_data_write_Vin(uint16_t blockId,uint8_t* data,uint16_t length)
{
  GLUINT8 i = 0;
  GLUINT8 write_sts = 0;//读eeprom结果
  GLUINT8 read_sts = 0;//读eeprom结果
  GLUINT8 vin_data_backup[length];//VIN码数据备份
  GLUINT8 vin_write_data[length];//写VIN码数据
  
  memcpy(vin_write_data, &data[2], length); //从data中取出写入的数据 诊断请求报文的第2个字节开始
  memcpy(vin_data_backup, &data[2], length);//从data中取出写入的数据 诊断请求报文的第2个字节开始
  write_sts = DAL_eeprom_Write(blockId, (uint8_t *)((void *)&vin_write_data));  //第一次写入VIN码并返回写入结果
  //验证第一次写入 ，先清除write_data[]数组
  memset(vin_write_data, 0, length);
  read_sts = DAL_eeprom_Read(blockId, NO_OFFSET, ((uint8_t *)(void *)&vin_write_data), length);  //读出VIN码并返回读出结果
  if((memcmp(vin_write_data, vin_data_backup, length) != 0)||(read_sts != 0)||(write_sts != 0))//判断第一次写入与请求的数据是否一致，读写eeprom是否成功，如果数据不一致或读取失败就开始第二次写入
  {
    //把请求写的数据再次赋值给对应数组
	  memcpy(vin_write_data, vin_data_backup, length);
    write_sts = DAL_eeprom_Write(blockId, (uint8_t *)((void *)&vin_write_data));  //第二次写入VIN码
    //验证第二次写入，先清除vin_write_data[]数组
    memset(vin_write_data, 0, length);
    read_sts = DAL_eeprom_Read(blockId, NO_OFFSET, ((uint8_t *)(void *)&vin_write_data), length);  //读出VIN码
    if((memcmp(vin_write_data, vin_data_backup, length) != 0)||(read_sts != 0)||(write_sts != 0))//判断第二次写入与请求的数据是否一致，读写eeprom是否成功，如果数据不一致或读取失败就判定写入失败
    {
      DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_GENERALPROGRAMMINGFAILURE);//NRC 0x72
    }
  }
}

/***************************************************************************************************
 * Function Name:    diag_data_read_KL30_voltage
 *
 * Description:      This function is read VIN  0xF190 17bytes
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_data_read_KL30_voltage(void)
{
  DID_PowerVoltage[0] = (GLUINT8)((APP.Value.KL30_Val) / 100);
}
// 读hall激活状态
void diag_data_read_hall_sensor_active_states(void)
{
  DID_hall_sensor_active_state[0] = appl_get_hall_state();
}

// 读P按键电压
void diag_data_read_park_button_advalue(void)
{
  DID_park_button_advalue[0] = (GLUINT8)((APP.Value.Pbutton_Val) / 100);
}
