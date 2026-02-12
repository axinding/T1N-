
#include "AppDcm_Common.h"
#include "common.h"

#if(DCM_SERVICE_11_ENABLED==STD_ON)
/******************************************************************************
* Name         :App_HardReset 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :Hard reset.  
*                
******************************************************************************/
void App_HardReset(Dcm_MsgContextType* pMsgContext)
{ 
  /* Step 1:Transmit positive response*/
  if(GetSuppressPosResponseBit()==0)/* If positive response is supressed, dont' need make it */
  {       
    pMsgContext->resDataLen=2;        
    DsdInternal_ProcessingDone(pMsgContext);
  }
  else
  {
    DsdInternal_ProcessingDoneNoResponse();
  }         
}

/******************************************************************************
* Name         :App_HardResetPost 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :GL_ReturnType Result  
* Return code  :N/A  
* Description  :Hard reset once positive response is transmitted. Otherwise, do  
*               not reset. 
******************************************************************************/
void App_HardResetPost(GL_ReturnType Result)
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
    /* Reset from here */        
    ZK_Reset();                   
  }
  else
  {
  }
}

/******************************************************************************
* Name         :App_SoftReset 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A   
* Description  :Soft reset.  
*                
******************************************************************************/
void App_SoftReset(Dcm_MsgContextType* pMsgContext)
{ 
  /* Step 1:Transmit positive response*/
  if(GetSuppressPosResponseBit()==0)/* If positive response is supressed, dont' need make it */
  {       
    pMsgContext->resDataLen=2;        
    DsdInternal_ProcessingDone(pMsgContext);
  }
  else
  {
    DsdInternal_ProcessingDoneNoResponse();
  }         
}
/******************************************************************************
* Name         :App_SoftResetPost 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :GL_ReturnType Result  
* Return code  :N/A  
* Description  :Keyoff reset once positive response is transmitted. Otherwise, do  
*               not reset. 
******************************************************************************/
void App_SoftResetPost(GL_ReturnType Result)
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
    /* Reset from here */        
    ZK_Reset();                   
  }
  else
  {
  }
}
#endif
