/*
************************************************************************************************
*   File Name       :CanTp.h
************************************************************************************************
*   Description     :Main header file of the CAN Transport Protocol.  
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

#ifndef _CANTP_H_
#define _CANTP_H_

/**************************************************************************************************
* Include files
**************************************************************************************************/
#include "ComStack_Types.h"
#include "CanTp_Cfg.h"


/**************************************************************************************************
* Global data types and structures
**************************************************************************************************/
typedef enum /* CanTpInternalState */
{
  CANTP_OFF = 0,
  CANTP_ON
}CanTpInternalState;

typedef enum
{
  CANTP_RX_CHANNEL = 0,
  CANTP_TX_CHANNEL
}CanTpChannelType;


typedef enum
{
  CANTP_STANDARD = 0,
  CANTP_EXTENDED,
  CANTP_MIXED
}CanTpAddressingFormat;

typedef enum
{
  CANTP_PHYSICAL = 0,
  CANTP_FUNCTIONAL
}CanTpTaType;

typedef enum
{
  CANTP_BS_PARAMETER = 0,
  CANTP_STMIN_PARAMETER
}CanTpParameterType; 

/************************************************
* Types for static-configuration (ROM/Flash) 
************************************************/
/*************
* CanTp (ROM) 
*************/
typedef struct /*RxNsdu (ROM)*/ 
{ 
  PduIdType      CanTpRxNSduId;    /* to PduR  */
  PduIdType      CanTpRxNPduId;    /* from CanIf */
  PduIdType      CanTpTxFcNPduId;  /* to   CanIf */
  GLUINT16       CanTpRxDl;
  GLUINT16       CanTpNar;
  GLUINT16       CanTpNbr;
  GLUINT16       CanTpNcr;  
  GLUINT8        CanTpRxPaddingActive;
  GLUINT8        CanTpRxTaType;
  GLUINT8        CanTpRxAddrFormat;
  GLUINT8        CanTpBs;
  GLUINT8        CanTpSTmin;
  GLUINT8        CanTpRxWftMax;
  GLUINT8        CanTpRxNAe;
  GLUINT8        CanTpRxNSa;
  GLUINT8        CanTpRxNTa;
}CanTp_RxNsduCfgType;

typedef struct /*TxNsdu (ROM)*/
{
  PduIdType      CanTpTxNSduId;    /* from PduR  */
  PduIdType      CanTpTxNPduId;    /* to   CanIf */
  PduIdType      CanTpRxFcNPduId;  /* from CanIf */
  GLUINT16       CanTpTxDl;
  GLUINT16       CanTpNas;
  GLUINT16       CanTpNbs;
  GLUINT16       CanTpNcs;
  GLUINT8        CanTpTxPaddingActive;
  GLUINT8        CanTpTxTaType;
  GLUINT8        CanTpTxAddrFormat;
  GLUINT8        CanTpTxNAe;
  GLUINT8        CanTpTxNSa;
  GLUINT8        CanTpTxNTa;
}CanTp_TxNsduCfgType;

typedef struct /*RxPdu mapping table */
{
  PduIdType RxSduIdx;
  PduIdType TxSduIdx;
}CanTp_RxPduMapType;

/* *********************************************** */
/* CanTp Overall (ROM)                             */
/* *********************************************** */
typedef struct /* Struct to hold the complete CanTp-configuration */
{ 
  const CanTp_RxNsduCfgType* const CanTp_RxNsduCfg;
  const CanTp_TxNsduCfgType* const CanTp_TxNsduCfg;
  const CanTp_RxPduMapType* const CanTp_RxPduMap; 
  PduIdType   NumCanTpRxSduId;  /* Overall maximum num of CanTp Rx Channel*/   
  PduIdType   NumCanTpTxSduId;  /* Overall maximum num of CanTp Tx Channel*/
}CanTp_CfgType;
/* *********************************************** */
/* External administration data (RAM)              */
/* *********************************************** */
typedef struct 
{
  const CanTp_CfgType*    CfgPtr;
  CanTpInternalState      InternalState; /* keep track of the initialization status */
}CanTp_AdminDataType;

/**************************************************************************************************
* Global defines
**************************************************************************************************/
#define CANTP_MODE_HALF_DUPLEX      0x00
#define CANTP_MODE_FULL_DUPLEX      0x01
/*Error notification codes specific for the communication system CAN.*/
#define NTFRSLT_E_CAN_WRONG_SFDL               0x1F /* Single frame data length error (DL > possible SF_DL */
#define NTFRSLT_E_CAN_WRONG_FFDL               0x20 /*FF_DL that is less than (eight) 8*/
#define NTFRSLT_E_CAN_WRONG_FFTATYPE           0x21

#define CANTP_MAX_FRAME_LENGTH      0x08u    /* CAN frame max length*/
#define CANTP_UNUSED                0xFFu

/**************************************************************************************************
* Gloable Data definitions
**************************************************************************************************/
extern const CanTp_CfgType CanTp_Cfg;

/**************************************************************************************************
* Prototypes of export functions
**************************************************************************************************/
extern void           CanTp_Init(const void* const pCfgPtr);
extern void           CanTp_ChannelInit(CanTpChannelType tpChannelType,PduIdType tpChannel);
extern void           CanTp_Shutdown(void);
extern void           CanTp_MainFunction(void);
extern GL_ReturnType CanTp_Transmit(PduIdType CanTpTxSduId, const PduInfoType* pData);

extern GL_ReturnType CanTp_CancelReceiveRequest(PduIdType CanTpRxSduId);
extern GL_ReturnType CanTp_ChangeParameterRequest(PduIdType CanTpSduId,CanTpParameterType parameter,GLUINT16 value);

#endif/* _CANTP_H_ */
