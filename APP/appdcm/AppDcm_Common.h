/*
************************************************************************************************
*   File Name       :AppDcm_Cbk.h
************************************************************************************************
*   Description     :Main header file of appplication diagnostic callback function.  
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

#ifndef _APP_DCM_CBK_H_
#define _APP_DCM_CBK_H_

/**************************************************************************************************
* Include files
**************************************************************************************************/
#include "Dcm.h"
#include "diag_data.h"

/**************************************************************************************************
* Macros
**************************************************************************************************/

extern GLBOOL ReProgramConditionFlag;

/**************************************************************************************************
* Application Callback Function Prototye
**************************************************************************************************/
/* 10 */
extern void App_DefaultSession(Dcm_MsgContextType* pMsgContext);
extern void App_ProgramSession(Dcm_MsgContextType* pMsgContext);
extern void App_ExtendedSession(Dcm_MsgContextType* pMsgContext);
extern void App_SupplierSession(Dcm_MsgContextType* pMsgContext);

extern void App_DefaultSessionPost(GL_ReturnType Result);
extern void App_ProgramSessionPost(GL_ReturnType Result);
extern void App_ExtendedSessionPost(GL_ReturnType Result);
extern void App_SupplierSessionPost(GL_ReturnType Result);

/* 11 */
extern void App_HardReset(Dcm_MsgContextType* pMsgContext);
extern void App_SoftReset(Dcm_MsgContextType* pMsgContext);

extern void App_HardResetPost(GL_ReturnType Result);
extern void App_SoftResetPost(GL_ReturnType Result);

/* 14 */
extern void App_ClearDiagnosticInformation(Dcm_MsgContextType* pMsgContext);

/* 19 */
extern void App_ReportNumberOfDTCByStatusMask(Dcm_MsgContextType* pMsgContext); //0x01
extern void App_ReportDTCByStatusMask(Dcm_MsgContextType* pMsgContext);         //0x02
extern void App_ReportDTCSnapshortRecordByDTCNumber(Dcm_MsgContextType* pMsgContext); //0x04
extern void App_ReportSupportedDTC(Dcm_MsgContextType* pMsgContext);   //0x0A

/* 22 */
extern void App_Read0xF183(Dcm_MsgContextType* pMsgContext);
extern void App_Read0xF187(Dcm_MsgContextType* pMsgContext);
extern void App_Read0xF18A(Dcm_MsgContextType* pMsgContext);
extern void App_Read0xF18C(Dcm_MsgContextType* pMsgContext);
extern void App_Read0xF190(Dcm_MsgContextType* pMsgContext);
extern void App_Read0xF191(Dcm_MsgContextType* pMsgContext);
extern void App_Read0xF194(Dcm_MsgContextType* pMsgContext);

extern void App_Read0xFD00(Dcm_MsgContextType* pMsgContext);
extern void App_Read0xFD01(Dcm_MsgContextType* pMsgContext);
extern void App_Read0xFD02(Dcm_MsgContextType* pMsgContext);
extern void App_Read0xFD03(Dcm_MsgContextType* pMsgContext);
extern void App_Read0xFD04(Dcm_MsgContextType* pMsgContext);

extern void App_Read0x1001(Dcm_MsgContextType* pMsgContext);



/* 27 */
extern void App_GetSeed_L1(Dcm_MsgContextType* pMsgContext);
extern void App_CompareKey_L1(Dcm_MsgContextType* pMsgContext);
extern void App_GetSeed_L61(Dcm_MsgContextType* pMsgContext);
extern void App_CompareKey_L61(Dcm_MsgContextType* pMsgContext);

/* 28 */
extern void App_EnableRxAndTx(Dcm_MsgContextType* pMsgContext);
extern void App_DisableRxAndTx(Dcm_MsgContextType* pMsgContext);

/* 2E */
extern void App_Write0xF187(Dcm_MsgContextType* pMsgContext);
extern void App_Write0xF18C(Dcm_MsgContextType* pMsgContext);
extern void App_Write0xF190(Dcm_MsgContextType* pMsgContext);
extern void App_Write0xF191(Dcm_MsgContextType* pMsgContext);
extern void App_WriteDidDone(void);

/* 2F */
#if(DCM_SERVICE_2F_ENABLED==STD_ON)
extern void App_ReturnControlToEcu_0x4100(Dcm_MsgContextType* pMsgContext); 
extern void App_GearLampCtrlSet_0x4100(Dcm_MsgContextType* pMsgContext);
#endif

/* 31 */
#if(DCM_SERVICE_31_ENABLED==STD_ON)
extern void AppRoutinControlStart0x0203(Dcm_MsgContextType* pMsgContext);
#endif 
 
/* 85 */
extern void App_DTCRecordOn(Dcm_MsgContextType* pMsgContext);
extern void App_DTCRecordOff(Dcm_MsgContextType* pMsgContext);

#endif  /* _APP_DCM_CBK_H_ */
