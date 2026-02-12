/*
************************************************************************************************
*   File Name       :Dcm_Types.h
************************************************************************************************
*   Description     :Type header file of the Diagnositc communcation manager  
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
#ifndef _DCM_TYPES_H_
#define _DCM_TYPES_H_

/**************************************************************************************************
* Include files
**************************************************************************************************/
#include "types.h"
#include "ComStack_Types.h"

/**************************************************************************************************
* Macros and Tyedef
**************************************************************************************************/
typedef GLUINT8 Dcm_StatusType;
typedef GLUINT8 Dcm_SecLevelType;
typedef GLUINT8 Dcm_SesCtrlType;
typedef GLUINT8 Dcm_NegativeResponseCodeType;
typedef GLUINT8 Dcm_CommunicationModeType;

typedef GLUINT8 Dcm_ConfirmationStatusType;
typedef GLUINT8 Dcm_OpStatusType;
typedef GLUINT8 Dcm_ReturnReadMemoryType;
typedef GLUINT8 Dcm_ReturnWriteMemoryType;
typedef GLUINT8 Dcm_RoeStateType;
typedef GLUINT8 Dcm_EcuStartModeType;

typedef struct
{
  GLUINT8 ProtocolId; 
  GLUINT8 TesterSourceAddr;
  GLUINT8 Sid;
  GLUINT8 SubFncId;
  Dcm_EcuStartModeType EcuStartMode;
}Dcm_ProgConditionsType;

typedef GLUINT8 Dcm_MsgItemType;
typedef Dcm_MsgItemType *Dcm_MsgType;
typedef GLUINT32 Dcm_MsgLenType;
typedef GLUINT8 Dcm_IdContextType; /* Need change */
typedef struct
{
  GLUINT8 reqType; /* 0=physical request; 1=functional request */
  GLUINT8 suppressPosResponse;/* 0=no; 1=yes;*/
  GLUINT8 cancelOperation;/* 0=no;1=cancel pending operation */
}Dcm_MsgAddInfoType;

typedef struct 
{
  Dcm_MsgType reqData;
  Dcm_MsgLenType reqDataLen;
  Dcm_MsgType resData;
  Dcm_MsgLenType resDataLen;
  Dcm_MsgAddInfoType msgAddInfo;
  Dcm_MsgLenType resMaxDataLen;
  Dcm_IdContextType idContext;
  PduIdType dcmRxPduId;
}Dcm_MsgContextType;

/* Dcm_StatusType */
#define DCM_E_OK                             0x00
#define DCM_E_COMPARE_KEY_FAILED             0x01
#define DCM_E_TI_PREPARE_LIMITS              0x02
#define DCM_E_TI_PREPARE_INCONSTENT          0x03
#define DCM_E_SESSION_NOT_ALLOWED            0x04
#define DCM_E_PROTOCOL_NOT_ALLOWED           0x05
#define DCM_E_ROE_NOT_ACCEPTED               0x06
#define DCM_E_PERIODICID_NOT_ACCEPTED        0x07
#define DCM_E_REQUEST_NOT_ACCEPTED           0x08
#define DCM_E_REQUEST_ENV_NOK                0x09

/* Dcm_SesCtrlType */
#define DCM_DEFAULT_SESSION                  0x01
#define DCM_PROGRAMMING_SESSION              0x02
#define DCM_EXTENDED_DIAGNOSTIC_SESSION      0x03
#define DCM_SUPPLIER_SESSION                 0x60

/*Dcm_SessionType*/
#define DCM_SESSION_DEFAULT                  0x01
#define DCM_SESSION_PROGRAMMING              0x02        
#define DCM_SESSION_EXTENDED                 0x04        
#define DCM_SESSION_SUPPLIER                 0x08
#define DCM_SESSION_USERDEFINED1             0x10


/* Dcm_SecLevelType */
#define DCM_SEC_LEV_LOCK           0x00
#define DCM_SEC_LEV_L1             0x01 
#define DCM_SEC_LEV_L61            0x02 
#define DCM_SEC_LEV_L3             0x04 
#define DCM_SEC_LEV_L4             0x08 
#define DCM_SEC_LEV_L5             0x10 
#define DCM_SEC_LEV_L6             0x20 
#define DCM_SEC_LEV_L7             0x40
#define DCM_SEC_LEV_L8             0x80
#define DCM_SEC_LEV_ALL            0xff

/* Dcm_NegativeResponseCodeType */
#define DCM_E_POSITIVERESPONSE                         0x00
#define DCM_E_GENERALREJECT                            0x10
#define DCM_E_SERVICENOTSUPPORTED                      0x11
#define DCM_E_SUBFUNCTIONNOTSUPPORTED                  0x12
#define DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT    0x13
#define DCM_E_BUSYREPEATREQUEST                        0x21
#define DCM_E_CONDITIONSNOTCORRECT                     0x22
#define DCM_E_REQUESTSEQUENCEERROR                     0x24
#define DCM_E_REQUESTOUTOFRANGE                        0x31
#define DCM_E_SECURITYACCESSDENIED                     0x33
#define DCM_E_INVALIDKEY                               0x35
#define DCM_E_EXCEEDNUMBEROFATTEMPTS                   0x36
#define DCM_E_REQUIREDTIMEDELAYNOTEXPIRED              0x37
#define DCM_E_UPLOADDOWNLOADNOTACCEPTED                0x70
#define DCM_E_TRANSFERDATASUSPENDED                    0x71
#define DCM_E_GENERALPROGRAMMINGFAILURE                0x72
#define DCM_E_WRONGBLOCKSEQUENCECOUNTER                0x73
#define DCM_E_REQUESTCORRECTLYRECEIVED_RESPONSEPENDING 0x78
#define DCM_E_SUBFUNCTIONNOTSUPPORTEDINACTIVESESSION   0x7E
#define DCM_E_SERVICENOTSUPPORTEDINACTIVESESSION       0x7F
#define DCM_E_RPMTOOHIGH                               0x81
#define DCM_E_RPMTOOLOW                                0x82
#define DCM_E_ENGINEISRUNNING                          0x83
#define DCM_E_ENGINEISNOTRUNNING                       0x84
#define DCM_E_ENGINERUNTIMETOOLOW                      0x85
#define DCM_E_TEMPERATURETOOHIGH                       0x86
#define DCM_E_TEMPERATURETOOLOW                        0x87
#define DCM_E_VEHICLESPEEDTOOHIGH                      0x88
#define DCM_E_VEHICLESPEEDTOOLOW                       0x89
#define DCM_E_THROTTLE_PEDALTOOHIGH                    0x8A
#define DCM_E_THROTTLE_PEDALTOOLOW                     0x8B
#define DCM_E_TRANSMISSIONRANGENOTINNEUTRAL            0x8C
#define DCM_E_TRANSMISSIONRANGENOTINGEAR               0x8D
#define DCM_E_BRAKESWITCH_NOTCLOSED                    0x8F
#define DCM_E_SHIFTERLEVERNOTINPARK                    0x90
#define DCM_E_TORQUECONVERTERCLUTCHLOCKED              0x91
#define DCM_E_VOLTAGETOOHIGH                           0x92
#define DCM_E_VOLTAGETOOLOW                            0x93



#endif
