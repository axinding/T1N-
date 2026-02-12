/*
************************************************************************************************
*   File Name       :Dcm.h
************************************************************************************************
*   Description     :Main header file of the Diagnositc communcation manager  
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
#ifndef _DCM_H_
#define _DCM_H_

/**************************************************************************************************
* Include files
**************************************************************************************************/       
#include "ComStack_Types.h"
#include "Dcm_Types.h"
#include "Dcm_Cfg.h"

/**************************************************************************************************
* Macros and Tyedef
**************************************************************************************************/
/* PduIdType */
#define UDS_PHYSICAL_ON_CAN_Rx    0u
#define UDS_FUNCTIONAL_ON_CAN_Rx  1u 
#define UDS_ON_CAN_Tx             0u

/* Diagnostic State Machine */
#define DIAG_IDLE                 (GLUINT8)0x00u 
#define DIAG_UDS_INDICATION       (GLUINT8)0x01u
#define DIAG_UDS_PROCESSING       (GLUINT8)0x02u
#define DIAG_UDS_RCRP             (GLUINT8)0x04u
#define DIAG_UDS_RCRP_DONE        (GLUINT8)0x08u
#define DIAG_UDS_PERIODIC_TX      (GLUINT8)0x10u

/* For 0x22 */
#if(DCM_SERVICE_22_ENABLED==STD_ON)
typedef struct
{
  GLUINT16  Did;
  GLUINT16  DidPosition; 
}DidlistType;
#endif

 
/************************************** Global variables(Scope:global) ***********************************/        
extern Dcm_MsgItemType              gUDS_Physical_DiagBuffer[UDS_PHYS_BUFFER_SIZE]; 
extern Dcm_MsgItemType              gUDS_Functional_DiagBuffer[UDS_FUNC_BUFFER_SIZE]; 

extern DcmDslBufferSize             gDcmDslAvailableBufferSize[2]; 

extern Dcm_MsgItemType              gNegativeResponseBuffer[NEG_RESP_BUFFER_SIZE];

extern GLUINT16                     gResponseLength;   

#if(DCM_SERVICE_27_ENABLED==STD_ON)
extern Dcm_SecLevelType             gSecLevelType;
#endif

extern Dcm_SesCtrlType              gSesCtrlType;
extern Dcm_MsgContextType           gMsgContextType;
extern Dcm_NegativeResponseCodeType gNegativeResponseCode;
extern GLUINT8                        gDiagState;
extern GLUINT32                       gP2ServerTimer;
extern GLUINT32                       gS3ServerTimer;
extern GLUINT8                        gP2ServerTimerStartFlag;
extern GLUINT8                        gS3ServerTimerStartFlag;
extern GLUINT8                        gCurrentSecurityAccessRequestLevel;
extern GLUINT8                        gSecurityDelayTimeOnBootFlag; 

#if(DCM_SERVICE_27_ENABLED==STD_ON)
extern GLUINT32                       gSecurityAcessDelayTimeOnBoot[KIND_OF_SECURITY_LEVEL];
extern GLUINT8                        gSecurityAcessAttempNumber[KIND_OF_SECURITY_LEVEL];   
extern GLUINT8                        gSecurityAcessAttempNumberExceeded[KIND_OF_SECURITY_LEVEL];
extern GLUINT32                       gSecurityAcessDelayTime[KIND_OF_SECURITY_LEVEL];      
extern GLUINT8                        gSecurityAcessSequence[KIND_OF_SECURITY_LEVEL];
#endif

/* 31 */
#if(DCM_SERVICE_31_ENABLED==STD_ON)
extern GLUINT8  gRountineControlSequence[NUMBER_OF_RID];
extern GLUINT8  gRountineControlDidHandle;
#endif

/*********************************************** Macro function ******************************************/        
#define Set_SecLevel(x)                (gSecLevelType=(x))
#define Set_SesCtrl(x)                 (gSesCtrlType=(x))
#define Set_PduId(x)                   (gMsgContextType.dcmRxPduId=(x))
#define Reset_PduId()                  (gMsgContextType.dcmRxPduId=0xFF)
#define Set_P2_Server_Timer(x)         (gP2ServerTimer=(GLUINT32)((x)/DCM_TASK_TIME))
#define Dec_P2_Server_Timer()          (gP2ServerTimer--)
#define Clr_P2_Server_Timer()          (gP2ServerTimer=0)
#define Set_S3_Server_Timer(x)         (gS3ServerTimer=(GLUINT32)((x)/DCM_TASK_TIME))
#define Dec_S3_Server_Timer()          (gS3ServerTimer--)
#define Clr_S3_Server_Timer()          (gS3ServerTimer=0)
#define Set_DiagState(x)               (gDiagState|=(x))
#define Clr_DiagState(x)               (gDiagState&=(~(x)))
#define Reset_DiagState()              (gDiagState=DIAG_IDLE)
#define GetSuppressPosResponseBit()    (gMsgContextType.msgAddInfo.suppressPosResponse)
#define ClrSuppressPosResponseBit()    (gMsgContextType.msgAddInfo.suppressPosResponse=0)
#define SetNegativeResponseCode(x)     (gNegativeResponseCode=(x))
#define ClrNegativeResponseCode()      (gNegativeResponseCode=0)
#define Dec_Max_Number_Of_RCRRP()      (gMaxNumberOfRCRRP--)
#define Reset_Max_Number_Of_RCRRP()    (gMaxNumberOfRCRRP=DCM_NUM_MAX_RESPPEND)
#define Make16Bit(HiByte,LoByte)       ((GLUINT16)((((GLUINT16)(HiByte))<<8)|((GLUINT16)(LoByte))))
#define Make32Bit(HiByte,MiByte,LoByte) ((GLUINT32)((((GLUINT32)(HiByte))<<16)|((GLUINT32)(MiByte)<<8)|((GLUINT32)(LoByte))))
/**************************************************************************************************
* Global Function Prototype
**************************************************************************************************/
/* Defined in AUTOSAR */
extern void Dcm_Init(void);
   
extern GL_ReturnType Dcm_GetSecurityLevel(Dcm_SecLevelType* SecLevel);

extern GL_ReturnType Dcm_GetSesCtrlType(Dcm_SesCtrlType* SesCtrlType);

extern void Dcm_ResetToDefaultSession(void);

extern void Dcm_MainFunction(void);

#if(DCM_DSL_DIAG_RESP_FORCE_RESP_PEND_EN==STD_ON)
  extern void  DslInternal_RCRResponsePending(GLUINT8 ForceRCR_RP);
#else
  extern void  DslInternal_RCRResponsePending(GLUINT8 ForceRCR_RP);
#endif

extern void DsdInternal_ProcessingDone(Dcm_MsgContextType* pMsgContext);
extern void DsdInternal_ProcessingDoneNoResponse (void);


extern void DsdInternal_SetNegResponse(Dcm_MsgContextType* pMsgContext, GLUINT8 ErrorCode);

/* UDS diagnostic service */
#if(DCM_SERVICE_10_ENABLED==STD_ON)
extern void DspInternal_Uds_DiagnosticSessionControl(void);
#endif

extern GLUINT8 Dsd_GetSessionMapId(Dcm_SesCtrlType DcmSessionType) ;

#if(DCM_SERVICE_11_ENABLED==STD_ON)
extern void DspInternal_Uds_EcuReset(void);
#endif

#if(DCM_SERVICE_14_ENABLED==STD_ON)
extern void DspInternal_Uds_ClearDiagnosticInformation(void);
#endif

#if(DCM_SERVICE_19_ENABLED==STD_ON)
extern void DspInternal_Uds_ReadDTCInformation(void);
#endif

#if(DCM_SERVICE_22_ENABLED==STD_ON)
extern void DspInternal_Uds_ReadDataByIdentifier(void);
#endif


#if(DCM_SERVICE_27_ENABLED==STD_ON)
extern void DspInternal_Uds_SecurityAccess(void);

extern void  DsdInternal_SecurityAccessKeyCompared(GLUINT8 level, DcmDspSecurityAccessKey keyIsValid);
#endif

#if(DCM_SERVICE_28_ENABLED==STD_ON)
extern void DspInternal_Uds_CommunicationControl(void);
#endif

#if(DCM_SERVICE_2E_ENABLED==STD_ON)
extern void DspInternal_Uds_WriteDataByIdentifier(void);
#endif

#if(DCM_SERVICE_2F_ENABLED==STD_ON)
extern void DspInternal_Uds_InputOutputControlByIdentifier(void);
#endif

#if(DCM_SERVICE_31_ENABLED==STD_ON)
extern void DspInternal_Uds_RoutineControl(void);

extern void DsdInternal_RoutineStarted(void);
extern void DsdInternal_RoutineStopped(void);
extern void DsdInternal_RequestRoutineResults (void);
#endif 

#if(DCM_SERVICE_3E_ENABLED==STD_ON)
extern void DspInternal_Uds_TesterPresent(void);
#endif

#if(DCM_SERVICE_85_ENABLED==STD_ON)
extern void DspInternal_Uds_ControlDTCSetting(void);
#endif


#endif
