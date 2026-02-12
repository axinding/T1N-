
//#include "App_Boot.h"
#include "AppDcm_Common.h"
#include "diag.h"
#include "appl_can.h"
#include "appl_boot.h"
#include "appl_led.h"

#if(DCM_SERVICE_10_ENABLED==STD_ON)
/******************************************************************************
* Name         :App_DefaultSession 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Default session callback function  
*                
******************************************************************************/
void App_DefaultSession(Dcm_MsgContextType* pMsgContext)
{
  GLUINT32 tempP2Star;
  /* Step 1:Transmit positive response*/
  if(GetSuppressPosResponseBit()==0)/* If positive response is supressed, dont' need make it */
  {
    #if(RESPONSE_WITH_P2TIMER==STD_ON)
    pMsgContext->resData[2]=(GLUINT8)(gDcmDspSessionRow[0].DcmDspSessionP2ServerMax>>8);
    pMsgContext->resData[3]=(GLUINT8)(gDcmDspSessionRow[0].DcmDspSessionP2ServerMax); 
    tempP2Star=gDcmDspSessionRow[0].DcmDspSessionP2StarServerMax/10;
    pMsgContext->resData[4]=(GLUINT8)(tempP2Star>>8);
    pMsgContext->resData[5]=(GLUINT8)(tempP2Star);
    pMsgContext->resDataLen=6;
    #else
    pMsgContext->resDataLen=2;
    #endif
    DsdInternal_ProcessingDone(pMsgContext);
  }
  else
  {
    DsdInternal_ProcessingDoneNoResponse();
  }  
}

/******************************************************************************
* Name         :App_DefaultSession 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Program session callback function  
*                
******************************************************************************/
void App_ProgramSession(Dcm_MsgContextType* pMsgContext)    
{
  /* Check Gear Position before appl go into bootloader mode*/
  if(ReProgramConditionFlag==GL_FALSE)
  {    
    DsdInternal_SetNegResponse(pMsgContext,DCM_E_CONDITIONSNOTCORRECT);
  }
  else
  {  
    /* send NegativeResponseCodeType = 0x78 */    
    DslInternal_RCRResponsePending(1);    
    DsdInternal_ProcessingDoneNoResponse(); 
  }
    
}

/******************************************************************************
* Name         :App_ExtendedSession 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Extended session callback function  
*                
******************************************************************************/
void App_ExtendedSession(Dcm_MsgContextType* pMsgContext)
{
  GLUINT32 tempP2Star;
  /* Step 1:Transmit positive response*/
  if(GetSuppressPosResponseBit()==0)/* If positive response is supressed, dont' need make it */
  {
    #if(RESPONSE_WITH_P2TIMER==STD_ON)
    pMsgContext->resData[2]=(GLUINT8)(gDcmDspSessionRow[2].DcmDspSessionP2ServerMax>>8);
    pMsgContext->resData[3]=(GLUINT8)(gDcmDspSessionRow[2].DcmDspSessionP2ServerMax); 
    tempP2Star=gDcmDspSessionRow[2].DcmDspSessionP2StarServerMax/10;
    pMsgContext->resData[4]=(GLUINT8)(tempP2Star>>8);
    pMsgContext->resData[5]=(GLUINT8)(tempP2Star);
    pMsgContext->resDataLen=6;
    #else
    pMsgContext->resDataLen=2;
    #endif
    Set_SesCtrl(DCM_SESSION_EXTENDED);
    DsdInternal_ProcessingDone(pMsgContext);
  }
  else
  {
    Set_SesCtrl(DCM_SESSION_EXTENDED);
    DsdInternal_ProcessingDoneNoResponse();
  }  
}

/******************************************************************************
* Name         :App_ExtendedSession 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Extended session callback function  
*                
******************************************************************************/
void App_SupplierSession(Dcm_MsgContextType* pMsgContext)
{
  GLUINT32 tempP2Star;
  /* Step 1:Transmit positive response*/
  if(GetSuppressPosResponseBit()==0)/* If positive response is supressed, dont' need make it */
  {
    #if(RESPONSE_WITH_P2TIMER==STD_ON)
    pMsgContext->resData[2]=(GLUINT8)(gDcmDspSessionRow[2].DcmDspSessionP2ServerMax>>8);
    pMsgContext->resData[3]=(GLUINT8)(gDcmDspSessionRow[2].DcmDspSessionP2ServerMax); 
    tempP2Star=gDcmDspSessionRow[2].DcmDspSessionP2StarServerMax/10;
    pMsgContext->resData[4]=(GLUINT8)(tempP2Star>>8);
    pMsgContext->resData[5]=(GLUINT8)(tempP2Star);
    pMsgContext->resDataLen=6;
    #else
    pMsgContext->resDataLen=2;
    #endif
    Set_SesCtrl(DCM_SESSION_SUPPLIER);
    DsdInternal_ProcessingDone(pMsgContext);
  }
  else
  {
    Set_SesCtrl(DCM_SESSION_SUPPLIER);
    DsdInternal_ProcessingDoneNoResponse();
  }  
}


/******************************************************************************
* Name         :App_DefaultSessionPost 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Jump to default session once positive response is transmitted.  
*               Otherwise, do not change session type. 
******************************************************************************/
void App_DefaultSessionPost(GL_ReturnType Result)
{
  GLUINT8 i=0;
  if(Result==E_OK)
  {
    Set_SesCtrl(DCM_SESSION_DEFAULT);                                              
    for(i=0;i<KIND_OF_SECURITY_LEVEL;i++)
    {
      gSecurityAcessSequence[i]=0;
    }
    gSecLevelType=DCM_SEC_LEV_LOCK;
        
    //reset routine Control
    #if(DCM_SERVICE_31_ENABLED==STD_ON)
    gRountineControlDidHandle=0xFFu;/* Reset */           
    for(i=0;i<NUMBER_OF_RID;i++) 
    {
      gRountineControlSequence[i] = 0;      
    }
    #endif        
    // add you code here
		appl_led_set_illumination_state(DIAG_IO_CTRL_ILLUMINATION_NORMAL_MODE); /******IO normal mode*******/
		
		appl_can_set_com_state(GL_TRUE);/*****communication state********/
		
		diag_set_controlDTCSettingOn(GL_TRUE);/*****DTC setting status********/
		
  }
  else
  {
  }
}

/******************************************************************************
* Name         :App_ProgramSessionPost 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Reset once positive response is transmitted.  
*               Otherwise, do not reset. 
******************************************************************************/
void App_ProgramSessionPost(GL_ReturnType Result)
{
  (void)Result;
  
  if(GL_TRUE==ReProgramConditionFlag)
  {    
    /* Reset from here */
    //DisableInterrupts;
    Boot_ReprogramCallBack();
  }
}

/******************************************************************************
* Name         :App_ExtendedSessionPost 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Jump to extended session once positive response is transmitted.  
*               Otherwise, do not change session type. 
******************************************************************************/
void App_ExtendedSessionPost(GL_ReturnType Result)
{    
  if(Result==E_OK)
  {
    //add you code here      
  }
  else
  {
  }
}

/******************************************************************************
* Name         :App_ExtendedSessionPost 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Jump to extended session once positive response is transmitted.  
*               Otherwise, do not change session type. 
******************************************************************************/
void App_SupplierSessionPost(GL_ReturnType Result)
{
     
  if(Result==E_OK)
  {
    //add you code here      
  }
  else
  {
  }
}
#endif
