/*
************************************************************************************************
*   File Name       :CanIf.h
************************************************************************************************
*   Description     :CAN Interface module head File.  
*                       
*
************************************************************************************************ 
*   Revision History:
* 
*   Version       Date         Initials     CR#           Descriptions
*   ---------   -----------  ------------  ----------  ---------------
*   1.0                        Terry         N/A          Original
*   
*
************************************************************************************************
*/
#ifndef _CANIF_H_
#define _CANIF_H_

/**********************************************************************************************************************
*   Include
*********************************************************************************************************************/
#include "CanIf_Type.h"
#include "CanIf_Cfg.h"
#include "BSP_CAN.h" 

/**********************************************************************************************************************
*   Macro
*********************************************************************************************************************/
#define CANIF_MSK_EXT_ID_MSB                    ((GLUINT32)(0x10000000))
#define CANIF_ENTER_CRITICAL_SECTION()          Can_DisableGlobalInterupts()
#define CANIF_LEAVE_CRITICAL_SECTION()          Can_EnableGlobalInterupts() 

#if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
  #define CANIF_RX_BUFFER_SDU_LENGTH_INITIAL      (0xffU)
#endif

#if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
  #define  CANIF_LAST_HRH_RXPDUID       ((Can_HwHandleType)(~(0x0)))
#endif

/*
CanIfDispatchCfg
*/ 
 
 /*Used for CanIfDispatchUserCtrlBusOffUL*/
#define CANIF_DISPATCH_USERCTRLBUSOFF_UL_CAN_SM   0
#define CANIF_DISPATCH_USERCTRLBUSOFF_UL_CDD      1 


/*CANIF525_Conf*/
/*This parameter defines the name of <User_ControllerBusOff>. This parameter depends on the parameter 
CANIF_USERCTRLBUSOFF_UL. If CANIF_USERCTRLBUSOFF_UL equals CAN_SM the name of <User_ControllerBusOff> is fixed. 
If CANIF_USERCTRLBUSOFF_UL equals CDD, the name of <User_ControllerBusOff> is selectable.*/
 #if (CANIF_DISPATCH_USERCTRLBUSOFF_UL_CAN_SM == CANIF_DISPATCH_USERCTRLBUSOFF_UL)
   #define  CANIF_DISPATCH_USERCTRLBUSOFF_NAME   CanSM_ControllerBusOff
 #elif (CANIF_DISPATCH_USERCTRLBUSOFF_UL_CDD ==CANIF_DISPATCH_USERCTRLBUSOFF_UL)
   #define  CANIF_DISPATCH_USERCTRLBUSOFF_NAME   CANIF_DISPATCH_USERCTRLBUSOFF_DEFINED_NAME   /*user define*/
 #else
   #error "!!!ERROR FOR CANIF_DISPATCH_USERCTRLBUSOFF_UL!!!"
 #endif 
 
 
 /*add for OSEK NM*/
 #if(STD_ON == CANIF_SUPPORT_OSEK_NM)  
   #define CANIF_USERWAKEUP_FUN    CanNm_WakeUp()
 #else
   #define CANIF_USERWAKEUP_FUN    CANIF_USERWAKEUP_DEFINED_FUN /*user define*/
 #endif
 
 #if(STD_ON == CANIF_SUPPORT_OSEK_NM)
   #define CANIF_USERCTRLBUSOFF_FUN   CanNm_BusOff()
 #else
   #define CANIF_USERCTRLBUSOFF_FUN   CANIF_DISPATCH_USERCTRLBUSOFF_NAME(Controller)
 #endif


#if (CANIF_PDU_CHANNEL_MODE_CONTROL == STD_ON)
  #define CANIF_RX_INDICATION_ENABLE_MASK   ((GLUINT8)0x01)
  #define CANIF_TX_REQUEST_ENABLE_MASK      ((GLUINT8)0x02)
  #define CANIF_TX_NOTIFY_ENABLE_MASK       ((GLUINT8)0x04)

  #define CANIF_PDU_GETMODE_MASK            ((CanIf_PduGetModeType)0x07)
# endif/*#if (CANIF_PDU_CHANNEL_MODE_CONTROL == STD_ON)*/


   
/**********************************************************************************************************************
*   Type define
*********************************************************************************************************************/
typedef enum
{
  CANIF_UNINITIALIZED=0,
  CANIF_INITIALIZED=1  
}CanIf_InitType;

typedef enum
{
  STATIC_TXPDU=0,
  DYNAMIC_TXPDU=1
}CanIf_TxPduType;

typedef enum 
{
  STANDARD_CAN=0,
  EXTENDED_CAN=1
}CanIf_PduCanIdType;

typedef void (*User_RxIndication)(PduIdType CanUserRxPduId, const PduInfoType* PduInfoPtr);
   
typedef void (*Range_RxIndication)(Can_IdType CanId, const PduInfoType* PduInfoPtr);
   
typedef void (*User_TxConfirmation)(PduIdType CanUserTxPduId);

typedef struct  
{
  #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
    PduIdType                     UpperLayerHandle; /*Remap the PduId for UpperLayer*/
  #endif
  Can_IdType                      CanId;          /* Can_IdType 16 or 32 bit */
  CanIf_PduCanIdType              CanIdType;      /* CANIF_TXPDU_CANIDTYPE */
  Can_HwHandleType                Hth;            /* Hardware transmit handle */
  GLUINT8                           Length;         /* DLC                      */
  User_TxConfirmation             TxConfirmation; /* Confirmation function    */
  
  #if(STD_ON == CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API)
    GLBOOL                       TxPduReadNotifyStatus;  
    /*Enables and disables transmit confirmation for each transmit CAN L-PDU for 
    reading its notification status. True: Enabled False: Disabled*/
  #endif
} CanIf_TxPduConfigType;

typedef struct
{
  Can_IdType                      RxPduCanIdRangeLowerCanId ;  /* Lower CAN Identifier of a receive CAN L-PDU for 
                                                               identifier range definition, in which all CAN Ids 
                                                               are mapped to one PduId. */
  Can_IdType                      RxPduCanIdRangeUpperCanId;   /* Upper CAN Identifier of a receive CAN L-PDU for
                                                               identifier range definition, in which all CAN Ids 
                                                               are mapped to one PduId.  */
  
  Range_RxIndication              RangeRxIndication;
                             
}CanIf_RxPduCanIdRangeType;


typedef struct  
{
  #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
    PduIdType                     UpperLayerHandle;
  #endif
  Can_IdType                      CanId;          /* Can_IdType 16 or 32 bit */
  CanIf_PduCanIdType              CanIdType;      /* CANIF_RXPDU_CANIDTYPE */
  Can_HwHandleType                Hrh;            /* Hardware transmit handle */
  GLUINT8                           Length;         /* DLC                      */
  
  User_RxIndication               RxIndication;   /* Indication function    */
  
  #if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
    GLBOOL                       RxPduReadNotifyStatus;  
    /*Enables and disables receive indication for each receive CAN L-PDU for 
    reading its notification status. True: Enabled False: Disabled*/
  #endif 
  #if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
    GLBOOL                       RxPduReadData;
    /*Enables and disables the Rx buffering for reading of received L-PDU data. 
    True: Enabled False: Disabled*/
  #endif
  #if (STD_ON == CANIF_RX_PDU_RANGE_CANID)
    CanIf_RxPduCanIdRangeType const *      RxPduCanIdRangeCfg;
  #endif
  #if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
    PduIdType                     HrhNextRxPduID;          
  #endif
} CanIf_RxPduConfigType;

typedef struct
{
  Can_IdType                      HrhRangeRxPduLowerCanId;
  /*Lower CAN Identifier of a receive CAN L-PDU for identifier range 
  definition, in which all CAN Ids shall pass the software filtering. */
  Can_IdType                      HrhRangeRxPduUpperCanId;
  /*Upper CAN Identifier of a receive CAN L-PDU for identifier range 
  definition, in which all CAN Ids shall pass the software filtering.*/ 
  CanIf_PduCanIdType              HrhRangeRxPduRangeCanIdType; 

}CanIf_HrhRangeCfgType;

/**********************************************************************************************************************
*   Global variables(Scope:global)
*********************************************************************************************************************/
#if (STD_ON == CANIF_PUBLIC_TX_BUFFERING) 
 extern GLBOOL CanIfTxBufferPDUFillflag[];             /*CanIf_TotalTxPduIds*/
 extern GLUINT8 CanIfTxBufferSdu[][8];                    /*CanIf_TotalTxPduIds*/
 extern Can_PduType CanIfTxBufferPdu[];                 /*CanIf_TotalTxPduIds*/
#endif


#if(STD_ON == CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API)
 extern CanIf_NotifStatusType   CanIfTxNotifStatus[];
#endif

#if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
 extern CanIf_NotifStatusType   CanIfRxNotifStatus[];
#endif

#if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
 extern GLUINT8 CanIfRxBufferSduData[][8]; 
 extern PduLengthType CanIfRxBufferSduLength[] ;
#endif

#if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
 extern const Can_HwHandleType      CanIfHrhFirstRxPduID[];
#endif

extern const CanIf_RxPduConfigType  CanIfRxPduConfig[];
extern const CanIf_TxPduConfigType  CanIfTxPduConfig[]; 
extern const PduIdType              CanIfInitNumberOfCanRxPduIds ;
extern const PduIdType              CanIfInitNumberOfCanTxPduIds ; 
extern const Can_HwHandleType       CanIfInitNumberofHrh; 

extern CanIf_ControllerModeType  CanIf_ControllerMode[CANIF_USED_CONTROLLER_NUM];

/**********************************************************************************************************************
*   Function Prototype 
*********************************************************************************************************************/
extern void CanIf_Init(void);

extern GL_ReturnType CanIf_SetControllerMode(GLUINT8 ControllerId,CanIf_ControllerModeType ControllerMode);
                                      
extern GL_ReturnType CanIf_Transmit(PduIdType CanTxPduId, const PduInfoType* PduInfoPtr);

#if (CANIF_PDU_CHANNEL_MODE_CONTROL == STD_ON)
extern GL_ReturnType CanIf_SetPduMode(GLUINT8 ControllerId, CanIf_PduSetModeType PduModeRequest);
extern GL_ReturnType CanIf_GetPduMode(GLUINT8 ControllerId, CanIf_PduGetModeType* PduModePtr);
#endif

extern GLUINT8 CanIf_GetDriverStatus(void);

#if(STD_ON == CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API)                     
extern CanIf_NotifStatusType CanIf_ReadTxNotifStatus(PduIdType CanTxPduId) ;   
#endif

#if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)                                             
extern CanIf_NotifStatusType CanIf_ReadRxNotifStatus(PduIdType CanRxPduId);   
#endif

#if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)                                             
extern GL_ReturnType CanIf_ReadRxPduData(PduIdType CanRxPduId, PduInfoType* PduInfoPtr) ; 
#endif 
                          
#if (STD_ON == CANIF_PUBLIC_TX_BUFFERING) 
void CanIf_ClearTransmitBuffer(GLUINT8 ControllerId);                         
#endif

extern void CanIf_ResetBusoffStart(void);

extern void CanApp_CbdWrpBusOff(void);      

extern void CanApp_ClearBusOff(void);

#endif
