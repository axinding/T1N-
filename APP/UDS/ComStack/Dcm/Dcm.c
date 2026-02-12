/*
************************************************************************************************
*   File Name       :Dcm.c
************************************************************************************************
*   Description     : 
*                       
*
************************************************************************************************ 
*   Revision History:
* 
*   Version       Date         Initials     CR#           Descriptions
*   ---------   -----------  ------------  ----------  ---------------
*   1.0                        Terry        N/A           Original
*   
*
************************************************************************************************
*/

/**************************************************************************************************
* Include files
**************************************************************************************************/
#include "Dcm.h"
#include "AppDcm_Common.h"
#include <stdio.h>
       

#define  HAVE_STARTED_ROUNTINE     0x01
#define  HAVE_STOPPED_ROUNTINE     0x02
#define  HAVE_REQ_ROUNTINE_RESULT  0x04


#define  HAVE_GOTTON_SEED     0x01

/************************************** Global variables(Scope:global) ***********************************/ 
Dcm_MsgItemType              gUDS_Physical_DiagBuffer[UDS_PHYS_BUFFER_SIZE]; 
Dcm_MsgItemType              gUDS_Functional_DiagBuffer[UDS_FUNC_BUFFER_SIZE]; 

DcmDslBufferSize             gDcmDslAvailableBufferSize[2]={UDS_PHYS_BUFFER_SIZE,UDS_FUNC_BUFFER_SIZE};

GLUINT8 gDcm_CurrentServiceSubfuncAvail = UDS_SERVICE_WITHOUT_SUB_FUNCTION; 

Dcm_MsgItemType              gNegativeResponseBuffer[NEG_RESP_BUFFER_SIZE];

GLUINT16                       gResponseLength;   

#if(DCM_SERVICE_27_ENABLED==STD_ON)
Dcm_SecLevelType             gSecLevelType;
#endif

Dcm_SesCtrlType              gSesCtrlType = DCM_DEFAULT_SESSION;

Dcm_MsgContextType           gMsgContextType=
{ 
  gUDS_Physical_DiagBuffer, /* reqData */
  8,                        /* reqDataLen */
  gUDS_Physical_DiagBuffer, /* resData */
  8,                        /* resDataLen */
  {UDS_PHYSICAL_ON_CAN_Rx ,0,0},/* msgAddInfo */
  256,                          /* resMaxDataLen */
  0,                            /* idContext */
  0xFF                          /* dcmRxPduId */
};

Dcm_NegativeResponseCodeType gNegativeResponseCode=0;
GLUINT8                        gDiagState;
GLUINT32                       gP2ServerTimer;
GLUINT32                       gS3ServerTimer;
GLUINT8                        gP2ServerTimerStartFlag=0;
GLUINT8                        gS3ServerTimerStartFlag=0;
GLUINT8                        gCurrentSecurityAccessRequestLevel=1;
GLUINT8                        gSecurityDelayTimeOnBootFlag; 

#if(DCM_SERVICE_27_ENABLED==STD_ON)
GLUINT32                       gSecurityAcessDelayTimeOnBoot[KIND_OF_SECURITY_LEVEL];
GLUINT8                        gSecurityAcessAttempNumber[KIND_OF_SECURITY_LEVEL];   
GLUINT8                        gSecurityAcessAttempNumberExceeded[KIND_OF_SECURITY_LEVEL]={0};
GLUINT32                       gSecurityAcessDelayTime[KIND_OF_SECURITY_LEVEL];      
GLUINT8                        gSecurityAcessSequence[KIND_OF_SECURITY_LEVEL];
#endif


/* 31 */
#if(DCM_SERVICE_31_ENABLED==STD_ON)
GLUINT8  gRountineControlSequence[NUMBER_OF_RID]={0};
GLUINT8  gRountineControlDidHandle=0xFF;
#endif


STATIC EcucFunctionNameDef gFunctionHandler=DCM_NULL;
STATIC EcucSubFunctionNameDef gSubFunctionHandler=DCM_NULL;

STATIC EcucPostSubFunctionNameDef gSubFunctionPostHandler =DCM_NULL;

STATIC GLUINT8 gSubServicePosition = 0;

STATIC DidlistType DidList[5];

STATIC GLUINT8 gDcm_RepeatTransmmitFlag=0;  

STATIC GLUINT32 gMaxNumberOfRCRRP=0xFFFFFFFFu;

STATIC GLUINT8 gDidPosition=0;

STATIC GLUINT16 DidCounter=0;

STATIC GLUINT8  SidPosition =0;

STATIC GLUINT32 gDidResDataLen=0;

STATIC GLUINT8 gNumberOfWriteDID = NUMBER_OF_WRITE_DID;


/**************************************************************************************************
 * STATIC FUNCTION DECLARE
 **************************************************************************************************/
STATIC void  DsdInternal_UdsSidDispatcher(void);
STATIC void  DsdInternal_DidDispatcher (void);
STATIC GLUINT8  FindUdsSid(GLUINT8 RequestSid);
STATIC void  DslInternal_Timer_CallbackTask(void);
STATIC void  DsdInternal_10_11_85(void);
STATIC void  DsdInternal_AccessAttemptNumberDec(void);      
STATIC void  DsdInternal_UdsRepeatServiceCall(void);        
STATIC void  DsdInternal_UdsPostServiceProcessing(void);    
STATIC void  DsdInternal_Uds_Common(void);
STATIC void  Dsd_InteralInit(void);

/***************************************************************************************************
 * Function Name:    Dcm_Init
 * 
 * Description:      This function is initialize variables. Need called before Dcm API function.
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
void Dcm_Init(void) 
{
  GLUINT8 i;  
  gNegativeResponseCode = DCM_E_POSITIVERESPONSE;
  Set_SesCtrl(DCM_SESSION_DEFAULT);
  Clr_S3_Server_Timer();
  Reset_DiagState();
  Reset_PduId();
  gSecurityDelayTimeOnBootFlag = 1;
  gDcm_CurrentServiceSubfuncAvail = UDS_SERVICE_WITHOUT_SUB_FUNCTION;
  
  #if(DCM_SERVICE_27_ENABLED==STD_ON)
  for(i=0;i<KIND_OF_SECURITY_LEVEL;i++)
  {
    gSecurityAcessDelayTimeOnBoot[i]=gDcmDspSecurityRow[i].DcmDspSecurityDelayTimeOnBoot/DCM_TASK_TIME;
    gSecurityAcessAttempNumber[i] = gDcmDspSecurityRow[i].DcmDspSecurityNumAttDelay;
    gSecurityAcessDelayTime[i] = gDcmDspSecurityRow[i].DcmDspSecurityDelayTime/DCM_TASK_TIME;
  }
  
  #endif
}

/***************************************************************************************************
 * Function Name:    Dcm_GetSecurityLevel
 * 
 * Description:      This function is get security level.
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
GL_ReturnType Dcm_GetSecurityLevel(Dcm_SecLevelType* SecLevel)
{
   GL_ReturnType result;
   result =(GL_ReturnType)(*SecLevel+1)/2;
   return result;
}

/***************************************************************************************************
 * Function Name:    Dcm_GetSecurityLevelMap
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
GL_ReturnType Dcm_GetSecurityLevelMap (GLUINT8* ReqSecLevel)
{
  GLUINT8 SecLevel = * ReqSecLevel;
  GL_ReturnType result;
  switch(SecLevel)
  {
    case REQUEST_SEED_L1:
    case SEND_KEY_L1:
    {
      result = 1;
      break;
    }
    case REQUEST_SEED_L2:
    case SEND_KEY_L2:
    {
      result = 2;
      break;
    }
    default:
      break;  
  }  
  return result;
}

/***************************************************************************************************
 * Function Name:    Dcm_GetSesCtrlType
 * 
 * Description:      This function is get session state.
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
GL_ReturnType Dcm_GetSesCtrlType(Dcm_SesCtrlType* SesCtrlType) 
{
  GL_ReturnType ret = E_NOT_OK;
  
  *SesCtrlType = gSesCtrlType;
  ret = E_OK;
  return ret;
}

/***************************************************************************************************
 * Function Name:    Dcm_ResetToDefaultSession
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
void Dcm_ResetToDefaultSession(void)
{  
  Set_SesCtrl(DCM_SESSION_DEFAULT);  
}


/***************************************************************************************************
 * Function Name:    Dcm_MainFunction
 * 
 * Description:      This function is main module of DCM, need called cyclic. 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
void Dcm_MainFunction(void) 
{  
  PduInfoType temp;
  GL_ReturnType result;
    
  DsdInternal_UdsPostServiceProcessing();
  DsdInternal_UdsRepeatServiceCall();
  DslInternal_Timer_CallbackTask();
  
  #if(ISO_15031_5==STD_ON)
  
  #endif
  
  DsdInternal_UdsSidDispatcher();
  if(gDcm_RepeatTransmmitFlag==1)
  {
    if((gP2ServerTimer>0)||((gP2ServerTimer==0)&&((gDiagState&DIAG_UDS_RCRP)==DIAG_UDS_RCRP)))
    {
      temp.SduDataPtr = gMsgContextType.resData;
      temp.SduLength = (GLUINT16)gMsgContextType.resDataLen;
      gResponseLength = (GLUINT16)gMsgContextType.resDataLen;
      
      if(gMsgContextType.dcmRxPduId!=0xff)
      {
        result = DcmTransmit(gMsgContextType.dcmRxPduId,&temp);
      }
      else
      {
        result = E_NOT_OK;
      }
      
      if(result == E_OK) /* FF has been correctly transmitted */
      {
        gDcm_RepeatTransmmitFlag = 0;
        gP2ServerTimerStartFlag = 0; /* Stop P2 Timer */
        Clr_P2_Server_Timer();
        
        gFunctionHandler = DCM_NULL;
        gSubFunctionHandler = DCM_NULL;         
        gSubFunctionPostHandler = DCM_NULL;
      
      }
      else
      {
        gDcm_RepeatTransmmitFlag = 1;
      }
    }
    else
    {
      gDcm_RepeatTransmmitFlag = 0;
      Dsd_InteralInit();
    }
  
  }
  else
  {
  }
  
}

/***************************************************************************************************
 * Function Name:    DslInternal_RCRResponsePending
 * 
 * Description:      The application need manual send negative response 0x78, call this function.
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
#if(DCM_DSL_DIAG_RESP_FORCE_RESP_PEND_EN==STD_ON)
void  DslInternal_RCRResponsePending(GLUINT8 ForceRCR_RP) 
{
  PduInfoType temp;
  
  if((gP2ServerTimer==0)||(ForceRCR_RP==1))
  {
    Set_DiagState(DIAG_UDS_RCRP);
        
    SetNegativeResponseCode(DCM_E_REQUESTCORRECTLYRECEIVED_RESPONSEPENDING);
    gNegativeResponseBuffer[0] = 0x7F;
    gNegativeResponseBuffer[1] = gUDS_Physical_DiagBuffer[SidPosition];
    gNegativeResponseBuffer[2] = 0x78;
    
    temp.SduDataPtr = gNegativeResponseBuffer;
    temp.SduLength = NEG_RESP_BUFFER_SIZE;
    gMsgContextType.resData = gNegativeResponseBuffer;
    gMsgContextType.reqDataLen = NEG_RESP_BUFFER_SIZE;
    
    (void)DcmTransmit(gMsgContextType.dcmRxPduId,&temp);
    
    Dec_Max_Number_Of_RCRRP();/* Decrease the allowed maxmum number of 0x78 NR */
  }
  
}
#else
void  DslInternal_RCRResponsePending(GLUINT8 ForceRCR_RP) 
{

}
#endif

/***************************************************************************************************
 * Function Name:    DsdInternal_ProcessingDone
 * 
 * Description:      This function is called after diagnostic, and positive respnose.
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
void DsdInternal_ProcessingDone(Dcm_MsgContextType* pMsgContext) 
{     
  PduInfoType temp;
  GL_ReturnType result = E_OK;
  
  if((gDiagState&DIAG_UDS_RCRP_DONE)!=DIAG_UDS_RCRP_DONE)
  {
    /* Supress positive response or fobidden 0x11 and 0x12 NRC under the condition of functionally-addressing */
    if(((GetSuppressPosResponseBit()==1)&&(gNegativeResponseCode == DCM_E_POSITIVERESPONSE))||(gMsgContextType.resDataLen==0))
    {
    
      /* Start S3 Timer */
      if(gSesCtrlType!=DCM_SESSION_DEFAULT)
      {
        gS3ServerTimerStartFlag =1;
        Set_S3_Server_Timer(gDcmDspNonDefaultSessionS3Server);
      }
      else
      {
      }
      
      Dsd_InteralInit();
    }
    else
    {
      /* Check whether the response length is over the related buffer's buffersize */
      if(gMsgContextType.reqDataLen>UDS_PHYS_BUFFER_SIZE) /* Response is always put in physical buffer */
      {
        DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_REQUESTOUTOFRANGE);
      }
      else
      {
        /* Under the situation of functionally-addressing, not send 0x31 NR */
        if((gMsgContextType.msgAddInfo.reqType==1)&&(gNegativeResponseCode== DCM_E_REQUESTOUTOFRANGE)&&\
        (gDcm_CurrentServiceSubfuncAvail == UDS_SERVICE_WITHOUT_SUB_FUNCTION))
        {         
          /* Start S3 Timer */
          if(gSesCtrlType!=DCM_SESSION_DEFAULT)
          {
            gS3ServerTimerStartFlag =1;
            Set_S3_Server_Timer(gDcmDspNonDefaultSessionS3Server);
          }
          else
          {
          }
          
          Dsd_InteralInit();
        }
        else
        {
        }
      }
      if((gNegativeResponseCode!=0)&&(gNegativeResponseCode!=0x78))
      {        
      
      }      
      else
      {
        pMsgContext->resData = gUDS_Physical_DiagBuffer;
        pMsgContext->reqData = gUDS_Physical_DiagBuffer;
        pMsgContext->resData[0] = pMsgContext->reqData[0]+0x40;//SidOffset;
      }
      /* Positive response or negative response */
      temp.SduDataPtr = pMsgContext->resData;
      temp.SduLength = (GLUINT16)pMsgContext->resDataLen;
      gResponseLength = (GLUINT16)pMsgContext->resDataLen;
      
      if(pMsgContext->dcmRxPduId!=0xff)
      {
        result = DcmTransmit(pMsgContext->dcmRxPduId,&temp);
      }
      else
      {
      }  
      
      
      if(result == E_OK) /* FF has been correctly transmitted */
      {
        gDcm_RepeatTransmmitFlag = 0;
        gP2ServerTimerStartFlag = 0; /* Stop P2 Timer */
        Clr_P2_Server_Timer();
        
        ClrSuppressPosResponseBit();
        gFunctionHandler = DCM_NULL;
        gSubFunctionHandler = DCM_NULL;         
        gSubFunctionPostHandler = DCM_NULL;
      
      }
      else
      {
        gDcm_RepeatTransmmitFlag = 1;
        gFunctionHandler = DCM_NULL;
        gSubFunctionHandler = DCM_NULL; 
      }
      
      ClrNegativeResponseCode();
      
    }
    Reset_Max_Number_Of_RCRRP();
  }
  else
  {     
    Reset_PduId();
    Clr_DiagState(DIAG_UDS_RCRP_DONE);
    gFunctionHandler = DCM_NULL;
    gSubFunctionHandler = DCM_NULL;         
    gSubFunctionPostHandler = DCM_NULL;
  }

}

/***************************************************************************************************
 * Function Name:    DsdInternal_ProcessingDoneNoResponse
 * 
 * Description:        
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
void DsdInternal_ProcessingDoneNoResponse(void) 
{
  gMsgContextType.resDataLen = 0;
  DsdInternal_ProcessingDone(&gMsgContextType);
}

/***************************************************************************************************
 * Function Name:    DsdInternal_SetNegResponse
 * 
 * Description:      The application call this function inform DCM the diagnostic result is Negative response(not include 0x78). 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
void DsdInternal_SetNegResponse(Dcm_MsgContextType* pMsgContext, GLUINT8 ErrorCode) 
{
  if(ErrorCode==0x78)
  {
    return;
  }
  
  if(gNegativeResponseCode==0)
  {
    SetNegativeResponseCode(ErrorCode);
  }
  else
  {
  }
  
  gNegativeResponseBuffer[0]=0x7F;
  gNegativeResponseBuffer[1]=gUDS_Physical_DiagBuffer[SidPosition];
  gNegativeResponseBuffer[2]=gNegativeResponseCode;
  
  pMsgContext->resData = gNegativeResponseBuffer;
  pMsgContext->resDataLen = NEG_RESP_BUFFER_SIZE;
  
}

/***************************************************************************************************
 * Function Name:    DspInternal_Uds_DiagnosticSessionControl
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
/* UDS diagnostic service */
#if(DCM_SERVICE_10_ENABLED==STD_ON)
void DspInternal_Uds_DiagnosticSessionControl(void)
{
  DsdInternal_10_11_85();
}

#endif

/***************************************************************************************************
 * Function Name:    Dsd_GetSessionMapId
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
GLUINT8 Dsd_GetSessionMapId(Dcm_SesCtrlType DcmSessionType) 
{     
  GLUINT8 SessionId = 0;
      
  switch(DcmSessionType) 
  {
    case DCM_DEFAULT_SESSION:
    {
      SessionId = 0x00;
      break;
    }
    case DCM_PROGRAMMING_SESSION:
    {
      SessionId = 0x01;
      break;
    }
    case DCM_EXTENDED_DIAGNOSTIC_SESSION:
    {
      SessionId = 0x02;
      break;
    }
    case DCM_SUPPLIER_SESSION:
    {
      SessionId = 0x03;
      break;
    }
    default:
    {
      SessionId = 0xFF;
      break;
    }
  }   
  return SessionId;  
}

/***************************************************************************************************
 * Function Name:    DspInternal_Uds_EcuReset
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
#if(DCM_SERVICE_11_ENABLED==STD_ON)
void DspInternal_Uds_EcuReset(void)
{
  DsdInternal_10_11_85(); 
}

#endif

/***************************************************************************************************
 * Function Name:    DspInternal_Uds_ClearDiagnosticInformation
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
#if(DCM_SERVICE_14_ENABLED==STD_ON)
void DspInternal_Uds_ClearDiagnosticInformation(void)
{
  /* Check message format */
  if(gMsgContextType.reqDataLen!=4)
  {
    DsdInternal_SetNegResponse(&gMsgContextType, DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);
  }
  else
  {	  
    gSubFunctionHandler=App_ClearDiagnosticInformation;
    (void)(*gSubFunctionHandler)(&gMsgContextType);
  }
}

#endif


/***************************************************************************************************
 * Function Name:    DspInternal_Uds_ReadDTCInformation
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
#if(DCM_SERVICE_19_ENABLED==STD_ON)
void DspInternal_Uds_ReadDTCInformation(void)
{  
  GLUINT8 length=3;
  switch(gMsgContextType.reqData[1])
  {
    case 0x01:
      length = 3;
      break;
    case 0x02:
      length = 3;
      break;
    case 0x04:
      length = 6;
      break;
    case 0x0a:
      length = 2;
      break;            
    default:
      length = 3;
      break; 
  }
  
  /* Check message format */
  if(gMsgContextType.reqDataLen!=length)
  {
    DsdInternal_SetNegResponse(&gMsgContextType, DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);
  }
  else
  {  
    /* Check and call sub-function main handler */
    gSubFunctionHandler = gDcmDsdSubService[gSubServicePosition].DcmDsdSubFunction;
    if(gSubFunctionHandler!=NULL)
    {
      (void)(*gSubFunctionHandler)(&gMsgContextType);
    }
    else
    {
    }  
  }  
}

#endif

/***************************************************************************************************
 * Function Name:    DspInternal_Uds_ReadDataByIdentifier
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
#if(DCM_SERVICE_22_ENABLED==STD_ON)
void DspInternal_Uds_ReadDataByIdentifier(void)
{
  gMsgContextType.reqDataLen-=1;
  /* Check message format */
  if(((gMsgContextType.reqDataLen&0x01)!=0)||(gMsgContextType.reqDataLen>(DcmDspMaxDidToRead*2))||(gMsgContextType.reqDataLen==0))
  {
    DsdInternal_SetNegResponse(&gMsgContextType, DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);
  }
  else
  {
    DsdInternal_DidDispatcher();
  }
}
#endif


/***************************************************************************************************
 * Function Name:    DspInternal_Uds_SecurityAccess
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
#if(DCM_SERVICE_27_ENABLED==STD_ON)
void DspInternal_Uds_SecurityAccess(void)
{
  GLUINT8 i;
  GLUINT8 level;
  
  level =Dcm_GetSecurityLevelMap(gMsgContextType.reqData+1);
  /* Check whether the delay time on boot has elapsed */
  if(gSecurityDelayTimeOnBootFlag!=0)
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);
  }
  /* If attempt number is over the limit, check whether the delay time has elapsed */
  else if(gSecurityAcessAttempNumber[gCurrentSecurityAccessRequestLevel-1]==0)
  {
    if(gSecurityAcessAttempNumberExceeded[gCurrentSecurityAccessRequestLevel-1]==1)
    {
      DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_EXCEEDNUMBEROFATTEMPTS);
      gSecurityAcessAttempNumberExceeded[gCurrentSecurityAccessRequestLevel-1]=0;
    }
    else
    {
      DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_REQUIREDTIMEDELAYNOTEXPIRED);
    }
  }
  /* Get Seed */
  else if(((gMsgContextType.reqData[1]&1)!=0))
  {
    /* Check message format */
    if(gMsgContextType.reqDataLen!=2)
    {
      DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);
      DsdInternal_AccessAttemptNumberDec();
    }
    else if(gSesCtrlType!=gDcmDsdSubService[gSubServicePosition].DcmDsdSubServiceSessionLevelRef)
    {
      DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SUBFUNCTIONNOTSUPPORTEDINACTIVESESSION);
    }
    /*Check the requested Security level has already been cracked, if so, send zero */
    else if(gSecLevelType==level)
    {
      gMsgContextType.resData[1] = gMsgContextType.reqData[1];
      for(i=0;i<gDcmDspSecurityRow[level-1].DcmDspSecuritySeedSize;i++)
      {
        gMsgContextType.resData[2+i]=0x00;
      }
      gCurrentSecurityAccessRequestLevel = level;
      //gSecurityAcessSequence[gCurrentSecurityAccessRequestLevel-1]=HAVE_GOTTON_SEED;
      gMsgContextType.resDataLen= gDcmDspSecurityRow[gCurrentSecurityAccessRequestLevel-1].DcmDspSecuritySeedSize+2;
      DsdInternal_ProcessingDone(&gMsgContextType);
    }
    else  /* If not, call related application callback function to get the seeds */
    {      
      gCurrentSecurityAccessRequestLevel = level;
      gSecurityAcessSequence[level-1]=HAVE_GOTTON_SEED;
      gMsgContextType.resDataLen= gDcmDspSecurityRow[gCurrentSecurityAccessRequestLevel-1].DcmDspSecuritySeedSize+2;
      gSubFunctionHandler=gDcmDsdSubService[gSubServicePosition].DcmDsdSubFunction;
      (void)(*gSubFunctionHandler)(&gMsgContextType);      
    }
  }
  /* Send Key */
  else
  {
    /* Check whether the client has already gotten the seeds */
    if((gSecurityAcessSequence[gCurrentSecurityAccessRequestLevel-1]&HAVE_GOTTON_SEED)!=HAVE_GOTTON_SEED)
    {
      DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_REQUESTSEQUENCEERROR);
      DsdInternal_AccessAttemptNumberDec();
    }
    else
    {
      /* Check whether the send key request's level is equal to latest get seed request's level */
      if(gCurrentSecurityAccessRequestLevel!=level)
      {
        DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_REQUESTSEQUENCEERROR);
        DsdInternal_AccessAttemptNumberDec();
      }
      /* Check message format */
      else if(gMsgContextType.reqDataLen!=(gDcmDspSecurityRow[level-1].DcmDspSecurityKeySize+2))
      {
        DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);
        DsdInternal_AccessAttemptNumberDec();
      }
      else if(gSesCtrlType!=gDcmDsdSubService[gSubServicePosition].DcmDsdSubServiceSessionLevelRef)
      {      
        DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SUBFUNCTIONNOTSUPPORTEDINACTIVESESSION);
    
      }
      else
      {
        /* Call related application callback function to compare the key */
        gSubFunctionHandler=gDcmDsdSubService[gSubServicePosition].DcmDsdSubFunction;
        (void)(*gSubFunctionHandler)(&gMsgContextType);
      }    
    }
  }
  
}


/***************************************************************************************************
 * Function Name:    DsdInternal_SecurityAccessKeyCompared
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
void  DsdInternal_SecurityAccessKeyCompared(GLUINT8 level, DcmDspSecurityAccessKey keyIsValid) 
{  
  if(KEY_IS_VALID==keyIsValid)
  {    
    Set_SecLevel(level); 
  }
  else
  {
  }
}
#endif

/***************************************************************************************************
 * Function Name:    DspInternal_Uds_CommunicationControl
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
#if(DCM_SERVICE_28_ENABLED==STD_ON)
void DspInternal_Uds_CommunicationControl(void) 
{
  if(gMsgContextType.reqDataLen!=3)
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);
  }
  else
  {     
    /* Check and call sub-function main handler */
    gSubFunctionHandler = gDcmDsdSubService[gSubServicePosition].DcmDsdSubFunction;
    if(gSubFunctionHandler!=NULL)
    {
      (void)(*gSubFunctionHandler)(&gMsgContextType);
    }
    else
    {
    }
  } 
}
#endif



/***************************************************************************************************
 * Function Name:    DspInternal_Uds_WriteDataByIdentifier
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
#if(DCM_SERVICE_2E_ENABLED==STD_ON)
void DspInternal_Uds_WriteDataByIdentifier(void) 
{
  GLUINT8 i;
  GLUINT8 error=1;
  GLUINT16 tempdid;
  
  GLUINT8 didposition=0;
  GLUINT8 securitylevel;
  GLUINT8 sessiontype;
  
  tempdid = Make16Bit(gMsgContextType.reqData[1],gMsgContextType.reqData[2]);
  for(i=0;i<gNumberOfWriteDID;i++)
  {
    if(tempdid == gDcmDsdSubService_2E[i].DcmDspDidIdentifier)
    {
      error =0;
      didposition=i;
      i=gNumberOfWriteDID;
      
    }
    else
    {
    }
  }
  
  sessiontype = gDcmDsdSubService_2E[didposition].DcmDspDidWriteSessionRef;
  /* Check whether the requested DID is defined in gDcmDsdSubService_2E */
  if(error==1)
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_REQUESTOUTOFRANGE);
  }
  /* Check if the requested DID supported */
  else if(gDcmDsdSubService_2E[didposition].DcmDspDidUsed!=1)
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_REQUESTOUTOFRANGE);  
  }
  /* Check message format */
  else if(gMsgContextType.reqDataLen!=(3+gDcmDsdSubService_2E[didposition].DcmDspDataSize))
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);  
  }
  /* Check session condition */
  else if((sessiontype&gSesCtrlType)==0)
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
  }
  /* Check adressing mode */
  else if((gMsgContextType.msgAddInfo.reqType==UDS_FUNCTIONAL_ON_CAN_Rx)&&((gDcmDsdSubService_2E[didposition].AddressingMode&FUNCTIONAL_REQ_SUPPORTED)!=FUNCTIONAL_REQ_SUPPORTED))
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
  }
  else if((gMsgContextType.msgAddInfo.reqType==UDS_PHYSICAL_ON_CAN_Rx)&&((gDcmDsdSubService_2E[didposition].AddressingMode&PHYSICAL_REQ_SUPPORTED)!=PHYSICAL_REQ_SUPPORTED))
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
  }
  else
  {
    /* Check whether the security condition is met */
    securitylevel = gDcmDsdSubService_2E[didposition].DcmDspDidWriteSecurityLevelRef;
    if(securitylevel!=0)
    {
      #if(DCM_SERVICE_27_ENABLED==STD_ON)
      if((securitylevel&gSecLevelType)==0)
      {
        DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SECURITYACCESSDENIED);  
      }
      
      #endif
      #if(DCM_SERVICE_27_ENABLED==STD_ON)
      else
      {
      #endif
        /* No error happened, give positive response */
        gMsgContextType.resData+=1;
        gMsgContextType.reqData+=1;
        gSubFunctionHandler = gDcmDsdSubService_2E[didposition].DcmDspDataWriteFnc;
        (void)(*gSubFunctionHandler)(&gMsgContextType);
      #if(DCM_SERVICE_27_ENABLED==STD_ON)
      }
      #endif
    
    }
  }
 
}

#endif


/***************************************************************************************************
 * Function Name:    DspInternal_Uds_InputOutputControlByIdentifier
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
#if(DCM_SERVICE_2F_ENABLED==STD_ON)
void DspInternal_Uds_InputOutputControlByIdentifier(void) 
{
  GLUINT8 i;
  GLUINT8 error=1;
  GLUINT16 tempdid;
  
  GLUINT8 didposition=0;
  GLUINT8 securitylevel;
  GLUINT8 sessiontype;
  
  GLUINT8 ioctrlparameter;  
  GLUINT32 recordsize=0;
    
  tempdid = Make16Bit(gMsgContextType.reqData[1],gMsgContextType.reqData[2]);
  ioctrlparameter = gMsgContextType.reqData[3];
  
  for(i=0;i<NUMBER_OF_CONTROL_DID;i++)
  {
    if(tempdid == gDcmDsdSubService_2F[i].DcmDspDidIdentifier)  
    {
      error =0;
      didposition=i;
      i=NUMBER_OF_CONTROL_DID;      
    }
    else
    {
    }
  }
  
  sessiontype = gDcmDsdSubService_2F[didposition].DcmDspDidControlSessionRef;
	if(ioctrlparameter==0x03)
	{
   recordsize =  gDcmDsdSubService_2F[didposition].RecordSizes.DcmDspDidControlEnableMaskRecordSize+
                gDcmDsdSubService_2F[didposition].RecordSizes.DcmDspDidControlStatusRecordSize;
	}
	else
	{
	 recordsize =  gDcmDsdSubService_2F[didposition].RecordSizes.DcmDspDidControlEnableMaskRecordSize;
	}
              
  /* Check whether the requested DID is defined in gDcmDsdSubService_2E */
  if(error==1)
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_REQUESTOUTOFRANGE);
  }  
  /* Check message format */
  else if(gMsgContextType.reqDataLen!=(3+recordsize))
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);  
  }
  /* Check session condition */
  else if((sessiontype&gSesCtrlType)==0)
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
  }
  /* Check adressing mode */
  else if((gMsgContextType.msgAddInfo.reqType==UDS_FUNCTIONAL_ON_CAN_Rx)&&((gDcmDsdSubService_2F[didposition].AddressingMode&FUNCTIONAL_REQ_SUPPORTED)!=FUNCTIONAL_REQ_SUPPORTED))
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
  }
  else if((gMsgContextType.msgAddInfo.reqType==UDS_PHYSICAL_ON_CAN_Rx)&&((gDcmDsdSubService_2F[didposition].AddressingMode&PHYSICAL_REQ_SUPPORTED)!=PHYSICAL_REQ_SUPPORTED))
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
  }
  else
  {
    /* Check whether the security condition is met */
    securitylevel = gDcmDsdSubService_2F[didposition].DcmDspDidControlSecurityLevelRef;
    if(securitylevel!=0)
    {
      #if(DCM_SERVICE_27_ENABLED==STD_ON)
      if((securitylevel&gSecLevelType)==0)
      {
        DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SECURITYACCESSDENIED);  
      }
      
      #endif
      #if(DCM_SERVICE_27_ENABLED==STD_ON)
      else
      {
      #endif
        /* No error happened, give positive response */
        switch(ioctrlparameter)  
        {
          case 0x00:
          {        
            gSubFunctionHandler = gDcmDsdSubService_2F[didposition].DcmDspDataReturnControlToEcuFnc;    
            break;
          }
          case 0x01:
          {        
            gSubFunctionHandler = gDcmDsdSubService_2F[didposition].DcmDspDataResetToDefaultFnc;    
            break;
          }
          case 0x02:
          {        
            gSubFunctionHandler = gDcmDsdSubService_2F[didposition].DcmDspDataFreezeCurrentStateFnc;    
            break;
          }
          case 0x03:
          {        
            gSubFunctionHandler = gDcmDsdSubService_2F[didposition].DcmDspDataShortTermAdjustmentFnc;    
            break;
          }
          default:
            gSubFunctionHandler= DCM_NULL;
            break;          
        }
        
        
        if(DCM_NULL==gSubFunctionHandler)
        {          
          DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SUBFUNCTIONNOTSUPPORTED);      
        }
        else
        {          
          gMsgContextType.resData+=1;
          gMsgContextType.reqData+=1;
          (void)(*gSubFunctionHandler)(&gMsgContextType); 
        }
      #if(DCM_SERVICE_27_ENABLED==STD_ON)
      }
      #endif
    
    }
  }
 
}

#endif

/***************************************************************************************************
 * Function Name:    DspInternal_Uds_RoutineControl
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
#if(DCM_SERVICE_31_ENABLED==STD_ON)
void DspInternal_Uds_RoutineControl(void) 
{
  GLUINT8 i;
  
  GLUINT16 routineId=0;  /* Default value, in case find the first RID */
  GLUINT8 position = NUMBER_OF_RID;
  
  GLUINT8 securitylevel;
  GLUINT8 sessiontype=0xFF;  
  
  routineId = Make16Bit(gMsgContextType.reqData[2],gMsgContextType.reqData[3]);  
  
  /* Check whether the requested RID is supported */
  for(i=0;i<NUMBER_OF_RID;i++)
  {
    if(routineId==DcmDspRoutineIdentifierTable_31[i].DcmDspRoutineIdentifier)
    {
      position=i;
      sessiontype = DcmDspRoutineIdentifierTable_31[position].DcmDspRoutineInfoRef.RoutineAuthorization.DcmDspRoutineSessionRef;
      i=NUMBER_OF_RID; 
    }
    else
    {
    }
  }
  
  if(position==NUMBER_OF_RID) /* No supported RID found */
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_REQUESTOUTOFRANGE);
  }
  /* Check session condition */
  else if((sessiontype&gSesCtrlType)==0)
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
  }
  /* Check addressing mode */  
  else if((gMsgContextType.msgAddInfo.reqType==UDS_FUNCTIONAL_ON_CAN_Rx)&&\
          ((DcmDspRoutineIdentifierTable_31[position].DcmDspRoutineInfoRef.RoutineAuthorization.AddressingMode&FUNCTIONAL_REQ_SUPPORTED)!=FUNCTIONAL_REQ_SUPPORTED))
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
  }
  else if((gMsgContextType.msgAddInfo.reqType==UDS_PHYSICAL_ON_CAN_Rx)&&\
          ((DcmDspRoutineIdentifierTable_31[position].DcmDspRoutineInfoRef.RoutineAuthorization.AddressingMode&PHYSICAL_REQ_SUPPORTED)!=PHYSICAL_REQ_SUPPORTED))
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
  }
  else
  {
    /* Check security condition */
    securitylevel = DcmDspRoutineIdentifierTable_31[position].DcmDspRoutineInfoRef.RoutineAuthorization.DcmDspRoutineSecurityLevelRef;
    
    #if(DCM_SERVICE_27_ENABLED==STD_ON)
    if((securitylevel!=0)&&((securitylevel&gSecLevelType)==0))
    {
      DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SECURITYACCESSDENIED);  
    }
    else
    {      
    #endif
      if(gMsgContextType.reqData[1]==START_ROUTINE)
      {
        /* If routine control signal is fixed, Check message format */
        if(DcmDspRoutineIdentifierTable_31[position].DcmDspRoutineFixedLength==1)
        {
          if(gMsgContextType.reqDataLen!=4+DcmDspRoutineIdentifierTable_31[position].DcmDspRoutineInfoRef.DcmDspStartRoutineIn.DcmDspRoutineSignalLength)
          {
            DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);  
          }
          else
          {
            gSubFunctionHandler=DcmDspRoutineIdentifierTable_31[position].DcmDspStartRoutineFnc; 
          }
        }
        else
        {
          gSubFunctionHandler=DcmDspRoutineIdentifierTable_31[position].DcmDspStartRoutineFnc; 
        }
        
        if(gSubFunctionHandler==DCM_NULL)
        {
          DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SUBFUNCTIONNOTSUPPORTED);  
        }
        else
        {
          gRountineControlDidHandle = position;
          (*gSubFunctionHandler)(&gMsgContextType);
        }
      
      }
      else
      {     
        /* Check whether the requested routine has been started */
        if((gRountineControlSequence[position]&HAVE_STARTED_ROUNTINE)!=HAVE_STARTED_ROUNTINE)
        {
          DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_REQUESTSEQUENCEERROR);  
        }
        else
        {
          /* Call related application callback function */
          if(gMsgContextType.reqData[1]==STOP_ROUTINE)
          {
            /* If routine control signal is fixed, check message format */
            if(DcmDspRoutineIdentifierTable_31[position].DcmDspRoutineFixedLength==1)
            {
              if(gMsgContextType.reqDataLen!=4+DcmDspRoutineIdentifierTable_31[position].DcmDspRoutineInfoRef.DcmDspStartRoutineIn.DcmDspRoutineSignalLength)
              {
                DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);  
              }
              else
              {
                gSubFunctionHandler=DcmDspRoutineIdentifierTable_31[position].DcmDspStopRoutineFnc; 
              }
            }
            else
            {
              gSubFunctionHandler=DcmDspRoutineIdentifierTable_31[position].DcmDspStopRoutineFnc; 
            }
            
            if(gSubFunctionHandler==DCM_NULL)
            {
              DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SUBFUNCTIONNOTSUPPORTED);  
            }
            else
            {
              gRountineControlDidHandle = position;
              (*gSubFunctionHandler)(&gMsgContextType);
              
              if((HAVE_REQ_ROUNTINE_RESULT|HAVE_STARTED_ROUNTINE) == gRountineControlSequence[position])
              {
                gRountineControlSequence[position]=0;
              }
              else
              {
                //gRountineControlSequence[position]|=HAVE_STOPPED_ROUNTINE;
              }
            }
          }
          else if(gMsgContextType.reqData[1]==REQUEST_ROUTINE_RESULT)
          {
            /* If routine control signal is fixed, check message format */
            if(DcmDspRoutineIdentifierTable_31[position].DcmDspRoutineFixedLength==1)
            {
              if(gMsgContextType.reqDataLen!=4+DcmDspRoutineIdentifierTable_31[position].DcmDspRoutineInfoRef.DcmDspStartRoutineIn.DcmDspRoutineSignalLength)
              {
                DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);  
              }
              else
              {
                gSubFunctionHandler=DcmDspRoutineIdentifierTable_31[position].DcmDspRequestResultsRoutineFnc; 
              }
            }
            else
            {
              gSubFunctionHandler=DcmDspRoutineIdentifierTable_31[position].DcmDspRequestResultsRoutineFnc; 
            }
            
            if(gSubFunctionHandler==DCM_NULL)
            {
              DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SUBFUNCTIONNOTSUPPORTED);  
            }
            else
            {               
              (*gSubFunctionHandler)(&gMsgContextType);
              
              if((HAVE_STOPPED_ROUNTINE|HAVE_STARTED_ROUNTINE) == gRountineControlSequence[position])
              {
                gRountineControlSequence[position]=0;
              }
              else
              {
                //gRountineControlSequence[position]|=HAVE_REQ_ROUNTINE_RESULT;
              }
            }
          }
          else
          {
            DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SUBFUNCTIONNOTSUPPORTED);  
          }            
        }        
      }        
    }    
    
    #if(DCM_SERVICE_27_ENABLED==STD_ON)
    }
    #endif 
}


/***************************************************************************************************
 * Function Name:    DsdInternal_RoutineStarted
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
void  DsdInternal_RoutineStarted(void) 
{
  gRountineControlSequence[gRountineControlDidHandle]=HAVE_STARTED_ROUNTINE;
}

void DsdInternal_RoutineStopped(void) 
{
}

void DsdInternal_RequestRoutineResults(void) 
{
}
#endif 



/***************************************************************************************************
 * Function Name:    DspInternal_Uds_TesterPresent
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
#if(DCM_SERVICE_3E_ENABLED==STD_ON)
void DspInternal_Uds_TesterPresent(void) 
{
  /* Check message format */
  if(gMsgContextType.reqDataLen!=2)
  {
    DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);
  }
  else
  {
    gMsgContextType.resDataLen=2;
    DsdInternal_ProcessingDone(&gMsgContextType);
  }
}

#endif

/***************************************************************************************************
 * Function Name:    DspInternal_Uds_ControlDTCSetting
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
#if(DCM_SERVICE_85_ENABLED==STD_ON)
void DspInternal_Uds_ControlDTCSetting(void) 
{   
  DsdInternal_10_11_85();
}

#endif


/***************************************************************************************************
 * Function Name:    DsdInternal_UdsSidDispatcher
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
/* Call Service Table Function */
STATIC void  DsdInternal_UdsSidDispatcher(void)
{
  GLUINT8 i=0xFF; /* Service */
  GLUINT8 j=0xFF; /* Sub Service */ 
  
  GLUINT8 sessiontype;
  GLUINT8 securitylevel;      
  
  if((gDiagState&DIAG_UDS_INDICATION)==DIAG_UDS_INDICATION)
  {
    Clr_DiagState(DIAG_UDS_INDICATION);
    if(gMsgContextType.msgAddInfo.reqType==UDS_PHYSICAL_ON_CAN_Rx)
    {      
      gMsgContextType.resData = &gUDS_Physical_DiagBuffer[gMsgContextType.reqDataLen]; 
    }
    else if (gMsgContextType.msgAddInfo.reqType==UDS_FUNCTIONAL_ON_CAN_Rx)
    {
      gMsgContextType.resData = &gUDS_Functional_DiagBuffer[gMsgContextType.reqDataLen];
    }
    else
    {
      /* Do Nothing */
    }
     Set_DiagState(DIAG_UDS_PROCESSING);     
    i =  FindUdsSid(gMsgContextType.reqData[0]);
    
    if(i==0xFF)   
    {
      DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SERVICENOTSUPPORTED);      
    }
    else
    {       
     
       
       gFunctionHandler = gServiceTable_1[i].ServiceTable.DcmDsdSidTabFnc;
       
       gDcm_CurrentServiceSubfuncAvail= gServiceTable_1[i].ServiceTable.DcmDsdSidTabSubfuncAvail;
       
       if(UDS_SERVICE_WITHOUT_SUB_FUNCTION==gDcm_CurrentServiceSubfuncAvail)
       {           
         /* Check adressing mode */
         if((gMsgContextType.msgAddInfo.reqType==UDS_FUNCTIONAL_ON_CAN_Rx)&&
            ((gServiceTable_1[i].AddressingMode&FUNCTIONAL_REQ_SUPPORTED)!=FUNCTIONAL_REQ_SUPPORTED))
         {          
           DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
         }
         else if((gMsgContextType.msgAddInfo.reqType==UDS_PHYSICAL_ON_CAN_Rx)&&
                ((gServiceTable_1[i].AddressingMode&PHYSICAL_REQ_SUPPORTED)!=PHYSICAL_REQ_SUPPORTED))
         {
           DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
         }
         else
         {
           gMsgContextType.resData = gUDS_Physical_DiagBuffer;
           (*gFunctionHandler)();
         }       
       }
       else   /* Support Sub Services */
       {
         gSubServicePosition=0xFF;
         for(j=gServiceTable_1[i].FirstSubService; j<=gServiceTable_1[i].LastSubService; j++)
         {         
           if((gMsgContextType.reqData[1]&0x7F)==gDcmDsdSubService[j].DcmDsdSubServiceId)
           {
              if((gMsgContextType.reqData[1]&0x80)==0)
              {
                gMsgContextType.msgAddInfo.suppressPosResponse=0;
              }
              else
              {
                gMsgContextType.msgAddInfo.suppressPosResponse=1;
              }
             gSubServicePosition=j;
             break;
           }
         }
         
         if(gSubServicePosition==0xFF)
         {
           DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SUBFUNCTIONNOTSUPPORTED);      
         }
         else
         {           
           sessiontype= gDcmDsdSubService[j].DcmDsdSubServiceSessionLevelRef;
           securitylevel= gDcmDsdSubService[j].DcmDsdSubServiceSecurityLevelRef;           
           /* Check session type */
           if((sessiontype&gSesCtrlType)==0)
           {                       
             DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);           
           }
           /* Check security level */
           else if((securitylevel!=0)&&((securitylevel&gSecLevelType)==0))         
           {                       
             DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SECURITYACCESSDENIED);           
           }
           /* Check adressing mode */
           else if((gMsgContextType.msgAddInfo.reqType==UDS_FUNCTIONAL_ON_CAN_Rx)&&
                  ((gDcmDsdSubService[j].AddressingMode&FUNCTIONAL_REQ_SUPPORTED)!=FUNCTIONAL_REQ_SUPPORTED))
           {          
             DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
           }
           else if((gMsgContextType.msgAddInfo.reqType==UDS_PHYSICAL_ON_CAN_Rx)&&
                  ((gDcmDsdSubService[j].AddressingMode&PHYSICAL_REQ_SUPPORTED)!=PHYSICAL_REQ_SUPPORTED))
           {
             DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);  
           }
           else
           {
             gMsgContextType.resData = gUDS_Physical_DiagBuffer;
             (*gFunctionHandler)();
           }       
         }
         
       }
    }
  }
    
  if(gNegativeResponseCode!=0)
  {
    DsdInternal_ProcessingDone(&gMsgContextType);
  }    
}

/***************************************************************************************************
 * Function Name:    DsdInternal_DidDispatcher
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
STATIC void  DsdInternal_DidDispatcher(void)
{
   GLUINT16 tempdid;
   GLUINT8* tempreqdata;
   
   GLUINT16 i;
   GLUINT16 j;
   GLUINT8 securitylevel;
   GLUINT8 sessiontype;
   GLUINT8 error = 0;
   
   tempreqdata = gMsgContextType.reqData;
   gDidPosition =0;
   DidCounter = 0;
   
   /* Check whether the request DIDs are supported and record total number of DID */
   for(i=0;i<gMsgContextType.reqDataLen; i+=2)
   {
     tempdid=Make16Bit(gMsgContextType.reqData[1],gMsgContextType.reqData[2]);
     
     for(j=0;j<NUMBER_OF_READ_DID;j++)
     {
       if(tempdid==gDcmDsdSubService_22[j].DcmDspDidIdentifier)
       {
         /* Check session type */
         sessiontype = gDcmDsdSubService_22[j].DcmDspDidReadSessionRef;
         if((sessiontype&gSesCtrlType)==0)
         {
           gMsgContextType.reqData = tempreqdata;
           
           DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);
           
           i=(GLUINT16)gMsgContextType.reqDataLen;
           j=NUMBER_OF_READ_DID;
           error=1;
         }
         else
         {
           /* check whether the request DID meet the security access condition */
           securitylevel = gDcmDsdSubService_22[j].DcmDspDidReadSecurityLevelRef;
           
           if(securitylevel!=0)
           {
             #if(DCM_SERVICE_27_ENABLED==STD_ON)
             if((securitylevel & gSecLevelType)==0)  /* 20120826 */
             {
               gMsgContextType.reqData =tempreqdata;
               DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_SECURITYACCESSDENIED);
               i=(GLUINT16)gMsgContextType.reqDataLen;
               j=NUMBER_OF_READ_DID;
               error=1;
             }
             else
             { 
               DidList[DidCounter].Did =tempdid;
               DidList[DidCounter].DidPosition=j;
               DidCounter++;
               gMsgContextType.reqData+=2;
               j=NUMBER_OF_READ_DID;
             }
             #endif
           }     
           else
           {
             DidList[DidCounter].Did =tempdid;
             DidList[DidCounter].DidPosition=j;
             DidCounter++;
             gMsgContextType.reqData+=2;
             j=NUMBER_OF_READ_DID;
             
           }
         }
       }
       else
       {
         if(j==(NUMBER_OF_READ_DID-1))
         {
           DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_REQUESTOUTOFRANGE);
           i=(GLUINT16)gMsgContextType.reqDataLen;
           error=1;
         }
         else
         {
         }
       }
     }     
   }
   
   if(error==0)
   {
     if(DidCounter!=0)
     {
       gMsgContextType.reqData = tempreqdata;
       
       /* check if the number of requested DID is bigger than DcmDspMaxDidToRead */
       if(DidCounter>DcmDspMaxDidToRead)
       {
         DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_CONDITIONSNOTCORRECT);
       }
       else
       {
         /* Call related did processing function */
         (gMsgContextType.resData)+=1;
         gMsgContextType.resDataLen=1;         
         
         gDidResDataLen =gMsgContextType.resDataLen;
         gSubFunctionHandler = gDcmDsdSubService_22[DidList[gDidPosition].DidPosition].DcmDspDataReadFnc;
         (void)(*gSubFunctionHandler)(&gMsgContextType);
       }
     }
     else
     {
     }
   }
   else
   {
   }     
}


/***************************************************************************************************
 * Function Name:    FindUdsSid
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
STATIC GLUINT8  FindUdsSid(GLUINT8 RequestSid)
{
   GLUINT8 result =0xff;
   GLUINT8 offset=0;
   if(((RequestSid&0x40)==0)&&(RequestSid<=0x85))
   {
     if((RequestSid&0x80)!=0)
     {
       offset=0x40;
     }
     else
     {
       
     }
     result =  gCurrentSidMap[RequestSid-offset];
   }   
   else
   {
   }
   return result;

}

/***************************************************************************************************
 * Function Name:    DslInternal_Timer_CallbackTask
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
STATIC void  DslInternal_Timer_CallbackTask(void)
{
  GLUINT8 SessionId;
  #if(DCM_SERVICE_27_ENABLED == STD_ON)
  GLUINT8 i;
  #endif
  
  /* for 0x27, access delay time */
  #if(DCM_SERVICE_27_ENABLED == STD_ON)
  if(gSecurityAcessAttempNumber[gCurrentSecurityAccessRequestLevel-1]==0)
  {
    if(gSecurityAcessDelayTime[gCurrentSecurityAccessRequestLevel-1]!=0)
    {
      gSecurityAcessDelayTime[gCurrentSecurityAccessRequestLevel-1]--;
    }
    else
    {
      gSecurityAcessAttempNumber[gCurrentSecurityAccessRequestLevel-1]= gDcmDspSecurityRow[gCurrentSecurityAccessRequestLevel-1].DcmDspSecurityNumAttDelay;
      gSecurityAcessDelayTime[gCurrentSecurityAccessRequestLevel-1]= gDcmDspSecurityRow[gCurrentSecurityAccessRequestLevel-1].DcmDspSecurityDelayTime;
      for(i=0;i<KIND_OF_SECURITY_LEVEL;i++)
      {
        gSecurityAcessSequence[i]=0;
      }
    }
  }
  else
  {
  
  }
  #endif
  
  /* for 0x27, delay time on boot */
  if(gSecurityDelayTimeOnBootFlag==1)
  {
    if(gSecurityAcessDelayTimeOnBoot[0]!=0)
    {
      gSecurityAcessDelayTimeOnBoot[0]--;
    }
    else
    {
      gSecurityDelayTimeOnBootFlag=0;
      gSecurityAcessDelayTimeOnBoot[0]= gDcmDspSecurityRow[0].DcmDspSecurityDelayTimeOnBoot;
    }
  }
  else
  {
  }
  
  /* S3 Timer */
  if(gS3ServerTimerStartFlag==1)
  {
    if(gS3ServerTimer!=0)
    {
      Dec_S3_Server_Timer();
      if(gS3ServerTimer==0)
      {
        Dcm_ResetToDefaultSession();
        gS3ServerTimerStartFlag=0;
        Dcm_DefaultSessionPost(E_OK);
        
        #if(DCM_SERVICE_27_ENABLED == STD_ON)
        for(i=0;i<KIND_OF_SECURITY_LEVEL;i++)
        {
          gSecurityAcessSequence[i]=0;
        }
        gSecLevelType = DCM_SEC_LEV_LOCK;
        #endif
      }
      else
      {
      }
    }
    else
    {
    }
  
  }
  else
  {
  }
  
  /* P2 and P2* Timer */
  if(gP2ServerTimerStartFlag==1)
  {
    if(gMaxNumberOfRCRRP!=0)
    {
      Dec_P2_Server_Timer();
      /* If P2 timeout, send first 0x78 negative response and change P2 to P2Ext */
      DslInternal_RCRResponsePending(0);
      /* If P2Ext timeout,send following 0x78 negative response */
      SessionId = Dsd_GetSessionMapId(gSesCtrlType);
      
      if((gP2ServerTimer>(GLUINT32)(gDcmDspSessionRow[SessionId].DcmDspSessionP2ServerMax))&&
         (gP2ServerTimer<(GLUINT32)(gDcmDspSessionRow[SessionId].DcmDspSessionP2StarServerMax)))
      {
        DslInternal_RCRResponsePending(1);
      }
      else
      {
      }
    }
    else
    {
      DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_GENERALREJECT);
      DsdInternal_ProcessingDone(&gMsgContextType);
      Set_DiagState(DIAG_UDS_RCRP_DONE);
      
    }
      
  }
  else
  {
  }  
}

/***************************************************************************************************
 * Function Name:    DsdInternal_10_11_85
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
STATIC void  DsdInternal_10_11_85(void)
{

   if(gMsgContextType.reqDataLen!=2)
   {
     DsdInternal_SetNegResponse(&gMsgContextType,DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);
   }
   else
   {
     DsdInternal_Uds_Common();
   }
}

/***************************************************************************************************
 * Function Name:    DsdInternal_AccessAttemptNumberDec
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
STATIC void  DsdInternal_AccessAttemptNumberDec(void)
{
}

/***************************************************************************************************
 * Function Name:    DsdInternal_UdsRepeatServiceCall
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
STATIC void  DsdInternal_UdsRepeatServiceCall(void)
{
  if((gDiagState&DIAG_UDS_PROCESSING)==DIAG_UDS_PROCESSING)
  {
    if(gSubFunctionHandler!=DCM_NULL)
    {
      (void)(*gSubFunctionHandler)(&gMsgContextType);
    }
    else
    {
    }
  }
  else
  {
  }
}

/***************************************************************************************************
 * Function Name:    DsdInternal_UdsPostServiceProcessing
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
STATIC void  DsdInternal_UdsPostServiceProcessing(void)
{
   if((gDiagState&DIAG_UDS_PROCESSING)!=DIAG_UDS_PROCESSING)
   {   
     if(gSubFunctionPostHandler!=DCM_NULL)
     {
       (*gSubFunctionPostHandler)(E_OK);
       gSubFunctionPostHandler = DCM_NULL;
     }
     else
     {
     }      
   }
   else
   {
   }
}

/***************************************************************************************************
 * Function Name:    DsdInternal_Uds_Common
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
STATIC void  DsdInternal_Uds_Common(void)
{
    /* Check and call sub-function main handler */
    gSubFunctionHandler = gDcmDsdSubService[gSubServicePosition].DcmDsdSubFunction;
    if(gSubFunctionHandler!=NULL)
    {
      (void)(*gSubFunctionHandler)(&gMsgContextType);
    }
    else
    {
    }
    
    /* If the there is no error found in main handler, check and call sub-function */
    if((gNegativeResponseCode==0)||(gNegativeResponseCode==0x78))
    {
      if(gDcmDsdSubService[gSubServicePosition].DcmDsdSubFunctionPost!=DCM_NULL)
      {
        gSubFunctionPostHandler = gDcmDsdSubService[gSubServicePosition].DcmDsdSubFunctionPost;
      }
      else
      {
      }
    }
    else
    {
    }
}

/***************************************************************************************************
 * Function Name:    Dsd_InteralInit
 * 
 * Description:      This function is 
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
STATIC void Dsd_InteralInit(void)
{
  gP2ServerTimerStartFlag = 0;
  Clr_P2_Server_Timer();
  ClrSuppressPosResponseBit();
  ClrNegativeResponseCode();  
  Reset_DiagState();
  Reset_PduId();
  gFunctionHandler = DCM_NULL;
  gSubFunctionHandler = DCM_NULL; 
    
}
