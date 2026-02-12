
 #include "appl_can.h"
 #include "appl_led.h"
 #include "AppDcm_Common.h"


GLBOOL ReProgramConditionFlag=GL_TRUE;

Dcm_MsgContextType *test_buffer;
GLUINT8 *test_buffer_res_data;

/******************************************************************************
* Name         :App_EnableRxAndTx 
* Called by    :Dcm  
* Preconditions:Dcm_MsgContextType* pMsgContext 
* Parameters   :N/A  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_EnableRxAndTx(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 condition=1;
  GLUINT8 commType;
  commType= pMsgContext->reqData[2];
  if(0==condition)
  {
    DsdInternal_SetNegResponse(pMsgContext,DCM_E_CONDITIONSNOTCORRECT);	
  }
  else
  {    
    switch(commType)
    {
      case 0x01:  /* Normal Communication Messages */
      {
        appl_can_set_com_state(GL_TRUE);
        pMsgContext->resDataLen = 2;
        DsdInternal_ProcessingDone(pMsgContext);
        break;
      }
      case 0x02:  /* Network Management Communication Messages */
      {
        DsdInternal_SetNegResponse(pMsgContext,DCM_E_REQUESTOUTOFRANGE);
        break;
      }
      case 0x03:  /* Network Management and Normal Communication Messages */
      {
        appl_can_set_com_state(GL_TRUE);
        pMsgContext->resDataLen = 2;
        DsdInternal_ProcessingDone(pMsgContext);
        break;
      }
      default:
      {
        DsdInternal_SetNegResponse(pMsgContext,DCM_E_REQUESTOUTOFRANGE);
        break;
      }      
    }  
  }    
}

/******************************************************************************
* Name         :App_DisableRxAndTx 
* Called by    :Dcm  
* Preconditions:Dcm_MsgContextType* pMsgContext 
* Parameters   :N/A  
* Return code  :N/A  
* Description  :N/A  
*                
******************************************************************************/
void App_DisableRxAndTx(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 condition=1;
  GLUINT8 commType;
  commType= pMsgContext->reqData[2];
  if(0==condition)
  {
    DsdInternal_SetNegResponse(pMsgContext,DCM_E_CONDITIONSNOTCORRECT);	
  }
  else
  {    
    switch(commType)
    {
      case 0x01:  /* Normal Communication Messages */
      {
        appl_can_set_com_state(GL_FALSE);
        pMsgContext->resDataLen = 2;
        DsdInternal_ProcessingDone(pMsgContext);
        break;
      }
      case 0x02:  /* Network Management Communication Messages */
      {
        DsdInternal_SetNegResponse(pMsgContext,DCM_E_REQUESTOUTOFRANGE);
        break;
      }
      case 0x03:  /* Network Management and Normal Communication Messages */
      {
        appl_can_set_com_state(GL_FALSE);
        pMsgContext->resDataLen = 2;
        DsdInternal_ProcessingDone(pMsgContext);
        break;
      }
      default:
      {
        DsdInternal_SetNegResponse(pMsgContext,DCM_E_REQUESTOUTOFRANGE);
        break;
      }
    }
  }
}


#if(DCM_SERVICE_31_ENABLED==STD_ON)
 /******************************************************************************
* Name         :AppRoutinControlStart0x0203   
* Called by    :Dcm 
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Start RKE Learning  
*                
******************************************************************************/
void AppRoutinControlStart0x0203(Dcm_MsgContextType* pMsgContext)
{
	
	//DsdInternal_ProcessingDone(pMsgContext);
  
}
#endif


/* For 0x2F */
//GLUINT8 DATA_0x10E0[1]=0; 

#if(DCM_SERVICE_2F_ENABLED==STD_ON)
/******************************************************************************
* Name         :App_ReturnControlToEcu_0x4100 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A   50 02 00   //04 2F 50 02 00 AA AA AA  //06 6F 50 02 00 00 AA AA  
*                
******************************************************************************/
void App_ReturnControlToEcu_0x4100(Dcm_MsgContextType* pMsgContext)
{ 
	//test_buffer=pMsgContext;
	//test_buffer_res_data=test_buffer->reqData;
	pMsgContext->resDataLen = 4;
	appl_led_set_illumination_state(DIAG_IO_CTRL_ILLUMINATION_NORMAL_MODE);
	//pMsgContext->resData[3]=0x11;
	DsdInternal_ProcessingDone(pMsgContext);
	
 
}

/******************************************************************************
* Name         :App_GearLampCtrlSet_0x4100 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A    50 02 03   //05 2F 50 02 03 XX AA AA   //05 6F 50 02 03 XX AA AA
*                
******************************************************************************/
void App_GearLampCtrlSet_0x4100(Dcm_MsgContextType* pMsgContext)
{ 
	test_buffer=pMsgContext;
	test_buffer_res_data=test_buffer->reqData;
  pMsgContext->resDataLen = 4;	
//pMsgContext->resData[3]=0x11;
	appl_led_set_illumination_state(DIAG_IO_CTRL_ILLUMINATION_IO_MODE);
	appl_led_set_illumination_data(pMsgContext->reqData[3]);
  DsdInternal_ProcessingDone(pMsgContext); 
}

#endif /*DCM_SERVICE_2F_ENABLED==STD_ON*/
