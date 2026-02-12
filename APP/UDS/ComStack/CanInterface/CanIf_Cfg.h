/*
************************************************************************************************
*   File Name       :CanIf_Cfg.h
************************************************************************************************
*   Description     :CAN Interface module configuration head File, Contain the pre-compile-time 
*                    configuration parameters.  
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
#ifndef _CANIF_CFG_H_
#define _CANIF_CFG_H_ 
       
#define CANIF_FILTER_TYPE_INDEX        0x02
#define CANIF_FILTER_TYPE_LINEAR       0x03

/**********************************************************************************************************************
*   CanIfPrivateCfg, This container contains the private configuration (parameters) of the CAN Interface. 
*********************************************************************************************************************/

/*Selects whether the DLC check is supported. True: Enabled False: Disabled*/
#define CANIF_PRIVATE_DLC_CHECK  STD_OFF

/*Selects the desired software filter mechanism for reception only.*/ 
#define CANIF_PRIVATE_SOFTWARE_FILTER_TYPE      CANIF_FILTER_TYPE_LINEAR

/**********************************************************************************************************************
*   CanIfPublicCfg, This container contains the public configuration (parameters) of the CAN Interface  
*********************************************************************************************************************/
/*Enables and disables the development error detection and notification mechanism.*/
#define CANIF_PUBLIC_DEV_ERROR_DETECT             STD_OFF

/*Enables and disables the buffering of transmit L-PDUs (rejected by the CanDrv) within the CAN Interface module.*/
#define CANIF_PUBLIC_TX_BUFFERING                 STD_OFF

/*Configuration parameter to enable/disable dummy API for upper layer modules which allows to request the cancellation of an I-PDU. */
#define CANIF_PUBLIC_CANCEL_TRANSMIT_SUPPORT      STD_OFF
                                                                                                       
/*Enables / Disables the API CanIf_ReadRxPduData() for reading received L-PDU data*/
#define CANIF_PUBLIC_READRXPDU_DATA_API           STD_OFF

/*Enables and disables the API for reading the receive indication status of any received L-PDU data.*/
#define CANIF_PUBLIC_READRXPDU_NOTIFY_STATUS_API  STD_OFF

/*Enables and disables the API for reading the notification status of transmit L-PDUs*/
#define CANIF_PUBLIC_READTXPDU_NOTIFY_STATUS_API  STD_OFF


/**********************************************************************************************************************
*   CanIfInitCfg  
*********************************************************************************************************************/
/*This container contains the init parameters of the CAN Interface. At least one (if only on CanIf with one possible Configuration), 
  but multiple (CanIf with different Configurations) instances of this container are possible.*/

#define CANIF_USED_CONTROLLER_NUM         1
//#define CANIF_USED_CONTROLLER_NUM         4

#define CANIF_UPPER_LAYER_HANDLE          STD_ON

#define CANIF_PDU_CHANNEL_MODE_CONTROL    STD_ON

#define CANIF_RX_PDU_RANGE_CANID          STD_ON

#define CANIF_HRH_RANGE_FILTER            STD_OFF 
 

/**********************************************************************************************************************
*   CanIfDispatchCfg  
*********************************************************************************************************************/
/*Callback functions provided by upper layer modules of the CanIf. The callback functions defined in this container are common to 
  all configured CAN Driver / CAN Transceiver Driver modules. */

 /*add for OSEK NM*/
#define CANIF_SUPPORT_OSEK_NM       STD_OFF

/*This parameter defines the upper layer (UL) module to which the notifications of all ControllerBusOff events from
 the CAN Driver modules have to be routed via <User_ControllerBusOff>. There is no possibility to configure 
 no upper layer (UL) module as the provider of <User_ControllerBusOff>.*/
#define CANIF_DISPATCH_USERCTRLBUSOFF_UL  CANIF_DISPATCH_USERCTRLBUSOFF_UL_CDD

#define CANIF_DISPATCH_USERCTRLBUSOFF_DEFINED_NAME    /*user define*/

#define CANIF_USERWAKEUP_DEFINED_FUN                  /*user define*/

#endif 
