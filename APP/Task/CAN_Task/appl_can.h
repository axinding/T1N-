/*
************************************************************************************************
*   File Name       :appl_can.h
************************************************************************************************
*   Description     :This is the .h file for appl_can
*
************************************************************************************************ 
*   Revision History:
* 
*   Version       Date         Initials     CR#           Descriptions
*   ---------   -----------  ------------  ----------  ---------------
*   1.0                                      N/A         Original
*   
*
************************************************************************************************
*/

#ifndef _APPL_CAN_H_
#define _APPL_CAN_H_

#include "CanIf_Type.h"

/* The Value Table of Tx signal EGSM_LeverPosition 0x  */
#define  CAN_EGSM_GEAR_SHIFT_ZERO_Z                           0x0
#define  CAN_EGSM_GEAR_SHIFT_ONE_Z_Manual_Position            0x1
#define  CAN_EGSM_GEAR_SHIFT_TWO_Forward_Twice_X2             0x2 
#define  CAN_EGSM_GEAR_SHIFT_THREE_Forward_Once_X1            0x3 
#define  CAN_EGSM_GEAR_SHIFT_FOUR_Backwards_Once_Y1           0x4 
#define  CAN_EGSM_GEAR_SHIFT_FIVE_Backwards_Twice_Y2          0x5 
#define  CAN_EGSM_GEAR_SHIFT_Manual_Shift_Up                  0x6 
#define  CAN_EGSM_GEAR_SHIFT_Manual_Shift_Down                0x7 
#define  CAN_EGSM_GEAR_SHIFT_Initialized_INIT                 0x8 
#define  CAN_EGSM_GEAR_SHIFT_RESERVED                         0xF



#define  CAN_EGSM_BUTTON_STS_NOT_PRESSED          0x0 
#define  CAN_EGSM_BUTTON_STS_PRESSED              0x1
#define  CAN_EGSM_BUTTON_STS_FAULT                0x2
#define  CAN_EGSM_BUTTON_STS_RESERVED             0x3

#define  CAN_EGSM_SHIFT_FAULT_SENSOR_BOTH_OK      0x0 
#define  CAN_EGSM_SHIFT_FAULT_SENSOR1_FAULT       0x1 
#define  CAN_EGSM_SHIFT_FAULT_SENSOR2_FAULT       0x2 
#define  CAN_EGSM_SHIFT_FAULT_SENSOR_BOTH_FAULT   0x3 
#define  CAN_EGSM_SHIFT_FAULT_INVALID             0x7 

/* The Value Table of Rx ABS_VehicleSpeedVSOSigValidData signal ABS1  0x2E9 */
#define  CAN_ABS_VEHSPD_VALID               0x0
#define  CAN_ABS_VEHSPD_NOT_VALID           0x1

/* The Value Table of Rx ApplCanBCM1KeysStsRaw signal BCM1 */
#define  CAN_BCM_KEY_STS_OFF                             0x0
#define  CAN_BCM_KEY_STS_ACC                             0x1
#define  CAN_BCM_KEY_STS_ON                              0x2
#define  CAN_BCM_KEY_STS_CRANK_ON                        0x3

#define  CAN_BCM_PARK_TAIL_LIGHT_STS_OFF                 0x0
#define  CAN_BCM_PARK_TAIL_LIGHT_STS_ACTIVE              0x1

/* The Value Table of Rx GBC_gearboxActuator signal TCU2  0x300 */
#define  CAN_TCU_POS_NO_DISPLAY                           0x0
#define  CAN_TCU_POS_DISPLAY_P                            0x1
#define  CAN_TCU_POS_DISPLAY_R                            0x2
#define  CAN_TCU_POS_DISPLAY_N                            0x3
#define  CAN_TCU_POS_DISPLAY_D                            0x4
#define  CAN_TCU_POS_DISPLAY_M                            0x5
#define  CAN_TCU_POS_DISPLAY_FAILURE_MODE                 0x6
#define  CAN_TCU_POS_DISPLAY_INVALID                      0x7


/***BUS off related constant varible****/
#define BUS_OFF_COUNT   5u

/******0x1B2********/
typedef struct CanGsm1MsgTypeTag
{
	GLUINT8 chkSum : 8;  
	
	GLUINT8 unused0 : 4;
	GLUINT8 msgCnt : 4;
	
  GLUINT8 gearLeverPosSt : 4;
  GLUINT8 shifterPosInv : 4;
	
	GLUINT8 parkbtnSt : 2;
	GLUINT8 shiftfault:3;
	GLUINT8 warninginfor : 1;	
	GLUINT8 unused1 : 2;
	
} CanGsm1MsgType;



typedef union CanGsm1MsgBufTag
{
  GLUINT16 _w[2];
  GLUINT8 _c[4];
  CanGsm1MsgType status;
} CanGsm1MsgBuf;

/**********************************************************************************************************************
*   Function Prototype 
*********************************************************************************************************************/
extern void appl_can_init(void);
extern void appl_can_task(void);

extern void appl_can_set_com_state(GLBOOL state);
extern GLBOOL appl_can_get_com_state(void);
extern GLUINT8 appl_can_get_shift_lever_pos(void);

extern GLUINT8 appl_can_get_tcu_pos_display(void);
extern GLUINT8 appl_can_get_key_sts(void);
extern GLUINT8 appl_can_get_ParkTailLightSts(void);
extern GLUINT32 appl_can_get_bcm_total_odo(void);
extern GLUINT8 appl_can_get_crank3s_state(void);

extern GLUINT8 appl_can_get_tcu_rx_timeout_flg(void);
extern GLUINT8 appl_can_get_bcm1_rx_timeout_flg(void);
extern GLUINT8 appl_can_get_bcm2_rx_timeout_flg(void);
extern GLUINT8 appl_can_get_busoff_counter(void);
extern void appl_can_check_rx_timeout(void);

extern void appl_can_clear_tcug_rx_timeout(void);
extern void appl_can_clear_bcm1_rx_timeout(void);
extern void appl_can_clear_bcm2_rx_timeout(void);
extern void appl_can_clear_all_rx_timeout(void);

/* Message Tx Confirmation Callback */
extern void CanApp_TxConfirmationGSM1(PduIdType CanIfTxPduId);

/* Message Rx Indication Callback*/
extern void CanApp_RxIndicationTCUG(PduIdType AppRxPduId, const PduInfoType* pAppRxPduPtr);
extern void CanApp_RxIndicationBCM1(PduIdType AppRxPduId, const PduInfoType* pAppRxPduPtr);
extern void CanApp_RxIndicationICM1(PduIdType AppRxPduId, const PduInfoType* pAppRxPduPtr);


#endif /* _APPL_CAN_H_ */
