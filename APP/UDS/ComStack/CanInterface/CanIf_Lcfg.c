/*
************************************************************************************************
*   File Name       :CanIf_Lcfg.c
************************************************************************************************
*   Description     :CAN Interface module link time config File, for link time configurable 
*                    parameters.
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
/************************************************** Include  *********************************************/       
#include "CanIf.h"
#include "CanTp_Cbk.h"

#include "appl_can.h"

#include <string.h>

/**********************************************************************************************************************
*   Macro ,used only in CanIf_Lcfg.c
*********************************************************************************************************************/
#define CANIF_CFG_TOTAL_TXPDUID         2      

#define CANIF_CFG_TOTAL_RXPDUID         5

#if (STD_ON == CANIF_RX_PDU_RANGE_CANID)
#define CANIF_CFG_RANGE_CANID_RXPDUID   1
#endif

#define CANIF_CFG_TOTAL_HRH             4
/**********************************************************************************************************************
*  NO need to be configed
*********************************************************************************************************************/

#if (STD_ON == CANIF_PUBLIC_TX_BUFFERING)
 
 GLBOOL CanIfTxBufferPDUFillflag[CANIF_CFG_TOTAL_TXPDUID];               /*number:CanIf_TotalTxPduIds*/
 GLUINT8 CanIfTxBufferSdu[CANIF_CFG_TOTAL_TXPDUID][8];                      /*number:CanIf_TotalTxPduIds*/
 Can_PduType CanIfTxBufferPdu[CANIF_CFG_TOTAL_TXPDUID];                   /*number:CanIf_TotalTxPduIds*/

#endif


#if(STD_ON == CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API)
 CanIf_NotifStatusType   CanIfTxNotifStatus[CANIF_CFG_TOTAL_TXPDUID];      /*number:CanIf_TotalTxPduIds*/
#endif

#if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
 CanIf_NotifStatusType   CanIfRxNotifStatus[CANIF_CFG_TOTAL_RXPDUID];      /*number:CanIfInitNumberOfCanRxPduIds*/
#endif

#if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
  GLUINT8 CanIfRxBufferSduData[CANIF_CFG_TOTAL_RXPDUID][8];                  /*number:CanIfInitNumberOfCanRxPduIds*/
  PduLengthType CanIfRxBufferSduLength[CANIF_CFG_TOTAL_RXPDUID] ;          /*number:CanIfInitNumberOfCanRxPduIds*/
#endif

const PduIdType  CanIfInitNumberOfCanRxPduIds =  CANIF_CFG_TOTAL_RXPDUID;
const PduIdType  CanIfInitNumberOfCanTxPduIds = CANIF_CFG_TOTAL_TXPDUID; 
const Can_HwHandleType  CanIfInitNumberofHrh = CANIF_CFG_TOTAL_HRH;  

/**********************************************************************************************************************
*  Need to be configed
*********************************************************************************************************************/
   
#if (STD_ON == CANIF_RX_PDU_RANGE_CANID)
const CanIf_RxPduCanIdRangeType   CanIfRxPduCanIdRangeConfig[CANIF_CFG_RANGE_CANID_RXPDUID]=       /*CanIfInitNumberOfCanRangeRxPduIds*/
{
  {
    0x700,    /* CanIfRxPduCanIdRangeLowerCanId*/
    0x7ff,    /* CanIfRxPduCanIdRangeLowerCanId*/
    NULL      /* CanNm_RxIndication*/
  }

};
 #endif
 
const CanIf_RxPduConfigType  CanIfRxPduConfig[CANIF_CFG_TOTAL_RXPDUID] =
{
    /*0*/         /* CanIfRxPduId*/
   {
    #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
      0,           /* CanIfRxPduUpperLayerHandle */
    #endif 
    0x7D0,         /* CanId */ 
    STANDARD_CAN,  /* CanIdType */
    0,             /* CanIfRxPduHrhIdRef*/
    8,             /* CanIfRxPduDlc */ 
    CanTp_RxIndication, /* CanTp_RxIndication */
    #if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
    FALSE,         /* CanIfRxPduReadNotifyStatus */
    #endif       
    #if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
    FALSE,         /* CanIfRxPduReadData */
    #endif
    #if (STD_ON == CANIF_RX_PDU_RANGE_CANID)
    NULL,          /* CanIfRxPduRangePtr */
    #endif
    #if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
    1,             /* CanIfRxPduNextHrh*/
    #endif

  },
   /*1*/   /* CanIfRxPduId*/ 
  {
    #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
      1,           /* CanIfRxPduUpperLayerHandle*/
    #endif 
    0x7DF,         /* CanId*/ 
    STANDARD_CAN,  /* CanIdType */
    0,             /* CanIfRxPduHrhIdRef*/
    8,             /* Data Length Code */ 
    CanTp_RxIndication, /* CanIfRxPduUserRxIndicationName */
    #if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
    FALSE ,        /* CanIfRxPduReadNotifyStatus */
    #endif       
    #if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
    FALSE ,        /* CanIfRxPduReadData */
    #endif
    #if (STD_ON == CANIF_RX_PDU_RANGE_CANID)
    NULL,          /* CanIfRxPduRangePtr */
    #endif
    #if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
    CANIF_LAST_HRH_RXPDUID,             /* CanIfRxPduNextHrh*/
    #endif
  },
  /*2*/         /* TCU2*/
   {
    #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
      0,           /* CanIfRxPduUpperLayerHandle */
    #endif 
    0x503,         /* CanId */ 
    STANDARD_CAN,  /* CanIdType */
    0,             /* CanIfRxPduHrhIdRef*/
    4,             /* CanIfRxPduDlc */ 
    CanApp_RxIndicationTCUG, /* CanIfRxPduUserRxIndicationName */
    #if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
    FALSE,         /* CanIfRxPduReadNotifyStatus */
    #endif       
    #if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
    FALSE,         /* CanIfRxPduReadData */
    #endif
    #if (STD_ON == CANIF_RX_PDU_RANGE_CANID)
    NULL,          /* CanIfRxPduRangePtr */
    #endif
    #if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
    1,             /* CanIfRxPduNextHrh*/
    #endif

  },
   /*4*/         /* BCM1*/
   {
    #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
      0,           /* CanIfRxPduUpperLayerHandle */
    #endif 
    0x391,         /* CanId */ 
    STANDARD_CAN,  /* CanIdType */
    0,             /* CanIfRxPduHrhIdRef*/
    8,             /* CanIfRxPduDlc */ 
    CanApp_RxIndicationBCM1, /* CanIfRxPduUserRxIndicationName */
    #if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
    FALSE,         /* CanIfRxPduReadNotifyStatus */
    #endif       
    #if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
    FALSE,         /* CanIfRxPduReadData */
    #endif
    #if (STD_ON == CANIF_RX_PDU_RANGE_CANID)
    NULL,          /* CanIfRxPduRangePtr */
    #endif
    #if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
    1,             /* CanIfRxPduNextHrh*/
    #endif

  },
   /*5*/         /* ICM1 0x430*/
   {
    #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
      0,           /* CanIfRxPduUpperLayerHandle */
    #endif 
    0x430,         /* CanId */ 
    STANDARD_CAN,  /* CanIdType */
    0,             /* CanIfRxPduHrhIdRef*/
    8,             /* CanIfRxPduDlc */ 
    CanApp_RxIndicationICM1, /* CanIfRxPduUserRxIndicationName */
    #if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
    FALSE,         /* CanIfRxPduReadNotifyStatus */
    #endif       
    #if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
    FALSE,         /* CanIfRxPduReadData */
    #endif
    #if (STD_ON == CANIF_RX_PDU_RANGE_CANID)
    NULL,          /* CanIfRxPduRangePtr */
    #endif
    #if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
    1,             /* CanIfRxPduNextHrh*/
    #endif

  }
};

#if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)
  const Can_HwHandleType   CanIfHrhFirstRxPduID[CANIF_CFG_TOTAL_HRH]=
  {
     
       0,
       2,
       4,
       6
     
  };
#endif

const CanIf_TxPduConfigType CanIfTxPduConfig[CANIF_CFG_TOTAL_TXPDUID] =
{
  /*0*/              /* CanIfTxPduId*/ 
  {

    #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
      0,               /* CanIfTxPduUpperLayerHandle*/ 
    #endif
    0x7D8,             /* CanId */ 
    STANDARD_CAN,      /* CanIdType */
    4,                 /* CanIfTxPduHthIdRef */ 
    8,                 /* CanIfTxPduDLC */ 
    CanTp_TxConfirmation,/* CanTp_TxConfirmation */
    
    #if(STD_ON == CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API)      
      FALSE,           /* CanIfTxPduReadNotifyStatus */
    #endif  
  },
  
  /*1*/              /* Gsm1 */ 
  {

    #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
      0,               /* CanIfTxPduUpperLayerHandle*/ 
    #endif
    0x1B2,         /* CanId */ 
    STANDARD_CAN,      /* CanIdType */
    4,                 /* CanIfTxPduHthIdRef */ 
    4,                 /* CanIfTxPduDLC */ 
    CanApp_TxConfirmationGSM1,/* CanTp_TxConfirmation */
    
    #if(STD_ON == CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API)      
      FALSE,           /* CanIfTxPduReadNotifyStatus */
    #endif  
  }
};
