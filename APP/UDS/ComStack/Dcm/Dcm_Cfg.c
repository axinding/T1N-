/*
************************************************************************************************
*   File Name       :Dcm_Cfg.c
************************************************************************************************
*   Description     :Pre-compile source file of the Diagnositc communcation manager. 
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

/* Supported all(18) UDS services */
//static 
const GLUINT8 gSidMap_1[72]=
{
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,//7
    
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,//15
 /* 0x10 0x11           0x14                */
    0x00,0x01,0xFF,0xFF,0x02,0xFF,0xFF,0xFF,//23
 /*      0x19                               */
    0xFF,0x03,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,//31
 /*           0x22                     0x27 */
    0xFF,0xFF,0x04,0xFF,0xFF,0xFF,0xFF,0x05,//39     
 /* 0x28                          0x2E 0x2f       */
    0x06,0xFF,0xFF,0xFF,0xFF,0xFF,0x07,0x08,//47
 /*                                       */
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,//55
 /*                               0x3E      */
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x09,0xFF,//63
 /*                          0x85             */
    0xFF,0xFF,0xFF,0xFF,0xFF,0x0A,0xFF,0xFF //71    
};
//static

const DcmDsdServiceTable gServiceTable_1[DCM_NUM_OF_SERVICE]=
{
  /* 0x10 */
  #if(DCM_SERVICE_10_ENABLED==STD_ON)
  { 
    /* DcmDsdSidTabId */
    1,        
    /*ServiceTable*/
    {DspInternal_Uds_DiagnosticSessionControl, UDS_SERVICE_WITH_SUB_FUNCTION,  DCM_SEC_LEV_LOCK,(DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED)}, 
    /* FirstSubService */
    0u,                      
    /* LastSubService */
    (NUM_OF_10_SUB_FUNCTION-1u), 
    /* AddressingMode */
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED 
  },
  #endif
    
  /* 0x11 */
  #if(DCM_SERVICE_11_ENABLED==STD_ON)
  { 
    1,
    {DspInternal_Uds_EcuReset,  UDS_SERVICE_WITH_SUB_FUNCTION,  DCM_SEC_LEV_LOCK, (DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED)},
    NUM_OF_10_SUB_FUNCTION,  
    (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION-1u),
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },
  #endif
    
  /* 0x14 */
  #if(DCM_SERVICE_14_ENABLED==STD_ON)
  { 
    1,
    {DspInternal_Uds_ClearDiagnosticInformation,  UDS_SERVICE_WITHOUT_SUB_FUNCTION,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED)},
    (DCM_NUM_OF_SUB_SERVICE-1u),
    (DCM_NUM_OF_SUB_SERVICE-1u),
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },
  #endif
    
  /* 0x19 */
  #if(DCM_SERVICE_19_ENABLED==STD_ON)
  { 
    1,
    {DspInternal_Uds_ReadDTCInformation,  UDS_SERVICE_WITH_SUB_FUNCTION,  DCM_SEC_LEV_LOCK,(DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED)}, 
    (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION),
    (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION+NUM_OF_19_SUB_FUNCTION-1u),
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },
  #endif
   
  /* 0x22 */
  #if(DCM_SERVICE_22_ENABLED==STD_ON)
  { 
    1,
    {DspInternal_Uds_ReadDataByIdentifier,  UDS_SERVICE_WITHOUT_SUB_FUNCTION,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED)},
    (DCM_NUM_OF_SUB_SERVICE-1u),
    (DCM_NUM_OF_SUB_SERVICE-1u),
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },
  #endif   
    
  /* 0x27 */
  #if(DCM_SERVICE_27_ENABLED==STD_ON)
  { 
    1,
    {DspInternal_Uds_SecurityAccess,  UDS_SERVICE_WITH_SUB_FUNCTION,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED)},
    (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION+NUM_OF_19_SUB_FUNCTION),
    (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION+NUM_OF_19_SUB_FUNCTION+NUM_OF_27_SUB_FUNCTION-1u),
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },
  #endif
    
  /* 0x28 */
  #if(DCM_SERVICE_28_ENABLED==STD_ON)
  { 
    1,
    {DspInternal_Uds_CommunicationControl,  UDS_SERVICE_WITH_SUB_FUNCTION,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED)},
    (NUM_OF_10_SUB_FUNCTION+ NUM_OF_11_SUB_FUNCTION+NUM_OF_19_SUB_FUNCTION+NUM_OF_27_SUB_FUNCTION),
    (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION+NUM_OF_19_SUB_FUNCTION+NUM_OF_27_SUB_FUNCTION+NUM_OF_28_SUB_FUNCTION-1u),
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },
  #endif
        
  /* 0x2E */
  #if(DCM_SERVICE_2E_ENABLED==STD_ON)
  { 
    1,
    {DspInternal_Uds_WriteDataByIdentifier,  UDS_SERVICE_WITHOUT_SUB_FUNCTION,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED | DCM_SESSION_SUPPLIER)},
    (DCM_NUM_OF_SUB_SERVICE-1u),
    (DCM_NUM_OF_SUB_SERVICE-1u),
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },
  #endif
    
  /* 0x2F */
  #if(DCM_SERVICE_2F_ENABLED==STD_ON)
  { 
    1,
    {DspInternal_Uds_InputOutputControlByIdentifier,  UDS_SERVICE_WITHOUT_SUB_FUNCTION,DCM_SEC_LEV_LOCK,(DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED)},
    (DCM_NUM_OF_SUB_SERVICE-1),
    (DCM_NUM_OF_SUB_SERVICE-1u),
    PHYSICAL_REQ_SUPPORTED
  },               
  #endif
    
  /* 0x31 */
  #if(DCM_SERVICE_31_ENABLED==STD_ON)
  { 
    1,
    {DspInternal_Uds_RoutineControl,  UDS_SERVICE_WITH_SUB_FUNCTION,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED)},
    (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION+NUM_OF_19_SUB_FUNCTION+NUM_OF_27_SUB_FUNCTION+NUM_OF_28_SUB_FUNCTION),\
    (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION+NUM_OF_19_SUB_FUNCTION+NUM_OF_27_SUB_FUNCTION+NUM_OF_28_SUB_FUNCTION+NUM_OF_31_SUB_FUNCTION-1u),
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },               
  #endif    
    
  /* 0x3E */
  #if(DCM_SERVICE_3E_ENABLED==STD_ON)
  { 
    1,
    {DspInternal_Uds_TesterPresent,  UDS_SERVICE_WITH_SUB_FUNCTION,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED | DCM_SESSION_SUPPLIER)},
    (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION+NUM_OF_19_SUB_FUNCTION+NUM_OF_27_SUB_FUNCTION+NUM_OF_28_SUB_FUNCTION+NUM_OF_31_SUB_FUNCTION),
    (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION+NUM_OF_19_SUB_FUNCTION+NUM_OF_27_SUB_FUNCTION+NUM_OF_28_SUB_FUNCTION+NUM_OF_31_SUB_FUNCTION\
    +NUM_OF_3E_SUB_FUNCTION-1u),
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },
  #endif
    
  /* 0x85 */
  #if(DCM_SERVICE_85_ENABLED==STD_ON)
  { 
    1,
    {DspInternal_Uds_ControlDTCSetting,  UDS_SERVICE_WITH_SUB_FUNCTION,  DCM_SEC_LEV_LOCK,  (DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED)},\
    (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION+NUM_OF_19_SUB_FUNCTION+NUM_OF_27_SUB_FUNCTION+NUM_OF_28_SUB_FUNCTION+NUM_OF_31_SUB_FUNCTION\
    +NUM_OF_3E_SUB_FUNCTION),
    (NUM_OF_10_SUB_FUNCTION+NUM_OF_11_SUB_FUNCTION+NUM_OF_19_SUB_FUNCTION+NUM_OF_27_SUB_FUNCTION+NUM_OF_28_SUB_FUNCTION+NUM_OF_31_SUB_FUNCTION\
    +NUM_OF_3E_SUB_FUNCTION+NUM_OF_85_SUB_FUNCTION-1u),
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },
  #endif    
   
  /* 0xFF */ 
  { 
    1,
    {DCM_NULL,  UDS_SERVICE_WITHOUT_SUB_FUNCTION,  DCM_SEC_LEV_LOCK,  DEFAULT_AND_EXTENDED_SEESION_HANDLE},
    (DCM_NUM_OF_SUB_SERVICE-1u),
    (DCM_NUM_OF_SUB_SERVICE-1u),
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  } 
}; 

const GLUINT8* gCurrentSidMap=gSidMap_1;
const DcmDsdServiceTable* gCurrentDcmDsdServiceTable=gServiceTable_1;
const GLUINT32 gCurentDcmDsdServiceTableSize=DCM_NUM_OF_SERVICE;

const DcmDsdSubService gDcmDsdSubService[DCM_NUM_OF_SUB_SERVICE]=
{  
  #if(DCM_SERVICE_10_ENABLED==STD_ON)
  /* 00,0x10 01 */
  #if(DCM_SERVICE_10_DefaultSession==STD_ON)  
  {  
    App_DefaultSession,    
    App_DefaultSessionPost,    
    DCM_DEFAULT_SESSION,    
    SUB_FUNCTION_SUPPORTED,    
    DCM_SEC_LEV_LOCK,  
    (DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED | DCM_SESSION_SUPPLIER), 
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  }, 
  #endif
  
  /* 01,0x10 02 */
  #if(DCM_SERVICE_10_ProgramSession==STD_ON)
  {
    App_ProgramSession,                                    
    App_ProgramSessionPost,           
    DCM_PROGRAMMING_SESSION,               
    SUB_FUNCTION_SUPPORTED,    
    DCM_SEC_LEV_LOCK, 
    EXTENDED_SEESION_HANDLE,
    PHYSICAL_REQ_SUPPORTED
  },
  #endif
  
  /* 02,0x10 03 */
  #if(DCM_SERVICE_10_ExtendedSession==STD_ON)
  {
    App_ExtendedSession,                                   
    App_ExtendedSessionPost,          
    DCM_EXTENDED_DIAGNOSTIC_SESSION,       
    SUB_FUNCTION_SUPPORTED,    
    DCM_SEC_LEV_LOCK,
    DEFAULT_AND_EXTENDED_SEESION_HANDLE,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  }, 
  #endif 
  
  /* 03,0x10 60 */
  #if(DCM_SERVICE_10_ExtendedSession==STD_ON)
  {
    App_SupplierSession,                              
    App_SupplierSessionPost,        
    DCM_SUPPLIER_SESSION,       
    SUB_FUNCTION_SUPPORTED,    
    DCM_SEC_LEV_LOCK,
    DCM_SESSION_EXTENDED,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  }, 
  #endif   
  #endif
  
  #if(DCM_SERVICE_11_ENABLED==STD_ON)
  /* 04,0x11 01 */
  #if(DCM_SERVICE_11_HardReset==STD_ON)
  {
    App_HardReset,                                         
    App_HardResetPost,                
    HARD_RESET,                        
    SUB_FUNCTION_SUPPORTED,    
    DCM_SEC_LEV_LOCK,
    DEFAULT_AND_EXTENDED_SEESION_HANDLE,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  }, 
  #endif  
  
  /* 0x11 03 */
  #if(DCM_SERVICE_11_SoftReset==STD_ON)
  {
    App_SoftReset,                                         
    App_SoftResetPost,                
    SOFT_RESET,                        
    SUB_FUNCTION_SUPPORTED,    
    DCM_SEC_LEV_LOCK,
    EXTENDED_SEESION_HANDLE,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  }, 
  #endif 
  #endif
  
  #if(DCM_SERVICE_19_ENABLED==STD_ON)                                                                                                                
  /* 05,0x19 01 */
  #if(reportNumberOfDTCByStatusMask==STD_ON)
  {
    App_ReportNumberOfDTCByStatusMask,                     
    DCM_NULL,                         
    0x01,                                  
    SUB_FUNCTION_SUPPORTED,    
    DCM_SEC_LEV_LOCK,
    DEFAULT_AND_EXTENDED_SEESION_HANDLE,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  }, 
  #endif
  
  /* 06,0x19 02 */
  #if(reportDTCByStatusMask==STD_ON)
  {
    App_ReportDTCByStatusMask,                             
    DCM_NULL,                         
    0x02,                                  
    SUB_FUNCTION_SUPPORTED,    
    DCM_SEC_LEV_LOCK,
    DEFAULT_AND_EXTENDED_SEESION_HANDLE,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  }, 
  #endif  
  
  /* 07,0x19 04 */
  #if(reportDTCSnapshotRecordByDTCNumber==STD_ON)
  {
    App_ReportDTCSnapshortRecordByDTCNumber,               
    DCM_NULL,                         
    0x04,                                  
    SUB_FUNCTION_SUPPORTED,
    DCM_SEC_LEV_LOCK,
    DEFAULT_AND_EXTENDED_SEESION_HANDLE,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  }, 
  #endif 
  
  /* 08,0x19 0A */
  #if(reportSupportedDTC==STD_ON)
  {
    App_ReportSupportedDTC,                                
    DCM_NULL,                         
    0x0A,                                  
    SUB_FUNCTION_SUPPORTED,    
    DCM_SEC_LEV_LOCK,
    DEFAULT_AND_EXTENDED_SEESION_HANDLE,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  }, 
  #endif  
  #endif
  
  #if(DCM_SERVICE_27_ENABLED==STD_ON)                                                                                                                                                                             
  /* 9,0x27 03 */
  #if(DCM_SERVICE_27_GetSeed_L1==STD_ON)
  {
    App_GetSeed_L1,                                        
    DCM_NULL,                         
    REQUEST_SEED_L1,                       
    SUB_FUNCTION_SUPPORTED,
    DCM_SEC_LEV_LOCK,
    DCM_SESSION_EXTENDED,            
    PHYSICAL_REQ_SUPPORTED
  }, 
  #endif
  
  /* 10,0x27 04 */
  #if(DCM_SERVICE_27_CompareKey_L1==STD_ON)
  {
    App_CompareKey_L1,                                     
    DCM_NULL,                         
    SEND_KEY_L1,                           
    SUB_FUNCTION_SUPPORTED,
    DCM_SEC_LEV_LOCK,
    DCM_SESSION_EXTENDED,            
    PHYSICAL_REQ_SUPPORTED
  }, 
  #endif 
  
  /* 11,0x27 61 */
  #if(DCM_SERVICE_27_GetSeed_L2==STD_ON)
  {
    App_GetSeed_L61,                                        
    DCM_NULL,                         
    REQUEST_SEED_L2,                       
    SUB_FUNCTION_SUPPORTED,
    DCM_SEC_LEV_LOCK,
    DCM_SESSION_SUPPLIER,            
    PHYSICAL_REQ_SUPPORTED
  }, 
  #endif
  
  /* 12,0x27 62 */
  #if(DCM_SERVICE_27_CompareKey_L2==STD_ON)
  {
    App_CompareKey_L61,                                     
    DCM_NULL,                         
    SEND_KEY_L2,                           
    SUB_FUNCTION_SUPPORTED,
    DCM_SEC_LEV_LOCK,
    DCM_SESSION_SUPPLIER,            
    PHYSICAL_REQ_SUPPORTED
  }, 
  #endif    
  #endif
  
  #if(DCM_SERVICE_28_ENABLED==STD_ON)
  /* 13,0x28 00 */ 
  #if(DCM_SERVICE_28_EnableRxAndTx==STD_ON)
  {
    App_EnableRxAndTx,                                     
    DCM_NULL,                         
    ENABLE_RX_AND_TX,                      
    SUB_FUNCTION_SUPPORTED,
    DCM_SEC_LEV_LOCK,
    EXTENDED_SEESION_HANDLE,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  }, 
  #endif 
  
  /* 14,0x28 03 */
  #if(DCM_SERVICE_28_DisableRxAndTx==STD_ON)
  {
    App_DisableRxAndTx,                                    
    DCM_NULL,                         
    DISABLE_RX_AND_TX,                     
    SUB_FUNCTION_SUPPORTED,
    DCM_SEC_LEV_LOCK,
    EXTENDED_SEESION_HANDLE,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  }, 
  #endif
  #endif  
  
  #if(DCM_SERVICE_31_ENABLED==STD_ON)  
  #if(DCM_SERVICE_31_startRoutine==STD_ON)
  {
    DCM_NULL,                                              
    DCM_NULL,                         
    START_ROUTINE,                         
    SUB_FUNCTION_SUPPORTED,
    DCM_SEC_LEV_LOCK,
    EXTENDED_SEESION_HANDLE,
    PHYSICAL_REQ_SUPPORTED}, /* 40,0x31 01 */
  #endif  
  #endif
  
  /* 15,0x3E 00 */
  #if(DCM_SERVICE_3E_ENABLED==STD_ON)
  {
    DCM_NULL,                                              
    DCM_NULL,                         
    ZERO_SUB_FUNCTION,                     
    SUB_FUNCTION_SUPPORTED,    
    DCM_SEC_LEV_LOCK,
    (DCM_SESSION_DEFAULT | DCM_SESSION_EXTENDED | DCM_SESSION_SUPPLIER),
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },
  #endif
  
  #if(DCM_SERVICE_85_ENABLED==STD_ON)
  /* 16,0x85 01 */
  #if(DCM_SERVICE_85_DTCRecordOn==STD_ON)
  {
    App_DTCRecordOn,                                       
    DCM_NULL,                         
    DTC_RECORD_ON,                         
    SUB_FUNCTION_SUPPORTED,    
    DCM_SEC_LEV_LOCK,
    EXTENDED_SEESION_HANDLE,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },  
  #endif
  
  /* 17,0x85 02 */
  #if(DCM_SERVICE_85_DTCRecordOff==STD_ON)
  {
    App_DTCRecordOff,                                      
    DCM_NULL,                         
    DTC_RECORD_OFF,                        
    SUB_FUNCTION_SUPPORTED,    
    DCM_SEC_LEV_LOCK,
    EXTENDED_SEESION_HANDLE,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
  },  
  #endif
  #endif
  
   
  /* 18,0xFF */
  {
    DCM_NULL,                                              
    DCM_NULL,                         
    0,                                     
    SUB_FUNCTION_SUPPORTED,
    DCM_SEC_LEV_LOCK,
    DEFAULT_AND_EXTENDED_SEESION_HANDLE,
    PHYSICAL_AND_FUNCTIONAL_REQ_SUPPORTED
   }  
};

