/*
************************************************************************************************
*   File Name       :appl_can.c
************************************************************************************************
*   Description     :This is the .c file for appl_can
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
#include "DAL_Timer.h"
#include "DAL_ADC.h"
#include "BSP_CAN.h"
#include "CanIf.h"
#include "appl_hall_hw.h"
#include "appl_can.h"
#include "CanTp.h"
#include "Dcm.h"
#include "diag.h"
#include "diag_data.h"
#include "common.h"
/**********************************************************************************************************************
 * MACRO DEFINITION
 *********************************************************************************************************************/
#define APPL_CAN_TASK_TIM (GLUINT16)40 /* 40*250us = 10ms */

#define APPL_CAN_BUS_FAST_REC_TIM (GLUINT16)360 /* 400*250us = 100ms */

#define APPL_CAN_BUS_SLOW_REC_TIM (GLUINT16)4000 /* 4000*250us = 1000ms */

#define APPL_CAN_CRAK_CNT_THR (GLUINT16)300 /* 300* 10ms */

#define TP_TIMER_TASK_TIM (GLUINT16)4 /* 4*250us = 1ms */

#define UDS_TIMER_TASK_TIM (GLUINT16)40 /* 40*250us = 10ms */

#define EGSM_0x1B2_TIMER_TASK_TIM (GLUINT16)80 /* 80*250us = 20ms */

/**************************************************************************************************
 * STATIC VARIABLE
 **************************************************************************************************/
/* Variables for communication control*/
static GLBOOL ApplCanComState = GL_TRUE;

/*****0x1B2*******/
static PduInfoType CanTxInfoGsm1;
static CanGsm1MsgBuf CanTxDataGsm1 = {0x00, 0x00};
static GLUINT8 ApplCanGsm1RollCnt = 0;

/* Variables for BCM1*/
static GLUINT8 ApplCanBCM1RxTimeoutCnt = 0;
static GLUINT8 ApplCanBCM1TimeOutFlg = FALSE;
static GLUINT8 ApplCanBCM1KeyStsRaw = CAN_BCM_KEY_STS_OFF;
static GLUINT8 ApplCanBCM1ParkTailLightStsRaw = CAN_BCM_PARK_TAIL_LIGHT_STS_OFF;
static GLUINT8 ApplCanCrank3SState = GL_FALSE;

/* Variables for ICM1*/
static GLUINT8 ApplCanBCM2RxTimeoutCnt = 0;
static GLUINT8 ApplCanBCM2TimeOutFlg = FALSE;
static GLUINT32 ApplCanICM1TotalOdoRaw = 0;

/* Variables for TCUG*/
static GLUINT8 ApplCanTCUGRxTimeoutCnt = 0;
static GLUINT8 ApplCanTCUGTimeOutFlg = FALSE;
static GLUINT8 ApplCanTCUGPosDisplayRaw = CAN_TCU_POS_NO_DISPLAY;

/* Variables for Bus Off*/
static GLUINT8 ApplCanBusOffFlg = GL_FALSE;
static GLUINT8 ApplCanBusoffCnt = 0;

/* CRC8 according to SAE J1850 */
static const uint8_t crc_table[256] =
    {
        0x3b, 0x26, 0x1, 0x1c, 0x4f, 0x52, 0x75, 0x68, 0xd3, 0xce, 0xe9, 0xf4, 0xa7, 0xba, 0x9d, 0x80,
        0xf6, 0xeb, 0xcc, 0xd1, 0x82, 0x9f, 0xb8, 0xa5, 0x1e, 0x3, 0x24, 0x39, 0x6a, 0x77, 0x50, 0x4d,
        0xbc, 0xa1, 0x86, 0x9b, 0xc8, 0xd5, 0xf2, 0xef, 0x54, 0x49, 0x6e, 0x73, 0x20, 0x3d, 0x1a, 0x7,
        0x71, 0x6c, 0x4b, 0x56, 0x5, 0x18, 0x3f, 0x22, 0x99, 0x84, 0xa3, 0xbe, 0xed, 0xf0, 0xd7, 0xca,
        0x28, 0x35, 0x12, 0xf, 0x5c, 0x41, 0x66, 0x7b, 0xc0, 0xdd, 0xfa, 0xe7, 0xb4, 0xa9, 0x8e, 0x93,
        0xe5, 0xf8, 0xdf, 0xc2, 0x91, 0x8c, 0xab, 0xb6, 0xd, 0x10, 0x37, 0x2a, 0x79, 0x64, 0x43, 0x5e,
        0xaf, 0xb2, 0x95, 0x88, 0xdb, 0xc6, 0xe1, 0xfc, 0x47, 0x5a, 0x7d, 0x60, 0x33, 0x2e, 0x9, 0x14,
        0x62, 0x7f, 0x58, 0x45, 0x16, 0x0b, 0x2c, 0x31, 0x8a, 0x97, 0xb0, 0xad, 0xfe, 0xe3, 0xc4, 0xd9,
        0x1d, 0x0, 0x27, 0x3a, 0x69, 0x74, 0x53, 0x4e, 0xf5, 0xe8, 0xcf, 0xd2, 0x81, 0x9c, 0xbb, 0xa6,
        0xd0, 0xcd, 0xea, 0xf7, 0xa4, 0xb9, 0x9e, 0x83, 0x38, 0x25, 0x2, 0x1f, 0x4c, 0x51, 0x76, 0x6b,
        0x9a, 0x87, 0xa0, 0xbd, 0xee, 0xf3, 0xd4, 0xc9, 0x72, 0x6f, 0x48, 0x55, 0x6, 0x1b, 0x3c, 0x21,
        0x57, 0x4a, 0x6d, 0x70, 0x23, 0x3e, 0x19, 0x4, 0xbf, 0xa2, 0x85, 0x98, 0xcb, 0xd6, 0xf1, 0xec,
        0xe, 0x13, 0x34, 0x29, 0x7a, 0x67, 0x40, 0x5d, 0xe6, 0xfb, 0xdc, 0xc1, 0x92, 0x8f, 0xa8, 0xb5,
        0xc3, 0xde, 0xf9, 0xe4, 0xb7, 0xaa, 0x8d, 0x90, 0x2b, 0x36, 0x11, 0xc, 0x5f, 0x42, 0x65, 0x78,
        0x89, 0x94, 0xb3, 0xae, 0xfd, 0xe0, 0xc7, 0xda, 0x61, 0x7c, 0x5b, 0x46, 0x15, 0x8, 0x2f, 0x32,
        0x44, 0x59, 0x7e, 0x63, 0x30, 0x2d, 0xa, 0x17, 0xac, 0xb1, 0x96, 0x8b, 0xd8, 0xc5, 0xe2, 0xff};

/**************************************************************************************************
 * Prototypes of internal functions
 **************************************************************************************************/
static void appl_can_check_busoff_recovery(void);

static void CanApp_TxGsm1(void);
static void CanApp_UpdateSigTxGsm1(void);

static GLUINT8 can_clac_gsm1_cheksum(void);
static GLUINT8 can_clac_gear_lever_pos_st(void);
static GLUINT8 can_clac_park_button_st(void);
static void can_check_CRANK_on(void);

/***************************************************************************************************
 * Function Name:    appl_can_init
 *
 * Description:      This function is init can.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void appl_can_init(void)
{
  ZK_Disable_Interrupts;
  BSP_CAN_Init();
  CanIf_Init();
  CanIf_SetControllerMode(0, CANIF_CS_STARTED);
  CanTp_Init(GL_NULL);
  Dcm_Init();
  ZK_Enable_Interrupts;
  ApplCanGsm1RollCnt = 0;
  APP.TaskTimer.UDS_Timer = APP.ecu.timer_Cnt;
}

/*
 * FUNCTION: uint8 crclib_getCRC8 (const uint8 *xData, uint16 xDataLen)
 *
 * PARAMETERS: xData: Pointer (address) of data that CRC8 to be calculated
 * xDataLen: size of data (number of bytes)
 *
 * RETURN: 8 Bits CRC- value
 *
 * DESCRIPTION: this function calculate the CRC8 value of given data
 * according to SAE J1850
 */
uint8_t CRCFunction(uint8_t *message, uint8_t nBytes)
{
  uint8_t i;
  uint8_t crc = 0x00;
  uint8_t *ptr = message;
  uint8_t crc_H8;
  for (i = 0; i < nBytes; i++)
  {
    crc_H8 = crc;
    crc = crc_table[crc_H8 ^ *ptr];
    ptr++;
  }
  return crc;
}

/**
 * @brief CAN任务主函数
 * @details 负责处理CAN通信相关的周期性任务，包括总线离线恢复检查、
 *          UDS通信协议处理以及EGSM报文发送等功能
 */
void appl_can_task(void)
{
  /* 检查CAN总线是否发生 BUSOFF 事件，然后进行快慢恢复操作 */
  appl_can_check_busoff_recovery();

  /* 检查UDS任务定时器是否超时（10ms周期）*/
  if (DAL_Check_TimeOut(APP.TaskTimer.UDS_Timer, APP.ecu.timer_Cnt) >= UDS_TIMER_TASK_TIM) /* 10ms */
  {
    /* 更新UDS任务定时器的当前计数值 */
    APP.TaskTimer.UDS_Timer = APP.ecu.timer_Cnt;
    /* 执行CAN传输层主函数，处理CAN消息的传输层协议 */
    CanTp_MainFunction();
    /* 执行诊断通信管理主函数，处理诊断请求和响应 */
    Dcm_MainFunction();
    /* 检测车子点火状态 */
    can_check_CRANK_on();
  }

  /* 检查EGSM_0x1B2报文定时器是否超时（20ms周期）*/
  if (DAL_Check_TimeOut(APP.TaskTimer.EGSM_0x1B2, APP.ecu.timer_Cnt) >= EGSM_0x1B2_TIMER_TASK_TIM) /* 20ms */
  {
    /* 更新EGSM_0x1B2报文定时器的当前计数值 */
    APP.TaskTimer.EGSM_0x1B2 = APP.ecu.timer_Cnt;
    if(GL_TRUE==appl_can_get_com_state())
    {
      /* 更新GSM1发送信号的数据内容 */
      CanApp_UpdateSigTxGsm1();
      /* 发送GSM1报文到CAN总线上 */
      CanApp_TxGsm1();  
    }  
  }
}

/***************************************************************************************************
 * Function Name:    appl_can_set_com_state
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void appl_can_set_com_state(GLBOOL state)
{
  ApplCanComState = state;
}
/***************************************************************************************************
 * Function Name:    appl_can_set_com_state
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
GLBOOL appl_can_get_com_state(void)
{
  return ApplCanComState;
}

GLUINT8 appl_can_get_tcu_pos_display(void)
{
  GLUINT8 ret = CAN_TCU_POS_DISPLAY_INVALID;
  if ((GL_TRUE == appl_can_get_tcu_rx_timeout_flg()) || ((appl_can_get_busoff_counter() >= BUS_OFF_COUNT)))
  {
    ret = CAN_TCU_POS_DISPLAY_INVALID;
  }
  else
  {
    ret = ApplCanTCUGPosDisplayRaw;
  }
  return ret;
}
GLUINT32 appl_can_get_bcm_total_odo(void)
{
  return ApplCanICM1TotalOdoRaw;
}
/***************************************************************************************************
 * Function Name:    appl_can_get_key_sts
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
GLUINT8 appl_can_get_key_sts(void)
{
  return ApplCanBCM1KeyStsRaw;
}
/***************************************************************************************************
 * Function Name:    appl_can_get_ParkTailLightSts
 *
 * Description:      This function is return ParkTailLightSts
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
GLUINT8 appl_can_get_ParkTailLightSts(void)
{
  return ApplCanBCM1ParkTailLightStsRaw;
}

GLUINT8 appl_can_get_crank3s_state(void)
{
  return ApplCanCrank3SState;
}

static void can_check_CRANK_on(void)
{   
  static GLUINT16 ApplCanCrankCnt = 0;
  
  if(appl_can_get_key_sts()==CAN_BCM_KEY_STS_CRANK_ON) 
  {
    ApplCanCrank3SState=GL_TRUE;  
    ApplCanCrankCnt=APPL_CAN_CRAK_CNT_THR; 
  } 
  else 
  {
    if(ApplCanCrankCnt>0) 
    {
      ApplCanCrank3SState=GL_TRUE; 
      ApplCanCrankCnt--;
    } 
    else 
    {
      ApplCanCrank3SState=GL_FALSE; 
    }
  }  
}

GLUINT8 appl_can_get_tcu_rx_timeout_flg(void)
{
  return ApplCanTCUGTimeOutFlg; /* need to change */
}

GLUINT8 appl_can_get_bcm2_rx_timeout_flg(void)
{
  return ApplCanBCM2TimeOutFlg; /* need to change */
}
GLUINT8 appl_can_get_bcm1_rx_timeout_flg(void)
{
  return ApplCanBCM1TimeOutFlg; /* need to change */
}

/***************************************************************************************************
 * Function Name:    appl_can_get_busoff_counter
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
GLUINT8 appl_can_get_busoff_counter(void)
{
  return ApplCanBusoffCnt;
}

/***************************************************************************************************
 * Function Name:    appl_can_check_rx_timeout
 *
 * Description:      This function is check whether rx messages timeout or not.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void appl_can_check_rx_timeout(void)
{
  if (ApplCanTCUGRxTimeoutCnt < 100) /* TCUG 100ms */
  {
    ApplCanTCUGRxTimeoutCnt++;
  }
  else
  {
    ApplCanTCUGTimeOutFlg = GL_TRUE;
  }

  if (ApplCanBCM1RxTimeoutCnt < 40u) /* BCM1 400ms */
  {
    ApplCanBCM1RxTimeoutCnt++;
  }
  else
  {
    ApplCanBCM1TimeOutFlg = GL_TRUE;
  }
  if (ApplCanBCM2RxTimeoutCnt < 200u) /* BCM2 2000ms */
  {
    ApplCanBCM2RxTimeoutCnt++;
  }
  else
  {
    ApplCanBCM2TimeOutFlg = GL_TRUE;
  }
}

/***************************************************************************************************
 * Function Name:    appl_can_clear_tcug_rx_timeout
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void appl_can_clear_tcug_rx_timeout(void)
{
  ApplCanTCUGRxTimeoutCnt = 0;
  ApplCanTCUGTimeOutFlg = FALSE;
}
/***************************************************************************************************
 * Function Name:    appl_can_clear_bcm2_rx_timeout
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void appl_can_clear_bcm2_rx_timeout(void)
{
  ApplCanBCM2RxTimeoutCnt = 0;
  ApplCanBCM2TimeOutFlg = FALSE;
}

/***************************************************************************************************
 * Function Name:    appl_can_clear_bcm1_rx_timeout
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void appl_can_clear_bcm1_rx_timeout(void)
{
  ApplCanBCM1RxTimeoutCnt = 0;
  ApplCanBCM1TimeOutFlg = FALSE;
}

/***************************************************************************************************
 * Function Name:    appl_can_clear_all_rx_timeout
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void appl_can_clear_all_rx_timeout(void)
{
  appl_can_clear_tcug_rx_timeout();
  appl_can_clear_bcm1_rx_timeout();
  appl_can_clear_bcm2_rx_timeout();
}

/***************************************************************************************************
 * Function Name:    CanApp_TxConfirmationGSM1
 *
 * Description:      This function is rolling counter cnt send value:0-15
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void CanApp_TxConfirmationGSM1(PduIdType CanIfTxPduId)
{
  ApplCanGsm1RollCnt = (ApplCanGsm1RollCnt + 1) & 0x0F;
}

/***************************************************************************************************
 * Function Name:    CanApp_RxIndicationTCUG
 *
 * Description:      This function is receive gear signal from TCU_G
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void CanApp_RxIndicationTCUG(PduIdType AppRxPduId, const PduInfoType* pAppRxPduPtr)
{ 

  ApplCanTCUGPosDisplayRaw = (((*(pAppRxPduPtr->SduDataPtr+1))>>2u)&0x1F);   	
  appl_can_clear_tcug_rx_timeout();  
  
}

/***************************************************************************************************
 * Function Name:    CanApp_RxIndicationBCM1
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void CanApp_RxIndicationBCM1(PduIdType AppRxPduId, const PduInfoType *pAppRxPduPtr)
{
  ApplCanBCM1ParkTailLightStsRaw = (((*(pAppRxPduPtr->SduDataPtr + 3)) >> 3) & 0x01);
  ApplCanBCM1KeyStsRaw = (((*(pAppRxPduPtr->SduDataPtr + 0)) >> 5) & 0x03);

  appl_can_clear_bcm1_rx_timeout();
}

/***************************************************************************************************
 * Function Name:    CanApp_RxIndicationICM1
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void CanApp_RxIndicationICM1(PduIdType AppRxPduId, const PduInfoType *pAppRxPduPtr)
{
  ApplCanICM1TotalOdoRaw = (((GLUINT32)((*(pAppRxPduPtr->SduDataPtr + 5)) & 0x0F)) << 16) + (((GLUINT32)((*(pAppRxPduPtr->SduDataPtr + 6)) & 0xFF)) << 8) + (((GLUINT32)((*(pAppRxPduPtr->SduDataPtr + 7)) & 0xFF)) << 0);

  appl_can_clear_bcm2_rx_timeout();
}

/*******************************************************************************
** Function:    CanApp_CbdWrpBusOff
**
** Purpose:     Notification about a CAN BusOff.
**              Start BusOff handling.
**              IL has to be set to wait within the application callback due to
**              sending of application messages is not allowed during BusOff.
**
**  Called by:  HIS CAN-Driver
**
**  Context:    Task or interrupt level.
**              Reentrant with different channel handles.
**
**  Parameter:  channel : CAN channel handle
**
**  Returncode: -
*******************************************************************************/
void CanApp_CbdWrpBusOff(void)
{
  if (ApplCanBusOffFlg == GL_FALSE)
  {
    /* Switch the transmit path off */
    CanIf_SetPduMode(0, CANIF_SET_OFFLINE);
    ZK_Disable_Interrupts; // disable globle interrupt
    CanIf_ResetBusoffStart();
    ZK_Enable_Interrupts; // enable globle interrupt

    ApplCanBusOffFlg = GL_TRUE;
    APP.TaskTimer.ApplCanBusRecoveryTimer = APP.ecu.timer_Cnt;

    if (ApplCanBusoffCnt < 10u)
    {
      ApplCanBusoffCnt++;
    }
  }
}
void CanApp_ClearBusOff(void)
{
  ApplCanBusoffCnt = 0;
}
static void appl_can_check_busoff_recovery(void)
{
  if (ApplCanBusOffFlg == GL_TRUE)
  {
    if (ApplCanBusoffCnt > BUS_OFF_COUNT) /**slow recovery***/
    {
      if (DAL_Check_TimeOut(APP.TaskTimer.ApplCanBusRecoveryTimer, APP.ecu.timer_Cnt) >= APPL_CAN_BUS_SLOW_REC_TIM)
      {
        /* Switch the transmit path off */
        // CanIf_SetPduMode(0,CANIF_SET_ONLINE);
        appl_can_init();
        ApplCanBusOffFlg = GL_FALSE;
      }
    }
    else /**fast recovery***/
    {
      if (DAL_Check_TimeOut(APP.TaskTimer.ApplCanBusRecoveryTimer, APP.ecu.timer_Cnt) >= APPL_CAN_BUS_FAST_REC_TIM)
      {
        /* Switch the transmit path off */
        // CanIf_SetPduMode(0,CANIF_SET_ONLINE);
        appl_can_init();
        ApplCanBusOffFlg = GL_FALSE;
      }
    }
  }
}

/***************************************************************************************************
 * Function Name:    CanApp_TxGsm1
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
static void CanApp_TxGsm1(void)
{
  CanTxInfoGsm1.SduDataPtr = &(CanTxDataGsm1._c[0]);
  CanTxInfoGsm1.SduLength = 4;
  CanIf_Transmit(1, &CanTxInfoGsm1);
}

/***************************************************************************************************
 * Function Name:    CanApp_UpdateSigTxGsm1
 *
 * Description:      获取挡位、按钮等状态
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
static void CanApp_UpdateSigTxGsm1(void)
{
  CanTxDataGsm1.status.gearLeverPosSt = can_clac_gear_lever_pos_st();
  CanTxDataGsm1.status.shifterPosInv = (0x0F - CanTxDataGsm1.status.gearLeverPosSt);
  CanTxDataGsm1.status.warninginfor = 0x00;
  CanTxDataGsm1.status.msgCnt = ApplCanGsm1RollCnt;
  CanTxDataGsm1.status.parkbtnSt = can_clac_park_button_st();
  CanTxDataGsm1.status.chkSum = can_clac_gsm1_cheksum();
}

static GLUINT8 can_clac_park_button_st(void)
{
  GLUINT8 btn_sts = appl_adc_get_park_btn_st();
  static GLUINT8 park_button_sts = CAN_EGSM_BUTTON_STS_NOT_PRESSED;
  switch (btn_sts)
  {
  case ADC_BTN_INACTIVE:
    park_button_sts = CAN_EGSM_BUTTON_STS_NOT_PRESSED;
    break;
  case ADC_BTN_ACTIVE:
    park_button_sts = CAN_EGSM_BUTTON_STS_PRESSED;
    break;
  case ADC_BTN_STUCK:
    park_button_sts = CAN_EGSM_BUTTON_STS_FAULT;
    break;
  case ADC_BTN_SHORT_GND:
  case ADC_BTN_SHORT_BAT_OR_OPEN:
  case ADC_BTN_INVALID:
    park_button_sts = CAN_EGSM_BUTTON_STS_FAULT;
    break;
  default:
    break;
  }
  return park_button_sts;
}

GLUINT8 appl_can_get_shift_lever_pos(void)
{
  return CanTxDataGsm1.status.gearLeverPosSt;
}

/***************************************************************************************************
 * Function Name:    can_clac_gear_lever_pos_st
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
static GLUINT8 can_clac_gear_lever_pos_st(void)
{
  GLUINT8 return_value = 0;
  LeverPosType pos = appl_get_lever_state();

  if (pos.x == LEVER_X_POS_AUTO)
  {
    switch (pos.y)
    {
    case LEVER_Y_POS_DNDN:
      return_value = CAN_EGSM_GEAR_SHIFT_FIVE_Backwards_Twice_Y2;
      break;
    case LEVER_Y_POS_DN:
      return_value = CAN_EGSM_GEAR_SHIFT_FOUR_Backwards_Once_Y1;
      break;
    case LEVER_Y_POS_CENT:
      return_value = CAN_EGSM_GEAR_SHIFT_ZERO_Z;
      break;
    case LEVER_Y_POS_UP:
      return_value = CAN_EGSM_GEAR_SHIFT_THREE_Forward_Once_X1;
      break;
    case LEVER_Y_POS_UPUP:
      return_value = CAN_EGSM_GEAR_SHIFT_TWO_Forward_Twice_X2;
      break;
    case LEVER_Y_POS_INVALID:
      return_value = CAN_EGSM_GEAR_SHIFT_RESERVED;
      break;
    default:
      return_value = CAN_EGSM_GEAR_SHIFT_RESERVED;
      break;
    }
  }
  else if (pos.x == LEVER_X_POS_MAN)
  {
    switch (pos.y)
    {
    case LEVER_Y_POS_DN:
      return_value = CAN_EGSM_GEAR_SHIFT_Manual_Shift_Down;
      break;
    case LEVER_Y_POS_CENT:
      return_value = CAN_EGSM_GEAR_SHIFT_ONE_Z_Manual_Position;
      break;
    case LEVER_Y_POS_UP:
      return_value = CAN_EGSM_GEAR_SHIFT_Manual_Shift_Up;
      break;
    default:
      return_value = CAN_EGSM_GEAR_SHIFT_RESERVED;
      break;
    }
  }
  else
  {
    return_value = CAN_EGSM_GEAR_SHIFT_RESERVED;
  }

  return return_value;
}

/***************************************************************************************************
 * Function Name:    can_clac_gsm1_cheksum
 *
 * Description:      This function is calculate checksum.(only for 0x1B2 frame)
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
static GLUINT8 can_clac_gsm1_cheksum(void)
{
  return (CRCFunction(&(CanTxDataGsm1._c[1]), 3));
}
