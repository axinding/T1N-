/*
************************************************************************************************
*   File Name       :Dcm_Lcfg.c
************************************************************************************************
*   Description     :Link-time source file of the Diagnositc communcation manager.This file include 
*                    all the call-back function which will be filled by application. 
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
#include "Dcm_Cfg.h"
#include "Dcm_Types.h"
#include "AppDcm_Common.h"
 
const GLUINT32 gDcmDspNonDefaultSessionS3Server=5000;/*S3 Server Unit:ms*/
const DcmDspSessionRow gDcmDspSessionRow[KIND_OF_SESSION]=
{
  
   /*DcmDspSessionLevel      
                         DcmDspSessionP2ServerMax            
                                  DcmDspSessionP2StarServerMax*/
  {DCM_SESSION_DEFAULT      ,50u,    5000u}, 
  {DCM_SESSION_PROGRAMMING  ,50u,    5000u}, 
  {DCM_SESSION_EXTENDED     ,50u,    5000u}  
};

#if(DCM_SERVICE_27_ENABLED==STD_ON)
/*DcmDspSecurityDelayTime*/
const DcmDspSecurityRow gDcmDspSecurityRow[KIND_OF_SECURITY_LEVEL]=
{
  /*DcmDspSecurityDelayTime
      DcmDspSecurityDelayTimeOnBoot
         DcmDspSecurityKeySize
            DcmDspSecurityLevel
                            DcmDspSecurityNumAttDelay
                                  DcmDspSecuritySeedSize*/
  //{0u,0u,2u,DCM_SEC_LEV_L1, 0xFFu,2u},
  {0u,0u,2u,DCM_SEC_LEV_L1,  0xFFu,2u},
  {0u,0u,2u,DCM_SEC_LEV_L61, 0xFFu,2u}
  
};
#endif

/* For 0x22 */
#if(DCM_SERVICE_22_ENABLED==STD_ON)
const GLUINT16 DcmDspMaxDidToRead=1u;
#endif

/* 0x22 */
#if(DCM_SERVICE_22_ENABLED==STD_ON)
const  Dcm_22_ServiceInfoType gDcmDsdSubService_22[NUMBER_OF_READ_DID]=  
{
  /*DcmDspDidIdentifier
            DcmDspDidUsed
                DcmDspDataSize
                      DcmDspDataReadFnc
                                       DcmDspDidReadSecurityLevelRef
                                                        DcmDspDidReadSessionRef
                                                                                AddressingMode*/
  {0xF183u, 1u, 32u,   App_Read0xF183,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT|DCM_SESSION_EXTENDED), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED},
  {0xF187u, 1u, 13u,   App_Read0xF187,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT|DCM_SESSION_EXTENDED|DCM_SESSION_SUPPLIER), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED},//
  {0xF18Au, 1u, 3u,    App_Read0xF18A,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT|DCM_SESSION_EXTENDED), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED},//
  {0xF18Cu, 1u, 16u,   App_Read0xF18C,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT|DCM_SESSION_EXTENDED|DCM_SESSION_SUPPLIER), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED},//
  {0xF190u, 1u, 17u,   App_Read0xF190,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT|DCM_SESSION_EXTENDED), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED},//
  {0xF191u, 1u, 10u,   App_Read0xF191,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT|DCM_SESSION_EXTENDED|DCM_SESSION_SUPPLIER), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED},//
  {0xF194u, 1u, 10u,   App_Read0xF194,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT|DCM_SESSION_EXTENDED), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED},//
	
	
  {0xFD00u, 1u, 1u,    App_Read0xFD00,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT|DCM_SESSION_EXTENDED), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED},//
  {0xFD01u, 1u, 1u,    App_Read0xFD01,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT|DCM_SESSION_EXTENDED), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED},
  {0xFD02u, 1u, 1u,    App_Read0xFD02,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT|DCM_SESSION_EXTENDED), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED},
  {0xFD03u, 1u, 1u,    App_Read0xFD03,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT|DCM_SESSION_EXTENDED), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED}, 
	{0xFD04u, 1u, 1u,    App_Read0xFD04,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT|DCM_SESSION_EXTENDED), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED},
	
	{0x1001u, 1u, 16u,    App_Read0x1001,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_SUPPLIER), PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED},
  	
};
#endif


/* 0x2E */
#if(DCM_SERVICE_2E_ENABLED==STD_ON)
const Dcm_2E_ServiceInfoType gDcmDsdSubService_2E[NUMBER_OF_WRITE_DID]=   
{
	{0xF187u,1u,13u, App_Write0xF187, DCM_SEC_LEV_L61, DCM_SESSION_SUPPLIER, PHYSICAL_REQ_SUPPORTED},//
  {0xF18Cu,1u,16u, App_Write0xF18C, DCM_SEC_LEV_L61, DCM_SESSION_SUPPLIER, PHYSICAL_REQ_SUPPORTED},//
  {0xF190u,1u,17u, App_Write0xF190, DCM_SEC_LEV_L1,  DCM_SESSION_EXTENDED, PHYSICAL_REQ_SUPPORTED},//	
	{0xF191u,1u,10u, App_Write0xF191, DCM_SEC_LEV_L61, DCM_SESSION_SUPPLIER, PHYSICAL_REQ_SUPPORTED}//
};
#endif

/* 0x2F */
#if(DCM_SERVICE_2F_ENABLED==STD_ON)
const Dcm_2F_ServiceInfoType gDcmDsdSubService_2F[NUMBER_OF_CONTROL_DID]=
{  
  {
    0x4100u,  /*DcmDspDidIdentifier*/
    DCM_SEC_LEV_L1, /*DcmDspDidControlSecurityLevelRef*/
    DCM_SESSION_EXTENDED|DCM_SESSION_SUPPLIER,  /*DcmDspDidControlSessionRef*/
    PHYSICAL_REQ_SUPPORTED,  /*AddressingMode*/
    {0u,1u,1u},  /*RecordSizes*/
    App_ReturnControlToEcu_0x4100,  /*DcmDspDataReturnControlToEcuFnc*/
    DCM_NULL,   /*DcmDspDataResetToDefaultFnc*/
    DCM_NULL, /*DcmDspDataFreezeCurrentStateFnc*/
    App_GearLampCtrlSet_0x4100, /*DcmDspDataShortTermAdjustmentFnc*/
    DCM_NULL     /*OtherFnc*/
  }
};
#endif


/* 0x31 */                              
#if(DCM_SERVICE_31_ENABLED==STD_ON)
const DcmDspRoutine DcmDspRoutineIdentifierTable_31[NUMBER_OF_RID]=         
{
  {
    0x0203u,    /*DcmDspRoutineIdentifier*/  
    1u,         /*DcmDspRoutineFixedLength*/
    AppRoutinControlStart0x0203, /*DcmDspStartRoutineFnc*/
    DCM_NULL,                    /*DcmDspStopRoutineFnc*/
    DCM_NULL,                    /*DcmDspRequestResultsRoutineFnc*/
    {{DCM_SEC_LEV_LOCK,(DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED),PHYSICAL_REQ_SUPPORTED}, {0u}, {0u}} /*DcmDspRoutineInfoRef*/
  } 
};

#endif


