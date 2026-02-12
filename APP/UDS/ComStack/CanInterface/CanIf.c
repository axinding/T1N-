/*
************************************************************************************************
*   File Name       :CanIf.c
************************************************************************************************
*   Description     :CAN Interface module Source File, Implementation of CAN Interface provided 
*                    functionality 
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

/**********************************************************************************************
* Head file which is included
***********************************************************************************************/
#include "CanIf.h"
#include "CanIf_Cbk.h"
#include <stdio.h>
//#include "Dem.h"
//#include "appl_can.h"


/**********************************************************************************************
*  Marco
***********************************************************************************************/

#if (1 == CANIF_USED_CONTROLLER_NUM)
 #define CANIF_CANCONTROLLER_TX        0
 #define CANIF_CANCONTROLLER_RX        0
 #define CANIF_CONTROLLER_ID           0
#else 
 #define CANIF_CANCONTROLLER_TX        (CanHardwareObjectConfig[(CanIfTxPduConfig[CanTxPduId]).Hth].controllerRef)
 #define CANIF_CANCONTROLLER_RX        (CanHardwareObjectConfig[Hrh].controllerRef)
 #define CANIF_CONTROLLER_ID           (ControllerId)
#endif

/**********************************************************************************************
*   Global data that are only used by the Can Interface module internally
***********************************************************************************************/

static PduIdType CanIf_TotalRxPduIds = 9;
static PduIdType CanIf_TotalTxPduIds = 2;

//static CanIf_ControllerModeType  CanIf_ControllerMode[CANIF_USED_CONTROLLER_NUM];
CanIf_ControllerModeType  CanIf_ControllerMode[CANIF_USED_CONTROLLER_NUM];

/*used for DET ,except for CanIf_Transmit*/
static  CanIf_InitType    CanIf_InitStatus=CANIF_UNINITIALIZED;

#if (STD_ON == CANIF_PUBLIC_TX_BUFFERING)
PduIdType CanIfTxBufferFillCount;
#endif

#if (STD_ON == CANIF_PDU_CHANNEL_MODE_CONTROL)
CanIf_PduGetModeType CanIfPduMode[CANIF_USED_CONTROLLER_NUM];             
#endif

/**********************************************************************************************
*  For debug
***********************************************************************************************/
                 
/**********************************************************************************************
*   Functions that are only used by the Can Interface module internally
***********************************************************************************************/
//static void CanIf_MemSet(void *pDest,GLUINT8 data,GLUINT16 length);
//static void* CanIf_MemCpy(void * dest, const void  * source, unsigned int count); 
                                           
/* BEGIN_FUNCTION_HDR
***********************************************************************************************
* Function Name: CanIf_MemSet
*                
* Description:   used for setting data value.
*                
* Inputs:        pDest,data,length
*	               
* Outputs:       None
* 
* Limitations:   None
***********************************************************************************************
END_FUNCTION_HDR*/
//static void CanIf_MemSet(void *pDest,uint8_t data,GLUINT16 length)
//{
//	while(length > (GLUINT16)0x0000)
//	{  
//		length--;
//		((uint8_t*)pDest)[length] = data;
//	} 
//}

/* BEGIN_FUNCTION_HDR
***********************************************************************************************
* Function Name: CanIf_MemCpy
*                
* Description:   used for copy data value.
*                
* Inputs:        pDest,source,count
*	               
* Outputs:       dest
* 
* Limitations:   None
***********************************************************************************************
END_FUNCTION_HDR*/
//static void* CanIf_MemCpy(void * dest,const void  * source, unsigned int count)
//{ 
//	uint8_t * sd = (uint8_t *)dest;
//	uint8_t* ss = (uint8_t *)source;
//   
//	while (count > 0)
//	{
//		*sd++ = *ss++;
//		count--;
//	}
//	return(dest);
//}

/* BEGIN_FUNCTION_HDR
*********************************************************************************************** 
Service name:       CanIf_ClearTransmitBuffer    
Syntax:             void CanIf_ClearTransmitBuffer(GLUINT8 ControllerId)
Service ID[hex]:       
Sync/Async:         synchronous  
Reentrancy:         Non Reentrant 
Parameters (in):    ControllerId  the controller which is wanted to clear the buffer                    
Parameters (inout): None 
Parameters (out):   None  
Return value:       None
Description:        clear the  CanIfTxBufferPDUFillflag of CanTxPdu which is belong to
                    the specific  controller
***********************************************************************************************
END_FUNCTION_HDR*/
#if (STD_ON == CANIF_PUBLIC_TX_BUFFERING) 
void CanIf_ClearTransmitBuffer(uint8_t ControllerId)
{
  Can_HwHandleType CanTxPduId=0;
  for(CanTxPduId=0;CanTxPduId<CanIf_TotalTxPduIds;CanTxPduId++)
  {
    if(CANIF_CONTROLLER_ID == CANIF_CANCONTROLLER_TX)
    {
      if(GL_TRUE == CanIfTxBufferPDUFillflag[CanTxPduId])
      {
        CanIfTxBufferFillCount--;
        CanIfTxBufferPDUFillflag[CanTxPduId] = FALSE;
      }    
    }
  }
 
}
#endif

/**********************************************************************************************
*  Functionality service  
***********************************************************************************************/ 

/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF218:   
Service name:       CanIf_Init     
Syntax:             void CanIf_Init(const CanIf_ConfigType* ConfigPtr)
Service ID[hex]:    0x1   
Sync/Async:         Synchronous  
Reentrancy:         Non Reentrant 
Parameters (in):    ConfigPtr   Pointer to configuration parameter set, used e.g. for post build 
                                parameters  
Parameters (inout): None 
Parameters (out):   None  
Return value:       None  
Description:        This service Initializes internal and external interfaces of the CAN Interface for the 
                    further processing.   
***********************************************************************************************
END_FUNCTION_HDR*/ 
void CanIf_Init(void)/* const CanIf_ConfigType* ConfigPtr */ 
{
  GLUINT8 i=0;
   
  #if (STD_ON == CANIF_PDU_CHANNEL_MODE_CONTROL)
  for(i = 0;i<CANIF_USED_CONTROLLER_NUM;i++) 
  {
    CanIfPduMode[i]= CANIF_GET_ONLINE;                   
  }
  #endif   /*STD_ON == CANIF_PDU_CHANNEL_MODE_CONTROL*/
   
  CanIf_TotalRxPduIds = CanIfInitNumberOfCanRxPduIds;      
  CanIf_TotalTxPduIds = CanIfInitNumberOfCanTxPduIds;      
   
  #if (STD_ON == CANIF_PUBLIC_TX_BUFFERING)
  (void)CanIf_MemSet(CanIfTxBufferPDUFillflag, FALSE, CanIf_TotalTxPduIds);
  (void)CanIf_MemSet(CanIfTxBufferSdu, 0, (CanIf_TotalTxPduIds*8));
  (void)CanIf_MemSet(CanIfTxBufferPdu, 0,((sizeof(Can_PduType))*CanIf_TotalTxPduIds));

  CanIfTxBufferFillCount = 0; 

  #endif /*STD_ON == CANIF_PUBLIC_TX_BUFFERING*/
   

   
  #if(STD_ON == CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API)           
  (void)CanIf_MemSet(CanIfTxNotifStatus, CANIF_NO_NOTIFICATION, (sizeof(CanIf_NotifStatusType))*CanIf_TotalTxPduIds);
  #endif
   
  #if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)             
  (void)CanIf_MemSet(CanIfRxNotifStatus, CANIF_NO_NOTIFICATION,(sizeof(CanIf_NotifStatusType))*CanIf_TotalRxPduIds);
  #endif   
   
  #if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)                     
  (void)CanIf_MemSet(CanIfRxBufferSduData,0x0,8*CanIf_TotalRxPduIds);
  (void)CanIf_MemSet(CanIfRxBufferSduLength,CANIF_RX_BUFFER_SDU_LENGTH_INITIAL,(sizeof(PduLengthType))*CanIf_TotalRxPduIds);            
  #endif 
  
  CanIf_InitStatus=CANIF_INITIALIZED;
  
}

/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF003:   
Service name:       CanIf_SetControllerMode     
Syntax:             GL_ReturnType CanIf_SetControllerMode(GLUINT8 ControllerId,CanIf_ControllerModeType ControllerMode)
Service ID[hex]:    0x3   
Sync/Async:         Synchronous  
Reentrancy:         Reentrant (Not for the same controller)
Parameters (in):    ControllerId    Abstracted CanIf ControllerId which is assigned to a CAN 
                                    controller, which is requested for mode transition. 
                    ControllerMode  Requested mode transition               
Parameters (inout): None 
Parameters (out):   None  
Return value:       GL_ReturnType  E_OK: Controller mode request has been accepted 
                                    E_NOT_OK: Controller mode request has not been accepted  
Description:        This service calls the corresponding CAN Driver service for changing of the CAN 
                    controller mode.    
***********************************************************************************************
END_FUNCTION_HDR*/
GL_ReturnType CanIf_SetControllerMode(GLUINT8 ControllerId, CanIf_ControllerModeType ControllerMode)
{
  GL_ReturnType ret= E_OK;  
 
  switch(ControllerMode)
  {
    case CANIF_CS_STARTED: 
      if(CANIF_CS_SLEEP == CanIf_ControllerMode[CANIF_CONTROLLER_ID] )
      {
        ret = (GL_ReturnType)Can_SetControllerMode(CANIF_CONTROLLER_ID,CAN_T_WAKEUP); 
      }
      else
      {
        ret = (GL_ReturnType)Can_SetControllerMode(CANIF_CONTROLLER_ID,CAN_T_START); 
      }       
      break;
      
    case CANIF_CS_SLEEP:
      ret = (GL_ReturnType)Can_SetControllerMode(CANIF_CONTROLLER_ID,CAN_T_SLEEP);
      #if (STD_ON == CANIF_PUBLIC_TX_BUFFERING) 
      if(E_OK == ret) 
      {
        CanIf_ClearTransmitBuffer(CANIF_CONTROLLER_ID) ;
      }
      #endif  
      break;
      
    case CANIF_CS_STOPPED:
      ret = (GL_ReturnType)Can_SetControllerMode(CANIF_CONTROLLER_ID,CAN_T_STOP); 
      #if (STD_ON == CANIF_PUBLIC_TX_BUFFERING) 
      if(E_OK == ret) 
      {
        CanIf_ClearTransmitBuffer(CANIF_CONTROLLER_ID) ;
      }
      #endif           
      break;
        
    default:
      ret = E_NOT_OK;
  		break;
  }      
    
  return ret;
}


/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF229:   
Service name:       CanIf_GetControllerMode     
Syntax:             GL_ReturnType CanIf_GetControllerMode(GLUINT8 ControllerId, CanIf_ControllerModeType* ControllerModePtr)
Service ID[hex]:    0x4   
Sync/Async:         Synchronous  
Reentrancy:         Non Reentrant 
Parameters (in):    ControllerId      Abstracted CanIf ControllerId which is assigned to a CAN 
                                      controller, which is requested for current operation mode.  
                    ControllerModePtr Pointer to a memory location, where the current mode of the 
                                      CAN controller will be stored.              
Parameters (inout): None 
Parameters (out):   None  
Return value:       GL_ReturnType  E_OK: Controller mode request has been accepted. 
                                    E_NOT_OK: Controller mode request has not been accepted.
Description:        This service reports about the current status of the requested CAN controller.     
***********************************************************************************************
END_FUNCTION_HDR*/
GL_ReturnType CanIf_GetControllerMode(GLUINT8 ControllerId, CanIf_ControllerModeType* ControllerModePtr)
{
  GL_ReturnType ret = E_OK;
  *ControllerModePtr = (CanIf_ControllerMode[CANIF_CONTROLLER_ID]);
  return ret;
}

/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF008:   
Service name:       CanIf_SetPduMode      
Syntax:             GL_ReturnType CanIf_SetPduMode(GLUINT8 ControllerId, CanIf_PduSetModeType PduModeRequest)
Service ID[hex]:    0x9   
Sync/Async:         Synchronous  
Reentrancy:         Non Reentrant
Parameters (in):    ControllerId    All PDUs of the own ECU connected to the corresponding CanIf 
                                    ControllerId, which is assigned to a physical CAN controller are 
                                    addressed. 
                    PduModeRequest  Requested PDU mode change (see CanIf_PduSetModeType)              
Parameters (inout): None 
Parameters (out):   None  
Return value:       GL_ReturnType  E_OK: Request for mode transition has been accepted. 
                                    GL_E_NOT_OK: Request for mode transition has not been accepted.  
Description:        This service sets the requested mode at the L-PDUs of a predefined logical PDU 
                    channel.    
***********************************************************************************************
END_FUNCTION_HDR*/
#if (CANIF_PDU_CHANNEL_MODE_CONTROL == STD_ON)
GL_ReturnType CanIf_SetPduMode(GLUINT8 ControllerId, CanIf_PduSetModeType PduModeRequest)
{
  GL_ReturnType ret = E_OK;     
     
  if((CANIF_SET_OFFLINE == PduModeRequest)||(CANIF_SET_TX_OFFLINE == PduModeRequest))
  {
    (CanIfPduMode[CANIF_CONTROLLER_ID])&= PduModeRequest;
    #if (STD_ON == CANIF_PUBLIC_TX_BUFFERING) 
    CanIf_ClearTransmitBuffer(CANIF_CONTROLLER_ID);
    #endif
  }
  else if(CANIF_SET_RX_OFFLINE == PduModeRequest) 
  {
    (CanIfPduMode[CANIF_CONTROLLER_ID])&= PduModeRequest;
  }
  else if((CANIF_SET_ONLINE == PduModeRequest )||(CANIF_SET_RX_ONLINE == PduModeRequest )||(CANIF_SET_TX_ONLINE == PduModeRequest ))
  {
    (CanIfPduMode[CANIF_CONTROLLER_ID]) |= PduModeRequest;
  }
  else if(CANIF_SET_TX_OFFLINE_ACTIVE == PduModeRequest)
  {
    (CanIfPduMode[CANIF_CONTROLLER_ID]) |= CANIF_TX_NOTIFY_ENABLE_MASK;
    (CanIfPduMode[CANIF_CONTROLLER_ID]) &= (~CANIF_TX_REQUEST_ENABLE_MASK);
  }
  else
  {
    ret = GL_E_NOT_OK;
  }
      
  return ret;    
}
#endif

/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF009:   
Service name:       CanIf_GetPduMode      
Syntax:             GL_ReturnType CanIf_GetPduMode(int8 ControllerId, CanIf_PduGetModeType* PduModePtr) 
Service ID[hex]:    0xa   
Sync/Async:         Synchronous  
Reentrancy:         Reentrant (Not for the same channel) 
Parameters (in):    ControllerId    All PDUs of the own ECU connected to the corresponding CanIf 
                                    ControllerId, which is assigned to a physical CAN controller 
                                    are addressed.          
Parameters (inout): None 
Parameters (out):   None  
Return value:       PduModePtr   Pointer to a memory location, where the current mode of the 
                                 logical PDU channel will be stored.   
Description:        This service reports the current mode of a requested PDU channel.    
***********************************************************************************************
END_FUNCTION_HDR*/
#if (CANIF_PDU_CHANNEL_MODE_CONTROL == STD_ON)
GL_ReturnType CanIf_GetPduMode(GLUINT8 ControllerId,CanIf_PduGetModeType* PduModePtr)
{
  GL_ReturnType ret = E_OK;  
  *PduModePtr = (CanIf_PduGetModeType)((CanIfPduMode[CANIF_CONTROLLER_ID])&(CANIF_PDU_GETMODE_MASK));       
  return ret;
}
#endif


GLUINT8 CanIf_GetDriverStatus(void)
{
  GLUINT8 ret=0;
  //ret = Can_GetDriverStatus();
  return ret;  
}

/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF005:   
Service name:       CanIf_Transmit    
Syntax:             GL_ReturnType CanIf_Transmit(PduIdType CanTxPduId, const PduInfoType* PduInfoPtr)
Service ID[hex]:    0x05   
Sync/Async:         Synchronous  
Reentrancy:         Non Reentrant 
Parameters (in):    CanTxPduId  L-PDU handle of CAN L-PDU to be transmitted. 
                                This handle specifies the corresponding CAN L-PDU ID and 
                                implicitly the CAN Driver instance as well as the corresponding 
                                CAN controller device. 
                    PduInfoPtr  Pointer to a structure with CAN L-PDU related data: DLC and 
                                pointer to CAN L-SDU buffer                       
Parameters (inout): None 
Parameters (out):   None  
Return value:       GL_ReturnType  E_OK: Controller mode request has been accepted. 
                                    GL_E_NOT_OK: Controller mode request has not been accepted.
Description:        This service reports about the current status of the requested CAN controller.     
***********************************************************************************************
END_FUNCTION_HDR*/ 
GL_ReturnType CanIf_Transmit(PduIdType CanTxPduId, const PduInfoType* PduInfoPtr)
{     
  GLUINT8 i;
  GLUINT8 CanIfTxPduBuffer[8]={0}; 
  Can_PduType CanIfTxPduObject;
  
  Can_ReturnType CanTxResult=CAN_OK;
  GL_ReturnType ret = E_OK;
  CanIfTxPduObject.sdu=CanIfTxPduBuffer;    
  
  if(CANIF_UNINITIALIZED==CanIf_InitStatus)
  {
    ret = GL_E_NOT_OK;
  }
  if(CANIF_CS_STARTED !=  CanIf_ControllerMode[CANIF_CANCONTROLLER_TX])
  {
    if(CANIF_CS_STOPPED==CanIf_ControllerMode[CANIF_CANCONTROLLER_TX])
    {
      //Dem_ReportErrorStatus(CANIF_E_STOPPED, DEM_EVENT_STATUS_FAILED);
    }
    ret = GL_E_NOT_OK;	
  }
  if(E_OK==ret)
  {    
	  #if (CANIF_PDU_CHANNEL_MODE_CONTROL == STD_ON)
    if(0==((CanIfPduMode[CANIF_CANCONTROLLER_TX])&CANIF_TX_REQUEST_ENABLE_MASK))
    {
      if(0==((CanIfPduMode[CANIF_CANCONTROLLER_TX])&CANIF_TX_NOTIFY_ENABLE_MASK))
      {
        //Dem_ReportErrorStatus(CANIF_E_STOPPED, DEM_EVENT_STATUS_FAILED);
        ret = GL_E_NOT_OK;
      }
      else
      {
        ret = E_OK;
        CanIf_TxConfirmation(CanTxPduId);
      }        
    }
    else       
    # endif /*end of #if (CANIF_PDU_CHANNEL_MODE_CONTROL == STD_ON)*/
    {        
      CanIfTxPduObject.swPduHandle=CanTxPduId;      
      CanIfTxPduObject.id = CanIfTxPduConfig[CanTxPduId].CanId;      

      /*DLC Check,must be smaller or equal to 8*/
      if((PduInfoPtr->SduLength)>8)
      {
        CanIfTxPduObject.length=8;
      }
      else
      {
        CanIfTxPduObject.length=(GLUINT8)PduInfoPtr->SduLength;
      }
         
      for(i=0;i<(CanIfTxPduObject.length);i++)
      {
        CanIfTxPduObject.sdu[i]=PduInfoPtr->SduDataPtr[i];
      }
      
	  CanTxResult=Can_Write((CanIfTxPduConfig[CanTxPduId].Hth),&CanIfTxPduObject);

      if(CAN_OK==CanTxResult)
      {
        ret = E_OK;
      }
      else
      {
        ret =  E_NOT_OK;
      }
        
      #if (STD_ON == CANIF_PUBLIC_TX_BUFFERING)
      /*when CAN driver is return busy ,CAN Interface store the complete CANIF 
      Tx L-PDU in the appropriate*/
                        
        if(CAN_BUSY == CanTxResult)
        {
          CANIF_ENTER_CRITICAL_SECTION(); 
          /*CanIfTxBufferFillCount is used for counting the num of CanIfTxBufferPdu which is used*/ 
          if(FALSE == CanIfTxBufferPDUFillflag[CanTxPduId])
          {
            CanIfTxBufferPDUFillflag[CanTxPduId] = TRUE;
            CanIfTxBufferFillCount++;
          }
                          
          /* CANIF068:If the function CanIf_Transmit() is called and if the CanIf has to store 
             the L-PDU in the transmit L-PDU buffer, then if the corresponding CanIfTxBuffer is 
             already filled, the CanIf shall overwrite the older L-PDU with the recent L-PDU.*/
          (void)CanIf_MemCpy((GLUINT8*)CanIfTxBufferSdu[CanTxPduId],(GLUINT8*)(CanIfTxPduObject.sdu), (GLUINT16)(CanIfTxPduObject.length)); 

           CanIfTxBufferPdu[CanTxPduId].id = CanIfTxPduObject.id;
           CanIfTxBufferPdu[CanTxPduId].length = CanIfTxPduObject.length;
           CanIfTxBufferPdu[CanTxPduId].sdu = CanIfTxBufferSdu[CanTxPduId];
           CanIfTxBufferPdu[CanTxPduId].swPduHandle = CanTxPduId;   

           CANIF_LEAVE_CRITICAL_SECTION();
           ret = E_OK;                          
         }          
         #endif /*end of #if (STD_ON == CANIF_PUBLIC_TX_BUFFERING)*/    
    }

  } /*end of else of "if(CANIF_CS_STARTED !=  CanIf_ControllerMode[CANIF_CANCONTROLLER_TX])"*/  
  
  return ret;
}


/**********************************************************************************************
*  Callback notifications  
***********************************************************************************************/ 

/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF007:   
Service name:       CanIf_TxConfirmation   
Syntax:             void CanIf_TxConfirmation(PduIdType CanTxPduId) 
Service ID[hex]:    0x13   
Sync/Async:         Synchronous  
Reentrancy:         Reentrant 
Parameters (in):    CanTxPduId   L-PDU handle of CAN L-PDU successfully transmitted. 
                                 This ID specifies the corresponding CAN L-PDU ID and implicitly the 
                                 CAN Driver instance as well as the corresponding CAN controller device.  
Parameters (inout): None 
Parameters (out):   None  
Return value:       None  
Description:        This service confirms a previously successfully processed transmission of a CAN 
                    TxPDU.    
***********************************************************************************************
END_FUNCTION_HDR*/
void CanIf_TxConfirmation(PduIdType CanTxPduId)
{   
  #if (STD_ON == CANIF_PUBLIC_TX_BUFFERING)
  GLUINT8 i=0;
  #endif      
    
  #if (CANIF_PDU_CHANNEL_MODE_CONTROL == STD_ON)  
  if(0==((CanIfPduMode[CANIF_CANCONTROLLER_TX])&CANIF_TX_NOTIFY_ENABLE_MASK)) 
  {
    ;
  }
  else
  #endif /*end of #if (CANIF_PDU_CHANNEL_MODE_CONTROL == STD_ON) */
  {    
    if(NULL != CanIfTxPduConfig[CanTxPduId].TxConfirmation)
    {       
      #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
      (CanIfTxPduConfig[CanTxPduId].TxConfirmation)(CanIfTxPduConfig[CanTxPduId].UpperLayerHandle);
      #else
      (CanIfTxPduConfig[CanTxPduId].TxConfirmation)(CanTxPduId);
      #endif
      /*
      If configuration parameters CANIF_READTXPDU_NOTIFY_STATUS_API (CANIF609_Conf) and CANIF_READTXPDU_NOTIFY_STATUS 
      (CANIF589_Conf for the transmitted L-PDU are set to TRUE, and if CanIf_TxConfirmation() is called, then the CanIf 
      shall set the notification status for the transmitted L-PDU.
      */
    }  
      
    #if(STD_ON == CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API)
    if(GL_TRUE == CanIfTxPduConfig[CanTxPduId].TxPduReadNotifyStatus)
    {
      CanIfTxNotifStatus[CanTxPduId] = CANIF_TX_RX_NOTIFICATION;
    }      
    #endif
    
    #if (STD_ON == CANIF_PUBLIC_TX_BUFFERING)
    /*After one HTH is free,CANIF shoule initiate a new transmit request of that 
    pending CanIf Tx L-PDU*/
    CANIF_ENTER_CRITICAL_SECTION();
                
    if(0 != CanIfTxBufferFillCount)
    {
      for(i=0;i<CanIf_TotalTxPduIds;i++)
      {
        if((CanIfTxPduConfig[i].Hth == CanIfTxPduConfig[CanTxPduId].Hth)&&(GL_TRUE == CanIfTxBufferPDUFillflag[i]))
        {                       
          if(CAN_OK == Can_Write(CanIfTxPduConfig[i].Hth, &CanIfTxBufferPdu[i] ))
          {
            CanIfTxBufferPDUFillflag[i] = GL_FALSE;
            CanIfTxBufferFillCount --;
          }              
          break; /*jump out ,only send once*/
        }
      }
    }
    CANIF_LEAVE_CRITICAL_SECTION();     
    #endif /*end of #if (STD_ON == CANIF_PUBLIC_TX_BUFFERING)*/
  }     
}


/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF006:   
Service name:       CanIf_RxIndication    
Syntax:             void CanIf_RxIndication(Can_HwHandleType Hrh, Can_IdType CanId, GLUINT8 CanDlc, const GLUINT8* CanSduPtr)
Service ID[hex]:    0x14   
Sync/Async:         Synchronous  
Reentrancy:         Reentrant 
Parameters (in):    Hrh         ID of the corresponding Hardware Object 
                                Range: 0..(total number of HRH -1) 
                    CanId       Standard/Extended CAN ID of CAN L-PDU that has been 
                                successfully received 
                    CanDlc      Data Length Code (length of CAN L-PDU payload) 
                    CanSduPtr   Pointer to received L-SDU (payload)  
Parameters (inout): None 
Parameters (out):   None  
Return value:       None  
Description:        This service indicates a successful reception of a received CAN Rx L-PDU to the 
                    CanIf after passing all filters and validation checks. .    
***********************************************************************************************
END_FUNCTION_HDR*/
void CanIf_RxIndication(Can_HwHandleType Hrh, Can_IdType CanId, GLUINT8 CanDlc, const GLUINT8 *CanSduPtr)
{ 
  PduIdType    handle;
  PduIdType    canIfRxPduId;
  PduInfoType  CanIf_PduRRxPduInfo;  
         
  #if (STD_ON== CANIF_PDU_CHANNEL_MODE_CONTROL)
  if(0==(CanIfPduMode[CANIF_CANCONTROLLER_RX]&CANIF_RX_INDICATION_ENABLE_MASK))
  {
    ;
  }
  else      
  #endif/*#if (STD_ON== CANIF_PDU_CHANNEL_MODE_CONTROL)*/
  {    
    for(handle=0;handle<CanIf_TotalRxPduIds;handle++)     
    {
      #if (STD_ON==CANIF_RX_PDU_RANGE_CANID)                               
      if(NULL!=(CanIfRxPduConfig[handle].RxPduCanIdRangeCfg))
      {
        if((CanId >= ((CanIfRxPduConfig[handle].RxPduCanIdRangeCfg)->RxPduCanIdRangeLowerCanId) )
         &&(CanId <= ((CanIfRxPduConfig[handle].RxPduCanIdRangeCfg)->RxPduCanIdRangeUpperCanId)))
        {
          break;
        }             
      }
      else
      #endif
      {
        if(((CanIfRxPduConfig[handle].CanId)==CanId)&&((CanIfRxPduConfig[handle].Hrh)==Hrh))
        {
          break;
        }
      }
    }/* End of for */
      
    #if(CANIF_FILTER_TYPE_INDEX == CANIF_PRIVATE_SOFTWARE_FILTER_TYPE)       
    if(CANIF_LAST_HRH_RXPDUID !=handle)
    #else
    if(handle<CanIf_TotalRxPduIds)
    #endif
    {
      #if (STD_ON == CANIF_UPPER_LAYER_HANDLE)
      canIfRxPduId = CanIfRxPduConfig[handle].UpperLayerHandle ;
      #else 
      canIfRxPduId = handle;
      #endif
      
              
      #if (STD_ON == CANIF_PRIVATE_DLC_CHECK)
      /*CANIF026: The CanIf shall accept all L-PDUs with a received DLC value equal or 
      greater then the configured DLC value. */
      if(CanDlc < (CanIfRxPduConfig[handle].Length))
      {
        /*abort this message*/
        //Dem_ReportErrorStatus(CANIF_E_INVALID_DLC, DEM_EVENT_STATUS_FAILED);
      }
      else            
      #endif /*end of #if (STD_ON == CANIF_PRIVATE_DLC_CHECK)*/ 
      {
        if(CanDlc>0x08U)
        {
          CanDlc = 0x08U;
        }
               
        #if (STD_ON == CANIF_PRIVATE_DLC_CHECK)
        /*If the CanIf has accepted a L-PDU received via CanIf_RxIndication() during DLC check, 
        the CanIf shall copy the number of bytes according to the configured DLC value
        to the static receive buffer, if configured for that L-PDU , or allow copying
        the data to the upper layer modules.*/
        CanIf_PduRRxPduInfo.SduLength = CanIfRxPduConfig[handle].Length;
        #else
        /*In case of the DLC check is disabled,  the received DLC value is passed in the 
        receive indication notification type <User_RxIndication>(CanRxPduId,*PduInfoPtr),
        to upper layer modules .The upper layer module copies the data to its own buffer always 
        according to the received DLC value and not to the configured DLC value.*/
        CanIf_PduRRxPduInfo.SduLength = CanDlc;
        #endif
                
        CanIf_PduRRxPduInfo.SduDataPtr = (GLUINT8 *)CanSduPtr;                
        
        
        if(NULL !=CanIfRxPduConfig[handle].RxIndication)       
        {
          (CanIfRxPduConfig[handle].RxIndication)(canIfRxPduId,&CanIf_PduRRxPduInfo) ;                       
        }                    
        
              
        #if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
        if(GL_TRUE == CanIfRxPduConfig[handle].RxPduReadNotifyStatus)
        {
          CanIfRxNotifStatus[handle] = CANIF_TX_RX_NOTIFICATION;
        }             
        #endif
            
        #if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)            
        if(GL_TRUE == CanIfRxPduConfig[handle].RxPduReadData)
        {
          #if (STD_ON==CANIF_RX_PDU_RANGE_CANID)
          /*CanIf_ReadRxPduData must not be used for CanRxPduIds, which are defined 
          to receive multiple CAN-Ids (range reception)*/
          if(NULL==CanIfRxPduConfig[handle].RxPduCanIdRangeCfg)
          #endif
          {
            /*If the CanIf has accepted a L-PDU received via CanIf_RxIndication() during DLC check, 
            the CanIf shall copy the number of bytes according to the configured DLC value
            to the static receive buffer, if configured for that L-PDU , or allow copying
            the data to the upper layer modules.*/
            (void)CanIf_MemCpy((GLUINT8*)CanIfRxBufferSduData[handle], (GLUINT8*)CanSduPtr, CanIf_PduRRxPduInfo.SduLength);
            CanIfRxBufferSduLength[handle] = CanIf_PduRRxPduInfo.SduLength;  
          }
        }
        #endif            
      }
    }        
  }
}

/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF218:   
Service name:       CanIf_ControllerBusOff     
Syntax:             void CanIf_ControllerBusOff(GLUINT8 Controller)
Service ID[hex]:    0x16   
Sync/Async:         Synchronous  
Reentrancy:         Reentrant 
Parameters (in):    Controller   CAN controller, where a BusOff occured 
Parameters (inout): None 
Parameters (out):   None  
Return value:       None  
Description:        This service indicates a Controller BusOff event referring to the corresponding 
                    CAN Controller.  
***********************************************************************************************
END_FUNCTION_HDR*/
void CanIf_ControllerBusOff(GLUINT8 Controller)
{  
  CanApp_CbdWrpBusOff();
  
  #if 0
  Can_InitController(Controller,NULL);
  (void)CanIf_SetControllerMode(Controller,CANIF_CS_STARTED);
  #endif
}
void CanIf_ClearBusOff(GLUINT8 Controller)
{
  CanApp_ClearBusOff();
}

void CanIf_ControllerWakeUp(GLUINT8 Controller) 
{    
  //CANIF_USERWAKEUP_FUN; 
  (void)Controller;
}

/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF218:   
Service name:       CanIf_ControllerModeIndication      
Syntax:             void CanIf_ControllerModeIndication(GLUINT8 Controller, CanIf_ControllerModeType ControllerMode) 
Service ID[hex]:    0x17   
Sync/Async:         Synchronous  
Reentrancy:         Reentrant 
Parameters (in):    ControllerId    CAN controller, which state has been transitioned.
                    ControllerMode  Mode to which the CAN controller transitioned 
Parameters (inout): None 
Parameters (out):   None  
Return value:       None  
Description:        This service indicates a controller state transition referring to the corresponding 
                    CAN controller.   
***********************************************************************************************
END_FUNCTION_HDR*/ 
void CanIf_ControllerModeIndication( GLUINT8 Controller, CanIf_ControllerModeType ControllerMode ) 
{    
  switch(ControllerMode)
  {
    case CANIF_CS_SLEEP:
      CanIf_ControllerMode[Controller] = CANIF_CS_SLEEP;  
      break;
    case CANIF_CS_STARTED: 
      CanIf_ControllerMode[Controller] = CANIF_CS_STARTED;   
      break;
    case CANIF_CS_STOPPED:
      CanIf_ControllerMode[Controller] = CANIF_CS_STOPPED;     
      break;
    default:      
  	  break;
  }  
} 

/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF202:   
Service name:       CanIf_ReadTxNotifStatus      
Syntax:             CanIf_NotifStatusType CanIf_ReadTxNotifStatus(PduIdType CanTxPduId)
Service ID[hex]:    0x07   
Sync/Async:         Synchronous  
Reentrancy:         Non Reentrant 
Parameters (in):    CanTxPduId        L-PDU handle of CAN L-PDU to be transmitted. This handle specifies 
                                      the corresponding CAN L-PDU ID and implicitly the CAN Driver instance
                                      as well as the corresponding CAN controller device.
Parameters (inout): None 
Parameters (out):   None  
Return value:       CanIf_NotifStatusType   Current confirmation status of the corresponding CAN Tx L-PDU.
Description:        This service returns the confirmation status (confirmation occured of not) of a specific 
                    static or dynamic CAN Tx L-PDU, requested by the CanTxPduId. 
***********************************************************************************************
END_FUNCTION_HDR*/ 
#if(STD_ON == CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API)
CanIf_NotifStatusType CanIf_ReadTxNotifStatus(PduIdType CanTxPduId)
{
  CanIf_NotifStatusType ret = CANIF_NO_NOTIFICATION;
  
  if(CANIF_TX_RX_NOTIFICATION == CanIfTxNotifStatus[CanTxPduId])
  {
    ret=  CANIF_TX_RX_NOTIFICATION;
    CanIfTxNotifStatus[CanTxPduId] = CANIF_NO_NOTIFICATION;
  }  
  return ret;
}
#endif

/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF230:   
Service name:       CanIf_ReadRxNotifStatus      
Syntax:             CanIf_NotifStatusType CanIf_ReadRxNotifStatus(PduIdType CanRxPduId)
Service ID[hex]:    0x08   
Sync/Async:         Synchronous  
Reentrancy:         Non Reentrant 
Parameters (in):    CanTxPduId        L-PDU handle of CAN L-PDU to be received. This handle specifies 
                                      the corresponding CAN L-PDU ID and implicitly the CAN Driver instance
                                      as well as the corresponding CAN controller device.
Parameters (inout): None 
Parameters (out):   None  
Return value:       CanIf_NotifStatusType Current indication status of the corresponding CAN Rx L-PDU..
Description:        This service returns the indication status (indication occurred or not) of 
                    a specific CAN Rx L-PDU, requested by the CanRxPduId.  
***********************************************************************************************
END_FUNCTION_HDR*/ 
#if(STD_ON == CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API)
CanIf_NotifStatusType CanIf_ReadRxNotifStatus(PduIdType CanRxPduId)
{ 
  CanIf_NotifStatusType ret = CANIF_NO_NOTIFICATION;    
  
  if(CANIF_TX_RX_NOTIFICATION == CanIfRxNotifStatus[CanRxPduId])
  {
    ret=  CANIF_TX_RX_NOTIFICATION;
    CanIfRxNotifStatus[CanRxPduId] = CANIF_NO_NOTIFICATION;
  }   
    
  return ret;
}
#endif

/* BEGIN_FUNCTION_HDR
***********************************************************************************************
CANIF194:   
Service name:       CanIf_ReadRxPduData      
Syntax:             GL_ReturnType CanIf_ReadRxPduData(PduIdType CanRxPduId, PduInfoType* PduInfoPtr)
Service ID[hex]:    0x06  
Sync/Async:         Synchronous  
Reentrancy:         Non Reentrant 
Parameters (in):    CanRxPduId        Receive L-PDU handle of CAN L-PDU. This handle specifies 
                                      the corresponding CAN L-PDU ID and implicitly the CAN Driver 
                                      instance as well as the corresponding CAN controller device.
Parameters (inout): None 
Parameters (out):   PduInfoPtr        Pointer to a structure with CAN L-PDU related data:
                                      DLC and pointer to CAN L-SDU buffer  
Return value:       GL_ReturnType    E_OK: Request for L-PDU data has been accepted
                                      E_NOT_OK: No valid data has been received
Description:        This service provides the CAN DLC and the received data of the requested 
                    CanRxPduId to the calling upper layer.
                    NOTE:This API must not be used for CanRxPduIds, which are defined to receive
                    multiple CAN-Ids (range reception).   
***********************************************************************************************
END_FUNCTION_HDR*/
#if (STD_ON == CANIF_PUBLIC_READRXPDU_DATA_API)
GL_ReturnType CanIf_ReadRxPduData(PduIdType CanRxPduId, PduInfoType* PduInfoPtr)
{
  GL_ReturnType ret = E_NOT_OK;  
    
  /*already has data in buffer*/
  if(CANIF_RX_BUFFER_SDU_LENGTH_INITIAL != (GLUINT8)(CanIfRxBufferSduLength[CanRxPduId]) )
  {
    #if (STD_ON==CANIF_RX_PDU_RANGE_CANID)
    if(NULL==CanIfRxPduConfig[CanRxPduId].RxPduCanIdRangeCfg)
    #endif
    {
      /*During the call of this API the buffer of PduInfoPtr is controlled by the CanIf 
      and this buffer should not be accessed for read/write from another call context. 
      After return of this call the ownership changes to the upper layer.*/
      CANIF_ENTER_CRITICAL_SECTION();
      (void)CanIf_MemCpy((GLUINT8*)(PduInfoPtr->SduDataPtr), CanIfRxBufferSduData[CanRxPduId], (CanIfRxBufferSduLength[CanRxPduId]));          
      PduInfoPtr->SduLength = CanIfRxBufferSduLength[CanRxPduId];
      CANIF_LEAVE_CRITICAL_SECTION();
      ret = E_OK ;
    } 
  }  
  return ret;
}
#endif


void CanIf_ResetBusoffStart(void)
{
  BSP_CAN_Init();
}
