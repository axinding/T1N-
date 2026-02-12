/*
 * AppDcm_Did.c
 *
 *  Created on: 2020年3月24日
 *      Author: terry
 */

#include "AppDcm_Common.h" 
#include "diag_data.h"
#include "common.h"
/* For 0x22 */
#define ReadHandle_0xF183           0
#define ReadHandle_0xF187           1
#define ReadHandle_0xF18A           2
#define ReadHandle_0xF18C           3
#define ReadHandle_0xF190           4
#define ReadHandle_0xF191           5
#define ReadHandle_0xF194           6


#define ReadHandle_0xFD00           7
#define ReadHandle_0xFD01           8
#define ReadHandle_0xFD02           9
#define ReadHandle_0xFD03           10
#define ReadHandle_0xFD04           11

#define ReadHandle_0x1001           12



/* For 0x2E */
#define WriteHandle_0xF187          0
#define WriteHandle_0xF18C          1
#define WriteHandle_0xF190          2
#define WriteHandle_0xF191          3


Dcm_MsgContextType * pMsgContextTemp; 

#if(DCM_SERVICE_22_ENABLED==STD_ON)
/******************************************************************************
* Name         :App_Read0xF183
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :Bootloader version  , Length=32Bytes
*
******************************************************************************/
void App_Read0xF183(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0xF1;
  pMsgContext->resData[1]=0x83;
  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF183].DcmDspDataSize;i++)
  {
		pMsgContext->resData[2+i]=*((uint8_t *)(0x10006800+i));
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF183].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF183].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_Read0xF187
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :Vehicle Manufacturer Spare Part Number , Length=13Bytes
*
******************************************************************************/
void App_Read0xF187(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0xF1;
  pMsgContext->resData[1]=0x87;
  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF187].DcmDspDataSize;i++)
  {
    pMsgContext->resData[2+i]=DID_VehManSparePartNum[i];
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF187].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF187].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Read0xF18A
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :System Supplier Identifier, Length=3Bytes
*
******************************************************************************/
void App_Read0xF18A(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0xF1;
  pMsgContext->resData[1]=0x8A;
  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF18A].DcmDspDataSize;i++)
  {
    pMsgContext->resData[2+i]=DID_SysSupplier[i];
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF18A].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF18A].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Read0xF18C
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :ECU Serial Number DataIdentifier,Length=16Bytes
*
******************************************************************************/
void App_Read0xF18C(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0xF1;
  pMsgContext->resData[1]=0x8C;
  diag_data_read_EcuSerialNum();
  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF18C].DcmDspDataSize;i++)
  {
    pMsgContext->resData[2+i]=DID_EcuSerialNum[i];
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF18C].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF18C].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Read0xF190
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :VIN,Length=17Bytes
*
******************************************************************************/
void App_Read0xF190(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0xF1;
  pMsgContext->resData[1]=0x90;
  diag_data_read_Vin();
  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF190].DcmDspDataSize;i++)
  {
    pMsgContext->resData[2+i]=DID_Vin[i];
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF190].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF190].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Read0xF191
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :Hardware Version Number,Length=10Bytes
*
******************************************************************************/
void App_Read0xF191(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0xF1;
  pMsgContext->resData[1]=0x91;

  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF191].DcmDspDataSize;i++)
  {
    pMsgContext->resData[2+i]=DID_HwVersionNum[i];
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF191].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF191].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Read0xF194
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :Software Version Number,Length=10Bytes
*
******************************************************************************/
void App_Read0xF194(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0xF1;
  pMsgContext->resData[1]=0x94;
  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xF194].DcmDspDataSize;i++)
  {
    pMsgContext->resData[2+i]=DID_SwVersionNum[i];
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xF194].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xF194].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Read0xFD00
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :ECU Supply Voltage, Length=1Byte
*
******************************************************************************/
void App_Read0xFD00(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0xFD;
  pMsgContext->resData[1]=0x00;
	diag_data_read_KL30_voltage();
  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xFD00].DcmDspDataSize;i++)
  {
    pMsgContext->resData[2+i]=DID_PowerVoltage[i];
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xFD00].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xFD00].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Read0xFD01
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :Shift level Position, Length=28Bytes
*
******************************************************************************/
void App_Read0xFD01(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0xFD;
  pMsgContext->resData[1]=0x01;
	diag_data_read_hall_sensor_active_states();
  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xFD01].DcmDspDataSize;i++)
  {
    pMsgContext->resData[2+i]=DID_hall_sensor_active_state[i];
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xFD01].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xFD01].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Read0xFD03
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :unlock button state ,Length=1Bytes
*
******************************************************************************/
void App_Read0xFD03(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0xFD;
  pMsgContext->resData[1]=0x03;
  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xFD03].DcmDspDataSize;i++)
  {
    pMsgContext->resData[2+i]=0;                                     //解锁按键取消
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xFD03].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xFD03].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Read0xCF12
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :park button State,Length=1Byte
*
******************************************************************************/
void App_Read0xFD02(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0xFD;
  pMsgContext->resData[1]=0x02;
  diag_data_read_park_button_advalue();
  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xFD02].DcmDspDataSize;i++)
  {
    pMsgContext->resData[2+i]=DID_park_button_advalue[i];
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xFD02].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xFD02].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}
/******************************************************************************
* Name         :App_Read0xCF13
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :warning State,Length=1Byte
*
******************************************************************************/
void App_Read0xFD04(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0xFD;
  pMsgContext->resData[1]=0x04;
  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0xFD04].DcmDspDataSize;i++)
  {
    pMsgContext->resData[2+i]=0x00;
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0xFD04].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0xFD04].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_Read0x1001
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :Internal SW version,Length=16Byte
*
******************************************************************************/
void App_Read0x1001(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[0]=0x10;
  pMsgContext->resData[1]=0x01;
  for(i=0;i<gDcmDsdSubService_22[ReadHandle_0x1001].DcmDspDataSize;i++)
  {
    pMsgContext->resData[2+i]=DID_InternalSwVersionNum[i];
  }
  pMsgContext->resData+=(gDcmDsdSubService_22[ReadHandle_0x1001].DcmDspDataSize+2);
  pMsgContext->resDataLen+=(gDcmDsdSubService_22[ReadHandle_0x1001].DcmDspDataSize+2);
  DsdInternal_ProcessingDone(pMsgContext);
}



#endif



#if(DCM_SERVICE_2E_ENABLED==STD_ON)
/******************************************************************************
* Name         :App_Write0xF187
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :Vehicle Manufacturer Spare Part Number,Length=13Bytes
*
******************************************************************************/
void App_Write0xF187(Dcm_MsgContextType* pMsgContext)
{
  
	#if 0
    GLUINT8 i;
  for(i=0;i<gDcmDsdSubService_2E[WriteHandle_0xF187].DcmDspDataSize;i++)
  {
    DID_VehManSparePartNum[i] = pMsgContext->reqData[2+i];
  }
  
  diag_data_write_SparePartNum();
	#endif
  gMsgContextType.resDataLen=3;
  DsdInternal_ProcessingDone(pMsgContext);
  //pMsgContextTemp = pMsgContext;

  //   
}
/******************************************************************************
* Name         :App_Write0xF18C
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :ECU Serial Number,Length=16Bytes
*
******************************************************************************/
void App_Write0xF18C(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  for(i=0;i<gDcmDsdSubService_2E[WriteHandle_0xF18C].DcmDspDataSize;i++)
  {
    DID_EcuSerialNum[i] = pMsgContext->reqData[2+i];
  }
  
  diag_data_write_EcuSerialNum();
  gMsgContextType.resDataLen=3;
  DsdInternal_ProcessingDone(pMsgContext);
  //pMsgContextTemp = pMsgContext;

  //   
}

/******************************************************************************
* Name         :App_Write0xF190
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :VIN,Length=17Bytes
*
******************************************************************************/
void App_Write0xF190(Dcm_MsgContextType* pMsgContext)
{
  diag_data_write_Vin(VinNum,pMsgContext->reqData,gDcmDsdSubService_2E[WriteHandle_0xF190].DcmDspDataSize);
  gMsgContextType.resDataLen=3;
	
  DsdInternal_ProcessingDone(pMsgContext);
  //pMsgContextTemp = pMsgContext;

     
}

/******************************************************************************
* Name         :App_Write0xF191
* Called by    :Dcm
* Preconditions:N/A
* Parameters   :Dcm_MsgContextType* pMsgContext
* Return code  :N/A
* Description  :VIN,Length=17Bytes
*
******************************************************************************/
void App_Write0xF191(Dcm_MsgContextType* pMsgContext)
{
	#if 0
  GLUINT8 i;
  for(i=0;i<gDcmDsdSubService_2E[WriteHandle_0xF191].DcmDspDataSize;i++)
  {
    DID_HwVersionNum[i] = pMsgContext->reqData[2+i];
  }
  
  diag_data_write_ECU_Hardware_Number();
	#endif
  gMsgContextType.resDataLen=3;
	
  DsdInternal_ProcessingDone(pMsgContext);
  //pMsgContextTemp = pMsgContext;

     
}



void App_WriteDidDone(void)
{
  DsdInternal_ProcessingDone(pMsgContextTemp);
}
#endif/*DCM_SERVICE_2E_ENABLED==STD_ON*/


