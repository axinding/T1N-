/*
************************************************************************************************
*   File Name       :Can_Cfg.h
************************************************************************************************
*   Description     : 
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

#ifndef CAN_CFG_H

#define CAN_CFG_H

#define INTERRUPT                          1
#define POLLING                            2

#define STANDARD_ID_ONLY                   1
#define EXTERNED_ID_ONLY                   2
#define MIXED_ID                           3


#define CAN_MAIN_FUNCTION_BUS_OFF_PERIOD   0

#define CAN_MAIN_FUNCTION_MODE_PERIOD      0

#define CAN_MAIN_FUNCTION_READ_PERIOD      0

#define CAN_MAIN_FUNCTION_WAKEUP_PERIOD    0

#define CAN_MAIN_FUNCTION_WRITE_PERIOD     0

#define CAN_TIMEOUT_DURATION               0

#define  CAN_USED_CONTROLLER_NUM           1

#define CAN0_BUSOFF_PROCESSING   INTERRUPT

#define CAN0_CONTROLLER_ACTIVATION   STD_ON

#define CAN0_RX_PROCESSING    INTERRUPT

#define CAN0_TX_PROCESSING    INTERRUPT

#define CAN0_WAKEUP_PROCESSING    INTERRUPT

#define CAN0_CLKSRC_BUSCLK   STD_OFF


#define CAN1_BUSOFF_PROCESSING   INTERRUPT

#define CAN1_CONTROLLER_ACTIVATION   STD_ON

#define CAN1_RX_PROCESSING    INTERRUPT

#define CAN1_TX_PROCESSING    INTERRUPT

#define CAN1_WAKEUP_PROCESSING    INTERRUPT

#define CAN1_CLKSRC_BUSCLK   STD_OFF  


#define CAN_PHY0_ACTIVATION          CAN0_CONTROLLER_ACTIVATION

#define CAN_PHY0_RX_PROCESSING       CAN0_RX_PROCESSING

#define CAN_PHY0_TX_PROCESSING       CAN0_TX_PROCESSING

#define CAN_PHY0_WAKEUP_PROCESSING   CAN0_WAKEUP_PROCESSING

#define CAN_PHY0_BUSOFF_PROCESSING   CAN0_BUSOFF_PROCESSING

#define CAN_PHY1_ACTIVATION          CAN1_CONTROLLER_ACTIVATION

#define CAN_PHY1_RX_PROCESSING       CAN1_RX_PROCESSING

#define CAN_PHY1_TX_PROCESSING       CAN1_TX_PROCESSING

#define CAN_PHY1_WAKEUP_PROCESSING   CAN1_WAKEUP_PROCESSING

#define CAN_PHY1_BUSOFF_PROCESSING   CAN1_BUSOFF_PROCESSING


#define CAN_PHY0_TO_LOGIC		       0

#define CAN_PHY1_TO_LOGIC		       1  


#define CAN_ID_TYPE_SUPPORT        MIXED_ID

#define CAN_USED_HOH_NUM		       16

#define CAN_USED_HRH_NUM		       4

#if CAN_ID_TYPE_SUPPORT ==STANDARD_ID_ONLY

   #define CAN_ENABLE_EXTERNED_ID  STD_OFF

#else

	 #define CAN_ENABLE_EXTERNED_ID  STD_ON

#endif

#endif

