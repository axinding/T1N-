/*
************************************************************************************************
*   File Name       :CanIf_Cbk.h
************************************************************************************************
*   Description     :CAN Interface module call back head File. The header file CanIf_Cbk.h contains 
*                    the declaration of callback functions which is called by the Can module  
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

#ifndef _CANIF_CBK_H_
#define _CANIF_CBK_H_
/**********************************************************************************************************************
*  include
*********************************************************************************************************************/

#include "CanIf_Type.h"

/**********************************************************************************************************************
*  Call back Function Prototype
*********************************************************************************************************************/

extern void CanIf_TxConfirmation(PduIdType CanTxPduId);
extern void CanIf_RxIndication(Can_HwHandleType Hrh, Can_IdType CanId, GLUINT8 CanDlc,const GLUINT8* CanSduPtr);

extern void CanIf_ControllerBusOff(GLUINT8 Controller) ;    

extern void CanIf_ClearBusOff(GLUINT8 Controller);
                            
extern void CanIf_ControllerWakeUp(GLUINT8 Controller) ;

extern void CanIf_ControllerModeIndication(GLUINT8 Controller, CanIf_ControllerModeType ControllerMode) ;                          


#endif

