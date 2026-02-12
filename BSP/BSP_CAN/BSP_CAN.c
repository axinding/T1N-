/*
*
--------------------------------------------------------------------------------------------------
|   文件名：BSP_CAN.c
|   作  者：liyimin
|   日  期：2025-1-21
|   描  述：
|   备  注：
--------------------------------------------------------------------------------------------------
*
*/

/*************************************************************************************************
 *                                           include
 *************************************************************************************************/
#include "can_drv.h"
#include "can_reg_access.h"
#include "gpio_drv.h"
#include "stdlib.h"
#include "common.h"
#include "BSP_CAN.h"
#include "CanTp.h"
#include "ComStack_Types.h"
#include "CanIf_Cbk.h"
/*************************************************************************************************
 *                                           define
 *************************************************************************************************/
#define CAN_TX_PIN GPIOA, 3U, GPIO_PIN_MUX_FUN4
#define CAN_RX_PIN GPIOA, 2U, GPIO_PIN_MUX_FUN4

#define CAN_FILTER_NUM (7U)
#define CAN_TX_TIMEOUT 100

#define CAN_CONTROLLER_ID 0

/* return values of CanGetDriverStatus */
#define CAN_DRIVER_BUS_OFF (0x01U)      /* CAN driver is in recovery phase after BUSOFF */
#define CAN_DRIVER_BUS_OFF_INIT (0x02U) /* Driver finished recovery and needs to be initialized */
#define CAN_DRIVER_NORMAL (0x03U)       /* Driver completed recovery and is in normal mode */

#define CanMsgBuffLength (1024)

static void CAN_Controller_Tx_handler(GLUINT8 Controller);
static void CAN_Controller_Rx_handler(GLUINT8 Controller);
static void CAN_Controller_Busoff_handler(GLUINT8 Controller);

/*************************************************************************************************
 *                                        static  variable
 *************************************************************************************************/

/* One to three configurations are for normal CAN frame, the others are for CAN extended frame */
const can_filter_config_t g_canFilterTable[CAN_FILTER_NUM] =
    {
        {
            .code = UDS_RX_ID_7D0,
            .mask = 0x0,
        }, // ID :0x7D0 诊断请求

        {
            .code = CAN_RX_ID_420,
            .mask = 0x0,
        }, // ID :0x420    /* GBC 档位信息   */
        {
            .code = CAN_RX_ID_391,
            .mask = 0x0,
        }, // ID :0x391    /* 日夜间模式信息  */
        {
            .code = CAN_RX_ID_430,
            .mask = 0x0,
        }, // ID :0x430    /* 老化里程*/
        {
            .code = CAN_RX_ID_503,
            .mask = 0x0,
        }, // ID :0x503    /* 整车档位 */
        {
            .code = CAN_RX_ID_2E9,
            .mask = 0x0,
        }, // ID :0x2E9    /* 整车车速 */
        {
            .code = 0x7DF,
            .mask = 0x0,
        }, // ID :0x7DF    功能寻址

};

static can_state_t s_state;

const can_config_t g_canBaseConfig = {
    .mode = CAN_NORMAL_MODE,     /*!< CAN work mode */
    .srcClk = CAN_CLK_SRC_PERI0, /*!< clock source */
    .fdEnable = false,           /*!< CAN FD mode enable */
    .busOffAutoRec = false,       /*!< busoff auto recovery mode enable */
    .warnValue = 3,              /*!< warnning interrupt value */
    .bitrate = {
        /*!< CAN baudrate setting 500K */
        .prescaler = 0U,  /*!< CAN module clock prescale setting */
        .phaseSeg1 = 30U, /*!< phaseSeg1 setting */
        .phaseSeg2 = 7U,  /*!< phaseSeg2 setting 80%Sample*/
        .rJumpwidth = 2U, /*!< Jumpwidth setting */
    },
    .bitrateFd = {
        /*!< CAN FD baudrate setting 2M*/
        .prescaler = 0U,  /*!< CAN FD module clock prescale setting */
        .phaseSeg1 = 5U,  /*!< CAN FD phaseSeg1 setting */
        .phaseSeg2 = 2U,  /*!< CAN FD phaseSeg2 setting 70%sample*/
        .rJumpwidth = 5U, /*!< CAN FD Jumpwidth setting */
    },
};

/*************************************************************************************************
 *                                           variable
 *************************************************************************************************/

// can帧格式
can_data_info_t g_msgInfo;

can_msgbuff_t frame;

uint16_t ID_Remember = 0;

/*************************************************************************************************
 *                                        static  function
 *************************************************************************************************/

static void CAN_Controller_Rx_handler(uint8_t Controller);

// CAN0_IRQHandler的回调函数
static void Can_callback(uint32_t instance, can_event_t event, void *param)
{

  errcode_t errCode;

  /* Print the state of can */
  if (event == CAN_EVENT_RX_OVERFLOW) // 接收过载
  {
  }
  else if (event == CAN_EVENT_BUSOFF) // bus off
  {
    CAN_Controller_Busoff_handler(CAN_CONTROLLER_ID);
  }
  else if (event == CAN_EVENT_PTB_TX_COMPLETE)
  {
  }
  else if (event == CAN_EVENT_STB_TX_COMPLETE) // 普通数据 发送成功
  {
    CAN_Controller_Tx_handler(CAN_CONTROLLER_ID);
  }
  else if (event == CAN_EVENT_RX_COMPLETE)
  {
     while (CAN_REG_IsRxFifoEmpty(CAN0) == false)
     {
       errCode = CAN_Receive(0, &frame);

       if (ERR_SUCCESS == errCode) // 接收成功
       {
          // frame.msgId  接收id
          // frame.dataLen 接收数据长度
          // frame.data 接收数据
         CAN_Controller_Rx_handler(CAN_CONTROLLER_ID);
       }
    }
  }
}

/*************************************************************************************************
 *                                        function
 *************************************************************************************************/

// can初始化
void BSP_CAN_Init(void)
{
  GPIO_SetPinFunc(CAN_RX_PIN);
  GPIO_SetPinFunc(CAN_TX_PIN);
  
  CAN_Deinit(0);                                  //清除CAN 寄存器
  (void)CAN_Init(0, &s_state, &g_canBaseConfig); // 初始化can

  CAN_SetRxFilter(0, CAN_FILTER_NUM, &g_canFilterTable[0]); // 设置canID过滤
  CAN_InstallCallback(0, Can_callback, 0);                  // 设置回调函数
}
// 报文接收
static void CAN_Controller_Rx_handler(uint8_t Controller)
{
  GLUINT8 Dlccount = 0;
  GLUINT8 temprxbuffer[64];

  for (Dlccount = 0; Dlccount < frame.dataLen; Dlccount++)
  {
    temprxbuffer[Dlccount] = frame.data[Dlccount];
  }
  CanIf_RxIndication(0, frame.msgId, frame.dataLen, (const uint8_t *)(temprxbuffer));
}

/* BEGIN_FUNCTION_HDR
***********************************************************************************************

Service name:       CAN_Controller_Tx_handler
Syntax:             void CAN_Controller_Tx_handler(GLUINT8 Controller)
Service ID[hex]:
Sync/Async:         Synchronous
Reentrancy:         Reentrant
Parameters (in):    None
Parameters (inout): None
Parameters (out):   None
Return value:       None
Description:        This function is used for handle the success TX confirmation
***********************************************************************************************
 END_FUNCTION_HDR*/
static void CAN_Controller_Tx_handler(GLUINT8 Controller)
{
  if (frame.msgId == 0xFFFF)
  {
  }
  else
  {

    // CanIf_TxConfirmation(PduTxId);
  }

  CanIf_ClearBusOff(Controller);
}

/* BEGIN_FUNCTION_HDR
***********************************************************************************************

Service name:       CAN_Controller_Busoff_handler
Syntax:             void CAN_Controller_Busoff_handler(GLUINT8 Controller)
Service ID[hex]:
Sync/Async:         Synchronous
Reentrancy:         Reentrant
Parameters (in):    None
Parameters (inout): None
Parameters (out):   None
Return value:       None
Description:        This function is used for handle the bus off event
***********************************************************************************************
 END_FUNCTION_HDR*/
static void CAN_Controller_Busoff_handler(GLUINT8 Controller)
{
  (void)Can_SetControllerMode(0, CAN_T_STOP);
  CanIf_ControllerBusOff(0);
}

// 连接CAN_DRV驱动层报文发送函数
uint16_t BSP_CAN_Tx(uint16_t ID, uint8_t *CAN_Tx_Data)
{
  uint16_t ret = 0;
  ID_Remember = ID;

  ret = CAN_Send(0, CAN_SECONDARY_TRANSMIT_BUFFER, &g_msgInfo, ID, CAN_Tx_Data); // STB发送

  return ret;
}

//---------------------------------------------------------------------------------------------------
// CAN控制器状态机的软件触发状态转换
Can_ReturnType Can_SetControllerMode(uint8_t Controller, Can_StateTransitionType Transition)
{
  Can_ReturnType ret = CAN_OK;
  switch (Transition)
  {
  case CAN_T_START:
  {
    CanIf_ControllerModeIndication(CAN_CONTROLLER_ID, CANIF_CS_STARTED);
    break;
  }

  case CAN_T_STOP:
    /*cancel pending messages*/
    {
      CanIf_ControllerModeIndication(CAN_CONTROLLER_ID, CANIF_CS_STOPPED);
      break;
    }

  case CAN_T_SLEEP:
  {
    CanIf_ControllerModeIndication(CAN_CONTROLLER_ID, CANIF_CS_SLEEP);
    break;
  }

  case CAN_T_WAKEUP:
  {
    /*request leave sleep mode*/
    CanIf_ControllerModeIndication(CAN_CONTROLLER_ID, CANIF_CS_STARTED);
    break;
  }

  default:
  {
    ret = CAN_NOT_OK;
    break;
  }
  }

  return ret;
}

// 连接CAN_IF层报文发送函数
uint16_t CAN_Write_ID = 0;
uint8_t CAN_Write_Data[8];
Can_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType *PduInfo)
{
  Can_ReturnType ret = CAN_OK;
  int32_t retDriver = 0;

  g_msgInfo.BRS = 0x00;
  g_msgInfo.FDF = 0x00;
  g_msgInfo.IDE = 0x00;
  g_msgInfo.RTR = 0x00;
  g_msgInfo.dataLength = PduInfo->length;

  CAN_Write_ID = PduInfo->id;
  for (uint8_t i = 0; i < PduInfo->length; i++)
  {
    CAN_Write_Data[i] = PduInfo->sdu[i];
  }
  retDriver = BSP_CAN_Tx(CAN_Write_ID, CAN_Write_Data);

  // PduTxId=PduInfo->swPduHandle;
  if (0 == retDriver)
  {
    CanIf_TxConfirmation(PduInfo->swPduHandle);
    ret = CAN_OK;
  }
  else if (-1 == retDriver)
  {
    ret = CAN_BUSY;
  }
  else
  {
    ret = CAN_NOT_OK;
  }
  return ret;
}

// 关中断
void Can_DisableGlobalInterupts(void)
{
  ZK_Disable_Interrupts;
}

// 开中断
void Can_EnableGlobalInterupts(void)
{
  ZK_Enable_Interrupts;
}

// 关中断
void Can_DisableControllerInterrupts(uint8_t Controller)
{
  ZK_Disable_Interrupts;
}

// 开中断
void Can_EnableControllerInterrupts(uint8_t Controller)
{
  ZK_Enable_Interrupts;
}
