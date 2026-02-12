

/*************<start>******************/
#ifndef _APPL_HALL_HW_H_
#define _APPL_HALL_HW_H_

#ifdef __cplusplus
extern "C" {
#endif

/*
************************************************************************************************
*   File Name       :sbc.h
************************************************************************************************
*   Description     :This is the .h file for sbc.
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


/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
#include "stdint.h"
/**********************************************************************************************************************
 *  FUNCTION PROTOTYPES
 *********************************************************************************************************************/
#define  LEVER_Y_POS_INVALID   0 
#define  LEVER_Y_POS_DNDN      1 
#define  LEVER_Y_POS_DN        2
#define  LEVER_Y_POS_CENT      4
#define  LEVER_Y_POS_UP        8
#define  LEVER_Y_POS_UPUP      16

#define  LEVER_X_POS_INVALID   0
#define  LEVER_X_POS_AUTO      1
#define  LEVER_X_POS_MAN       2


typedef struct                                          
{    
  uint8_t dndn;
  uint8_t dn;
  uint8_t cent;
  uint8_t up;
  uint8_t upup;
  uint8_t aut;
  uint8_t man;
  uint8_t allbit;
  
} HallHwStateType;


typedef struct                                          
{    
  uint8_t x;
  uint8_t y;       
} LeverPosType;



extern HallHwStateType    ApplHallHwSt; 

/**********************************************************************************************************************
 *  FUNCTION PROTOTYPES
 *********************************************************************************************************************/
extern void appl_hall_hw_init(void);
extern void appl_hall_hw_task(void); 

extern LeverPosType appl_get_lever_state(void);
extern uint8_t appl_get_hall_state(void);
extern uint8_t appl_get_hall_err_state(void);



#endif 

/*************<end>********************/
