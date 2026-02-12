/*
************************************************************************************************
*   File Name       :Dcm_Cfg.h
************************************************************************************************
*   Description     :Configurable parameter header file of the Diagnositc communcation manager  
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
#ifndef _DCM_CFG_H_
#define _DCM_CFG_H_

/**************************************************************************************************
* Include files
**************************************************************************************************/
#include "Dcm.h"
#include "PduR_Dcm.h"
#include "CanTp.h"
/**************************************************************************************************
* Macros and Tyedef
**************************************************************************************************/

/*****************************The following macros are non-configurable****************/ 

#define  UseBlockId                                                 0x01u
#define  UseDataClientServer                                        0x02u
#define  UseDataSenderReceiver                                      0x03u
#define  UseEcuSignal                                               0x04u
#define  UseFnc                                                     0x05u

#define  DCM_NULL                                                   ((void*)0)

#define  SUB_FUNCTION_NOT_SUPPORTED                                 0x00u
#define  SUB_FUNCTION_SUPPORTED                                     0x01u
#define  PHYSICAL_REQ_SUPPORTED                                     0x01u
#define  FUNCTIONAL_REQ_SUPPORTED                                   0x02u
#define  PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED                      0x03u

/* For 0x11 */
#define NO_RESET                                                    0x00
#define HARD_RESET                                                  0x01
#define KEY_ON_OFF_RESET                                            0x02
#define SOFT_RESET                                                  0x03

/* For 0x27 */
#define REQUEST_SEED_L1                                             0x03u
#define SEND_KEY_L1                                                 0x04u
#define REQUEST_SEED_L2                                             0x61u
#define SEND_KEY_L2                                                 0x62u 

/* For 0x28 */
#define ENABLE_RX_AND_TX                                            0x00u
#define ENBALE_RX_AND_DISABLE_TX                                    0x01u
#define DISABLE_RX_AND_ENBALE_TX                                    0x02u
#define DISABLE_RX_AND_TX                                           0x03u
#define NORMAL_MSG                                                  0x01u
#define NM_MSG                                                      0x02u
#define BOTH_NORMAL_AND_NM_MSG                                      0x03u

/* For 0x2F */
#define RETURN_CONTROL_TO_ECU                                       0x00u
#define RESET_TO_DEFAULT                                            0x01u
#define FREEZE_CURRENT_STATE                                        0x02u
#define SHORT_TERM_ADJUSTMENT                                       0x03u

/* For 0x31 */
#define START_ROUTINE                                               0x01u
#define STOP_ROUTINE                                                0x02u
#define REQUEST_ROUTINE_RESULT                                      0x03u

/* For 0x3E */
#define ZERO_SUB_FUNCTION                                           0x00u         

/* For 0x85 */
#define DTC_RECORD_ON                                               0x01u
#define DTC_RECORD_OFF                                              0x02u 

#define DcmTransmit(DcmTxPduId,PduInfoPtr)                          PduR_DcmTransmit(DcmTxPduId,PduInfoPtr) 
#define Dcm_DefaultSessionPost(result)                              App_DefaultSessionPost(result)


 /***************The following macros are configurable***********************/
#define DCM_DSP_DATA_USE_PORT                                        UseFnc

/* Related to Dcm calling cycle */
#define DCM_TASK_TIME                                                (GLUINT32)10u
/* Related to 0x78 negative response */
#define DCM_DSL_DIAG_RESP_FORCE_RESP_PEND_EN                         STD_ON
#define DCM_NUM_MAX_RESPPEND                                         0xFFFFFFFFu
/* Related to customized service */
#define DCM_COSTOMIZED_SERVCIE_SUPPORTED                             STD_OFF

/* Related to Uds service */
#define DCM_NUM_OF_SERVICE                                           13u /* 11 services */
#define DCM_NUM_OF_SUB_SERVICE                                       (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION+\
                                                                      NUM_OF_19_SUB_FUNCTION+NUM_OF_27_SUB_FUNCTION+\
                                                                      NUM_OF_28_SUB_FUNCTION+\
                                                                      NUM_OF_31_SUB_FUNCTION+NUM_OF_3E_SUB_FUNCTION+\
                                                                      NUM_OF_85_SUB_FUNCTION+1u)
#define UDS_SERVICE_WITHOUT_SUB_FUNCTION                             0u
#define UDS_SERVICE_WITH_SUB_FUNCTION                                1u

#define DCM_SERVICE_10_ENABLED                                       STD_ON 
#if(DCM_SERVICE_10_ENABLED==STD_ON)
/*For user defined session control subfunction*/
#define DCM_SERVICE_10_DefaultSession                              STD_ON
#define DCM_SERVICE_10_ProgramSession                              STD_ON
#define DCM_SERVICE_10_ExtendedSession                             STD_ON
#define DCM_SERVICE_10_SupplierSession                             STD_ON
#define KIND_OF_SESSION                                              4u
#define NUM_OF_10_SUB_FUNCTION                                       4u
#define DEFAULT_AND_EXTENDED_SEESION_HANDLE             (DCM_SESSION_DEFAULT  | DCM_SESSION_EXTENDED)/* Related to handle in gDcmDspSessionRow */
#define EXTENDED_SEESION_HANDLE                                      DCM_SESSION_EXTENDED /* Related to handle in gDcmDspSessionRow */ 
#define RESPONSE_WITH_P2TIMER                                        STD_ON 
#else
#define NUM_OF_10_SUB_FUNCTION                                       0u
#endif

#define DCM_SERVICE_11_ENABLED                                       STD_ON
#if(DCM_SERVICE_11_ENABLED==STD_ON)
/*For user defined ECU result subfunction*/
#define DCM_SERVICE_11_HardReset                                     STD_ON 
#define DCM_SERVICE_11_SoftReset                                     STD_OFF 
#define NUM_OF_11_SUB_FUNCTION                                       1u 
#else
#define NUM_OF_11_SUB_FUNCTION                                       0u
#endif

#define DCM_SERVICE_14_ENABLED                                       STD_ON

#define DCM_SERVICE_19_ENABLED                                       STD_ON
#if(DCM_SERVICE_19_ENABLED==STD_ON) 
#define reportNumberOfDTCByStatusMask                                STD_ON /* 0x01 */
#define reportDTCByStatusMask                                        STD_ON /* 0x02 */

#define reportDTCSnapshotRecordByDTCNumber                           STD_ON /* 0x04 */
#define reportDTCSnapshotRecordByRecordNumber                        STD_OFF/* 0x05 */
#define reportDTCExtendedDataRecordByDTCNumber                       STD_OFF/* 0x06 */
#define reportNumberOfDTCBySeverityMaskRecord                        STD_OFF/* 0x07 */
#define reportDTCBySeverityMaskRecord                                STD_OFF/* 0x08 */
#define reportSeverityInformationOfDTC                               STD_OFF/* 0x09 */
#define reportSupportedDTC                                           STD_ON /* 0x0a */
#define reportFirstTestFailedDTC                                     STD_OFF/* 0x0b */

#define NUM_OF_19_SUB_FUNCTION                                       4u
#else
#define NUM_OF_19_SUB_FUNCTION                                       0u
#endif

#define DCM_SERVICE_22_ENABLED                                       STD_ON
#define DCM_SERVICE_22_COMBINED_DID                                  STD_OFF
#if(DCM_SERVICE_22_ENABLED==STD_ON)
#define NUMBER_OF_READ_DID                                           13u
#endif

#define DCM_SERVICE_27_ENABLED                                       STD_ON
#if(DCM_SERVICE_27_ENABLED==STD_ON)
#define DCM_SERVICE_27_GetSeed_L1                                    STD_ON
#define DCM_SERVICE_27_CompareKey_L1                                 STD_ON
#define DCM_SERVICE_27_GetSeed_L2                                    STD_ON
#define DCM_SERVICE_27_CompareKey_L2                                 STD_ON
#define DCM_SERVICE_27_GetSeed_L3                                    STD_OFF
#define DCM_SERVICE_27_CompareKey_L3                                 STD_OFF

#define KIND_OF_SECURITY_LEVEL                                       2u
#define NUM_OF_27_SUB_FUNCTION                                       4u
#define DISABLE_SECURITY_ACCESS_ATTEMPT_NUMBER_RESET
#else
#define NUM_OF_27_SUB_FUNCTION                                       0u
#endif

#define DCM_SERVICE_28_ENABLED                                       STD_ON
#if(DCM_SERVICE_28_ENABLED==STD_ON)
#define DCM_SERVICE_28_EnableRxAndTx                                 STD_ON
#define DCM_SERVICE_28_EnableRxAndDisableTx                          STD_OFF
#define DCM_SERVICE_28_DisableRxAndEnableTx                          STD_OFF
#define DCM_SERVICE_28_DisableRxAndTx                                STD_ON
#define NUM_OF_28_SUB_FUNCTION                                       2u
#else
#define NUM_OF_28_SUB_FUNCTION                                       0u
#endif


#define DCM_SERVICE_2E_ENABLED                                       STD_ON
#if(DCM_SERVICE_2E_ENABLED==STD_ON)  
#define NUMBER_OF_WRITE_DID                                          4u
#endif

#define DCM_SERVICE_2F_ENABLED                                       STD_ON
#if(DCM_SERVICE_2F_ENABLED==STD_ON)
#define NUMBER_OF_CONTROL_DID                                        1u
#endif

#define DCM_SERVICE_31_ENABLED                                       STD_OFF
#if(DCM_SERVICE_31_ENABLED==STD_ON)
#define DCM_SERVICE_31_startRoutine                                  STD_OFF
#define DCM_SERVICE_31_stopRoutine                                   STD_OFF
#define DCM_SERVICE_31_requestRoutineResults                         STD_OFF
#define NUMBER_OF_RID                                                1u
#define NUM_OF_31_SUB_FUNCTION                                       1u
#else
#define NUM_OF_31_SUB_FUNCTION                                       0u
#endif

#define DCM_SERVICE_3D_ENABLED                                       STD_OFF


#define DCM_SERVICE_3E_ENABLED                                       STD_ON
#if(DCM_SERVICE_3E_ENABLED==STD_ON)
#define NUM_OF_3E_SUB_FUNCTION                                       1u
#else
#define NUM_OF_3E_SUB_FUNCTION                                       0u
#endif
#define DCM_SERVICE_85_ENABLED                                       STD_ON
#if(DCM_SERVICE_85_ENABLED==STD_ON)
#define DCM_SERVICE_85_DTCRecordOn                                   STD_ON
#define DCM_SERVICE_85_DTCRecordOff                                  STD_ON
#define NUM_OF_85_SUB_FUNCTION                                       2u
#else
#define NUM_OF_85_SUB_FUNCTION                                       0u
#endif

#define UDS_FUNC_BUFFER_SIZE                                         8u
#define UDS_PHYS_BUFFER_SIZE                                         256u
#define NEG_RESP_BUFFER_SIZE                                         3u

typedef GLUINT32 DcmDslBufferSize;
typedef void   (*EcucFunctionNameDef)(void);
//typedef GLUINT8  (*EcucSubFunctionNameDef)(Dcm_MsgContextType*);
typedef void  (*EcucSubFunctionNameDef)(Dcm_MsgContextType*);
typedef void   (*VoidEcucSubFunctionNameDef)(Dcm_MsgContextType*);
typedef void   (*EcucPostSubFunctionNameDef)(GL_ReturnType Result);

/* For Uds service table */
typedef struct
{
  EcucFunctionNameDef DcmDsdSidTabFnc;
  GLUINT8             DcmDsdSidTabSubfuncAvail;
  GLUINT8             DcmDsdSidTabSecurityLevelRef; 
  GLUINT8             DcmDsdSidTabSessionLevelRef;
}DcmDsdService;

typedef struct
{
  GLUINT8         DcmDsdSidTabId;
  DcmDsdService ServiceTable;
  GLUINT8         FirstSubService; /* self-defined */
  GLUINT8         LastSubService;  /* self-defined */
  GLUINT8         AddressingMode;
}DcmDsdServiceTable;

/* For Uds sub-service table */
typedef struct
{
  VoidEcucSubFunctionNameDef  DcmDsdSubFunction;/* self-defined */
  EcucPostSubFunctionNameDef  DcmDsdSubFunctionPost;/* self-defined */
  GLUINT8                     DcmDsdSubServiceId;
  GLUINT8                     DcmDsdSubServiceIdSupported;/* self-defined */
  GLUINT8                     DcmDsdSubServiceSecurityLevelRef;
  GLUINT8                     DcmDsdSubServiceSessionLevelRef;
  GLUINT8                     AddressingMode;/* self-defined */
}DcmDsdSubService;

/* For security access */
typedef struct
{  
  GLUINT32 DcmDspSecurityDelayTime;     
  GLUINT32 DcmDspSecurityDelayTimeOnBoot;
  GLUINT32 DcmDspSecurityKeySize;
  GLUINT8  DcmDspSecurityLevel;
  GLUINT8  DcmDspSecurityNumAttDelay;
  GLUINT32 DcmDspSecuritySeedSize;
}DcmDspSecurityRow;

typedef enum
{
  KEY_IS_NOT_VALID=0x00u,
  KEY_IS_VALID=0x01u
}DcmDspSecurityAccessKey;

/* For session control */
typedef struct 
{    
  GLUINT8                DcmDspSessionLevel;
  GLUINT32               DcmDspSessionP2ServerMax;
  GLUINT32               DcmDspSessionP2StarServerMax;
}DcmDspSessionRow;

/* For 0x22 */
typedef struct
{
  GLUINT32                   DcmDspDidIdentifier;    
  GLBOOL                     DcmDspDidUsed;
  GLUINT16                   DcmDspDataSize;    
  VoidEcucSubFunctionNameDef DcmDspDataReadFnc;         
  GLUINT8                    DcmDspDidReadSecurityLevelRef;
  GLUINT8                    DcmDspDidReadSessionRef;
  GLUINT8                    AddressingMode;
}Dcm_22_ServiceInfoType;


/* For 0x2E */
typedef struct
{
  GLUINT32                 DcmDspDidIdentifier;    
  GLBOOL                   DcmDspDidUsed;
  GLUINT16                 DcmDspDataSize;
  #if(DCM_DSP_DATA_USE_PORT==UseFnc)
  VoidEcucSubFunctionNameDef DcmDspDataWriteFnc;      
  #endif
  #if(DCM_DSP_DATA_USE_PORT==UseEcuSignal)
  VoidEcucSubFunctionNameDef DcmDspDataEcuSignal;
  #endif
  GLUINT8                  DcmDspDidWriteSecurityLevelRef;
  GLUINT8                  DcmDspDidWriteSessionRef;
  GLUINT8                  AddressingMode;
}Dcm_2E_ServiceInfoType;

/* For 0x2F */
typedef struct
{
  GLUINT32 DcmDspDidControlOptionRecordSize;   /* This define the size of controlOptionRecord without the InputOutputControlParameter */   
  GLUINT32 DcmDspDidControlEnableMaskRecordSize;/* This is only useful when use InputOutputControlParameter */ 
  GLUINT32 DcmDspDidControlStatusRecordSize;    
}DcmDspDidControlRecordSizes;
typedef struct
{
  GLUINT32                       DcmDspDidIdentifier;     
  GLUINT8                        DcmDspDidControlSecurityLevelRef;
  GLUINT8                        DcmDspDidControlSessionRef;
  GLUINT8                        AddressingMode;
  DcmDspDidControlRecordSizes  RecordSizes;
  #if(DCM_DSP_DATA_USE_PORT==UseFnc)
  VoidEcucSubFunctionNameDef   DcmDspDataReturnControlToEcuFnc; 
  VoidEcucSubFunctionNameDef   DcmDspDataResetToDefaultFnc;     
  VoidEcucSubFunctionNameDef   DcmDspDataFreezeCurrentStateFnc; 
  VoidEcucSubFunctionNameDef   DcmDspDataShortTermAdjustmentFnc;
  #endif
  VoidEcucSubFunctionNameDef       OtherFnc;/* self-defined */
}Dcm_2F_ServiceInfoType;

/* For 0x31 */   
typedef struct
{
  GLUINT8  DcmDspRoutineSecurityLevelRef;
  GLUINT8  DcmDspRoutineSessionRef;
  GLUINT8  AddressingMode;
}DcmDspRoutineAuthorization;
typedef struct
{
  GLUINT32 DcmDspRoutineSignalLength;     
}DcmDspRoutineSignal;
typedef struct
{
  DcmDspRoutineAuthorization  RoutineAuthorization;    
  DcmDspRoutineSignal         DcmDspRoutineStopIn;    
  DcmDspRoutineSignal         DcmDspStartRoutineIn;
    
}DcmDspRoutineInfo;
typedef struct
{
  GLUINT16                    DcmDspRoutineIdentifier;    
  GLBOOL                      DcmDspRoutineFixedLength;
  VoidEcucSubFunctionNameDef  DcmDspStartRoutineFnc;
  VoidEcucSubFunctionNameDef  DcmDspStopRoutineFnc;
  VoidEcucSubFunctionNameDef  DcmDspRequestResultsRoutineFnc;
  DcmDspRoutineInfo           DcmDspRoutineInfoRef;
}DcmDspRoutine;

/**************************************************************************************************
* Pre-compile parameter
**************************************************************************************************/
extern const GLUINT8 gSidMap_1[72];
extern const DcmDsdServiceTable gServiceTable_1[DCM_NUM_OF_SERVICE];

extern const GLUINT8* gCurrentSidMap;
extern const DcmDsdServiceTable* gCurrentDcmDsdServiceTable;

extern const GLUINT32 gCurentDcmDsdServiceTableSize;

/* For 0x10,0x11,0x19,0x27,0x28,0x2C,0x31,0x3E,0x85 0x86 */
extern const DcmDsdSubService gDcmDsdSubService[DCM_NUM_OF_SUB_SERVICE];

/**************************************************************************************************
* Link-compile parameter
**************************************************************************************************/
extern const GLUINT32 gDcmDspNonDefaultSessionS3Server;
extern const DcmDspSessionRow gDcmDspSessionRow[KIND_OF_SESSION];

#if(DCM_SERVICE_27_ENABLED==STD_ON)
extern const DcmDspSecurityRow gDcmDspSecurityRow[KIND_OF_SECURITY_LEVEL];
#endif 

#if(DCM_SERVICE_22_ENABLED==STD_ON)
extern const Dcm_22_ServiceInfoType gDcmDsdSubService_22[NUMBER_OF_READ_DID];    /* For 0x22 */
extern const GLUINT16 DcmDspMaxDidToRead;
#endif


#if(DCM_SERVICE_2E_ENABLED==STD_ON)
extern const Dcm_2E_ServiceInfoType gDcmDsdSubService_2E[NUMBER_OF_WRITE_DID];   /* For 0x2E */
#endif

#if(DCM_SERVICE_2F_ENABLED==STD_ON)
extern const Dcm_2F_ServiceInfoType gDcmDsdSubService_2F[NUMBER_OF_CONTROL_DID]; /* For 0x2F */
#endif

#if(DCM_SERVICE_31_ENABLED==STD_ON)
extern const DcmDspRoutine DcmDspRoutineIdentifierTable_31[NUMBER_OF_RID];       /* For 0x31 */ 
#endif


#endif
