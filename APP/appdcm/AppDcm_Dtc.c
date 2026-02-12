#include "AppDcm_Common.h"
#include "appl_can.h"
#include "appl_hall_hw.h"
#include "diag_data.h"
#include "diag.h"

/******************************************************************************
* Name         :App_ClearDiagnosticInformation 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A 
* Description  :Clear single DTC or group of DTC.  
*                
******************************************************************************/
void App_ClearDiagnosticInformation(Dcm_MsgContextType* pMsgContext)
{    
  GLUINT32 dtcGroup = GLMake32Bit(0,pMsgContext->reqData[1],pMsgContext->reqData[2],pMsgContext->reqData[3]);
      
  /* Check Gear Position before clear dtc */
   GLUINT8 condition=1;

  if(0==condition)
  {     
    DsdInternal_SetNegResponse(pMsgContext,DCM_E_CONDITIONSNOTCORRECT);
  }
  else
  {
    if(dtcGroup == 0xffffffU)
    {
      diag_clear_ram();
      diag_clear_eeprom(); 
      pMsgContext->resDataLen = 1;  
      DsdInternal_ProcessingDone(pMsgContext);		
    }
    else
    {
      DsdInternal_SetNegResponse(pMsgContext,DCM_E_REQUESTOUTOFRANGE);   /* */
    }
  }
}

/******************************************************************************
* Name         :App_ReportNumberOfDTCByStatusMask 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A 
* Description  :Report number of DTC by status mask 0x19 0x01.  
*                
******************************************************************************/
void App_ReportNumberOfDTCByStatusMask(Dcm_MsgContextType* pMsgContext)
{  
  GLUINT8 response[DIAG_DTC_END_IX];

  /* Read data from diagnostics */
  GLUINT8 size = diag_readDtcByMaskIndex((pMsgContext->reqData[2U]), response);

  pMsgContext->resData[2U] = pMsgContext->reqData[2U];
  pMsgContext->resData[3U] = 0x01U;/* ISO14229-1DTCFormat */
  pMsgContext->resData[4U] = 0x00U;
  pMsgContext->resData[5U] = size;

  /* Always set the correct length of the response data. */
  pMsgContext->resDataLen = 6U;  
  
  DsdInternal_ProcessingDone(pMsgContext);

}

/******************************************************************************
* Name         :App_ReportDTCByStatusMask 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :Report DTC by status mask 0x19 0x02.  
*                
******************************************************************************/
void App_ReportDTCByStatusMask(Dcm_MsgContextType* pMsgContext)
{ 
  GLUINT8 i;  
  GLUINT8 response[DIAG_DTC_END_IX]; 
  /* Read data from diagnostics */
  GLUINT8 size = diag_readDtcByMaskIndex((pMsgContext->reqData[2U]), response);     

  for (i = 0U; i < size; i++)
  {
    GLUINT32 dtc = diag_getDtcByIndex(response[i]);
    DiagDTCStatusType statusResponse;

    /* DTC ID*/
    pMsgContext->resData[3U + (i*4U)] = (GLUINT8)((dtc & 0xff0000U) >> (2U*(GLUINT8)8));
    pMsgContext->resData[4U + (i*4U)] = (GLUINT8)((dtc & 0x00ff00U) >> (1U*(GLUINT8)8));
    pMsgContext->resData[5U + (i*4U)] = (GLUINT8)((dtc & 0x0000ffU));

    /* DTC Status*/
    diag_readStatusByDtcIndex(response[i], &statusResponse);
    pMsgContext->resData[6U + (i*4U)] = statusResponse._byte;
  }

  /* Always set the correct length of the response data. */
  pMsgContext->resDataLen = 3U + (4U * size);
  
  /* User service processing finished. */
  DsdInternal_ProcessingDone(pMsgContext);

}

/******************************************************************************
* Name         :App_ReportDTCSnapshortRecordByDTCNumber 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A 0x19 0x04  
*                
******************************************************************************/
void App_ReportDTCSnapshortRecordByDTCNumber(Dcm_MsgContextType* pMsgContext)
{
  GLUINT32 reqDtc = 0;
  GLUINT8 index = 0;  
     
  GLUINT8 DtcSnapshotMinRes = 0x04U;
  GLUINT8 DtcSnapshotNo = 0x05U;
  
  GLUINT16 DID_Snapshot_ECUVol        = 0xCF00U; 
  GLUINT16 DID_Snapshot_vehicleSpeed  = 0xCF01U;  
  GLUINT16 DID_Frequency_Counter      = 0xCF02U;
  GLUINT16 DID_Snapshot_Odemeter      = 0xCF03U;  
  GLUINT16 DID_Snapshot_ShiftLeverPos = 0xCF10U;

  
  GLUINT8  DtcSnapshotRcdNo;  
     
  /*Avoid MISRA rule 9.1*/       
  reqDtc = GLMake32Bit(0,pMsgContext->reqData[2],pMsgContext->reqData[3],pMsgContext->reqData[4]);  
  
  for(index = 0U; index < DIAG_DTC_END_IX; index++)
  {
    if(reqDtc==DiagDTCTable[index].dtcCode)
    {
      break;
    }
  }  
  
  if((index>=DIAG_DTC_END_IX)||((pMsgContext->reqData[5]!=0x01U)&&(pMsgContext->reqData[5]!=0xFFU)))
  {
    /* Request contains invalid DTC - send negative response! */
    DsdInternal_SetNegResponse(pMsgContext,DCM_E_REQUESTOUTOFRANGE);
  }  
  else
  {
    pMsgContext->resData[2] =pMsgContext->reqData[2];
    pMsgContext->resData[3] =pMsgContext->reqData[3];
    pMsgContext->resData[4] =pMsgContext->reqData[4];
    DtcSnapshotRcdNo = pMsgContext->reqData[5];
    pMsgContext->resData[5] = DiagDTCTable[index].dtcStatus._byte;
    
    /* minumum positive response length */
    pMsgContext->resDataLen = DtcSnapshotMinRes;

    if(DiagDTCTable[index].dtcStatus.bit.confirmedDTC==1U)
    {
      /*response DTCsts, snapshot No */
      pMsgContext->resData[6] =DtcSnapshotRcdNo;
      pMsgContext->resData[7] =DtcSnapshotNo;
     
      /*response ECU voltage */
      pMsgContext->resData[8] =GLGetHiByte(DID_Snapshot_ECUVol);
      pMsgContext->resData[9] =GLGetLoByte(DID_Snapshot_ECUVol);
      pMsgContext->resData[10] =GLGetHiByte(DiagDTCTable[index].dtcSnapshotData.batPowerVolt);
			pMsgContext->resData[11] =GLGetLoByte(DiagDTCTable[index].dtcSnapshotData.batPowerVolt);

      /*response Vehicle Speed */
      pMsgContext->resData[12] =GLGetHiByte(DID_Snapshot_vehicleSpeed);
      pMsgContext->resData[13] =GLGetLoByte(DID_Snapshot_vehicleSpeed);
      pMsgContext->resData[14] =GLGetHiByte(DiagDTCTable[index].dtcSnapshotData.vehiclespeed);
			pMsgContext->resData[15] =GLGetLoByte(DiagDTCTable[index].dtcSnapshotData.vehiclespeed);
      
      /*response Frequency Counter*/
      pMsgContext->resData[16] =GLGetHiByte(DID_Frequency_Counter);
      pMsgContext->resData[17] =GLGetLoByte(DID_Frequency_Counter);
      pMsgContext->resData[18] =DiagDTCTable[index].dtcSnapshotData.occurenceCounter;

      /*response Odometer*/
      pMsgContext->resData[19] =GLGetHiByte(DID_Snapshot_Odemeter);
      pMsgContext->resData[20] =GLGetLoByte(DID_Snapshot_Odemeter);
      pMsgContext->resData[21] =GLGetHiLoByte(DiagDTCTable[index].dtcSnapshotData.odo);
      pMsgContext->resData[22] =GLGetLoHiByte(DiagDTCTable[index].dtcSnapshotData.odo);
      pMsgContext->resData[23] =GLGetLoLoByte(DiagDTCTable[index].dtcSnapshotData.odo);


      /*response EGSM Shift Lever Position*/
      pMsgContext->resData[24] =GLGetHiByte(DID_Snapshot_ShiftLeverPos);
      pMsgContext->resData[25] =GLGetLoByte(DID_Snapshot_ShiftLeverPos);
      pMsgContext->resData[26] =DiagDTCTable[index].dtcSnapshotData.shiftLevelPos;      
      
      /*response length*/
      pMsgContext->resDataLen = 27U;

    }
    else
    {
        /* minumum positive response length already */

    }
  }  
  /* User service processing finished. */
  DsdInternal_ProcessingDone(pMsgContext);  
}

/******************************************************************************
* Name         :App_ReportSupportedDTC 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A 0x19 0x0A 
*                
******************************************************************************/
void App_ReportSupportedDTC(Dcm_MsgContextType* pMsgContext)
{    
  GLUINT8 i=0;
  GLUINT8 j=0;

  pMsgContext->resData[2U] = DIAG_DTC_VALID_STATUS_MASK;

  for (i = 0U; i < DIAG_DTC_END_IX; i++)
  {
    if(DiagDTCTable[i].isSupport==GL_TRUE)
    {        
      GLUINT32 dtc = diag_getDtcByIndex(i);
      DiagDTCStatusType statusResponse;

      /* DTC ID*/
      pMsgContext->resData[3U + (j*4U)] = (GLUINT8)((dtc & 0xff0000U) >> (2U*(GLUINT8)8));
      pMsgContext->resData[4U + (j*4U)] = (GLUINT8)((dtc & 0x00ff00U) >> (1U*(GLUINT8)8));
      pMsgContext->resData[5U + (j*4U)] = (GLUINT8)((dtc & 0x0000ffU));

      /* DTC Status*/
      diag_readStatusByDtcIndex(i, &statusResponse);
      pMsgContext->resData[6U + (j*4U)] = statusResponse._byte;
      j++;
    }
    else
    {
      /* Do nothing, next cycle */
    }
  }

  /* Always set the correct length of the response data. */
  pMsgContext->resDataLen = 3U + (4U * j);
 
  /* User service processing finished. */    
  DsdInternal_ProcessingDone(pMsgContext);
}


/******************************************************************************
* Name         :App_DTCRecordOn 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A 0x85 0x01  
*                
******************************************************************************/
void App_DTCRecordOn(Dcm_MsgContextType* pMsgContext)
{  
  GLUINT8 condition=1;
  (void)pMsgContext;
	
  if(0==condition)
  {         
    DsdInternal_SetNegResponse(pMsgContext,DCM_E_CONDITIONSNOTCORRECT);
    pMsgContext->resDataLen=3;
  } 
  else
  {
    diag_set_controlDTCSettingOn(GL_TRUE);
    pMsgContext->resDataLen=2;
  }   
	
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_DTCRecordOff 
* Called by    :Dcm   
* Preconditions:N/A  
* Parameters   :Dcm_MsgContextType* pMsgContext  
* Return code  :N/A  
* Description  :N/A 0x85 0x02  
*                
******************************************************************************/
void App_DTCRecordOff(Dcm_MsgContextType* pMsgContext)
{  
  GLUINT8 condition=1;
  (void)pMsgContext;
   
  if(0==condition)
  {         
    DsdInternal_SetNegResponse(pMsgContext,DCM_E_CONDITIONSNOTCORRECT);
    pMsgContext->resDataLen=3;
  } 
  else
  {
    diag_set_controlDTCSettingOn(GL_FALSE);
    pMsgContext->resDataLen=2;
  }	
  DsdInternal_ProcessingDone(pMsgContext);
}
