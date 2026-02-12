/*  BEGIN_FILE_HDR
************************************************************************************************
*   NOTICE
*   This software is the property of HiRain Technologies. Any information contained in this
*   doc should not be reproduced, or used, or disclosed without the written authorization from
*   HiRain Technologies.
************************************************************************************************
*   File Name       : App_boot.c
************************************************************************************************
* END_FILE_HDR*/
#include "diag_data.h"
#include "appl_boot.h"
#include "common.h"
#include "DAL_Dflash.h"

/*****************************************************************************
 *  Internal Function Declarations
 *****************************************************************************/

static void Boot_SetFlag(void);
/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : Boot_ReprogramCallBack
*
* Description   : Set the reprogramming flag and reset the ECU.
*
* Inputs        : none
*
* Outputs       : none
*
* Limitations   : Only for Bootloader
*
************************************************************************************************
END_FUNCTION_HDR */
void Boot_ReprogramCallBack(void)
{

  /*set reprogram flag*/
  Boot_SetFlag();

  /*reset ECU*/
  ZK_Reset();
}

/* BEGIN_FUNCTION_HDR
************************************************************************************************
* Function Name : Boot_SetFlag
*
* Description   : Set the reprogramming flag.
*
* Inputs        : none
*
* Outputs       : none
*
* Limitations   : Only for Bootloader
*
************************************************************************************************
END_FUNCTION_HDR */
static void Boot_SetFlag(void)
{
  GLUINT8 OTA_FLAG[8] = {0xA1, 0xB2, 0xC3, 0xD4, 0x00, 0x00, 0x00, 0x00};
  /*set reprogram flag*/
  DAL_Dflash_Write(Update_Flag_Addr, &OTA_FLAG[0], 8); // 写更新标志位
}
