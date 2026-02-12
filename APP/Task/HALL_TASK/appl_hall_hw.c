/*
************************************************************************************************
*   File Name       :appl_hall.c
************************************************************************************************
*   Description     :This is the .c file for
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
#include "DAL_Timer.h"
#include "DAL_mbb.h"
#include "appl_hall_hw.h"
#include "types.h"
#include "BSP_GPIO.h"
#include "gpio_reg_access.h"
#include "common.h"

/**********************************************************************************************************************
 * MACRO DEFINITION
 *********************************************************************************************************************/
#define APPL_HALL_HW_TASK_TIM (uint16_t)1 /* 250us *1 */

/**************************************************************************************************
 * STATIC VARIABLE
 **************************************************************************************************/

static uint8_t ApplHallHwErrSt = 1;

// static HallHwStateType    ApplHallHwSt;

static LeverPosType ApplLeverPos = {LEVER_X_POS_AUTO, LEVER_Y_POS_CENT}; /* The hall sensor pos after mbb */

HallHwStateType ApplHallHwSt;

/**************************************************************************************************
 * STATIC FUNCTION DECLARE
 **************************************************************************************************/
static void appl_read_hall_hw(void);
static void appl_clear_hall_hw(void);
static void appl_calc_lever_pos(void);

/***************************************************************************************************
 * Function Name:    appl_hall_hw_init
 *
 * Description:      This function init hall module.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void appl_hall_hw_init(void)
{
  APP.TaskTimer.Hall_Timer = APP.ecu.timer_Cnt;
}

/***************************************************************************************************
 * Function Name:    appl_hall_hw_task
 *
 * Description:      This function is the task for the hall module. Call Period is 250us.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void appl_hall_hw_task(void)
{
  if (DAL_Check_TimeOut(APP.TaskTimer.Hall_Timer, APP.ecu.timer_Cnt) >= APPL_HALL_HW_TASK_TIM) // 250us
  {
    APP.TaskTimer.Hall_Timer = APP.ecu.timer_Cnt;
    appl_clear_hall_hw();
    appl_read_hall_hw();
    appl_calc_lever_pos();
  }
  else
  {
  }
}

/***************************************************************************************************
 * Function Name:    appl_get_lever_state
 *
 * Description:      This function get the lever state.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     LeverPosType
 **************************************************************************************************/
LeverPosType appl_get_lever_state(void)
{
  return ApplLeverPos;
}

/***************************************************************************************************
 * Function Name:    appl_get_hall_state
 *
 * Description:      This function get the hall state for diag read did 0x1000.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     LeverPosType
 **************************************************************************************************/
uint8_t appl_get_hall_state(void)
{
  return ApplHallHwSt.allbit;
}

/***************************************************************************************************
 * Function Name:    appl_get_hall_err_state
 *
 * Description:      This function get the hall state for diag read did 0x1000.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     LeverPosType
 **************************************************************************************************/
uint8_t appl_get_hall_err_state(void)
{
  return ApplHallHwErrSt;
}

/***************************************************************************************************
 * Function Name:    appl_read_hall_hw
 *
 * Description:      This function read hall sensor state.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None.
 **************************************************************************************************/
static void appl_read_hall_hw(void)
{
  /* Automatic */
  if (ll_hall_auto_GetVal() == 0u)
  {
    ApplHallHwSt.aut = 1;
  }

  /* Manual  */
  if (ll_hall_man_GetVal() == 0u)
  {
    ApplHallHwSt.man = 1;
  }

  /* Up up */
  if (ll_hall_upup_GetVal() == 0u)
  {
    ApplHallHwSt.upup = 1;
  }

  /* Up */
  if (ll_hall_up_GetVal() == 0u)
  {
    ApplHallHwSt.up = 1;
  }

  /* Center */
  if (ll_hall_cent_GetVal() == 0u)
  {
    ApplHallHwSt.cent = 1;
  }

  /* Down */
  if (ll_hall_dn_GetVal() == 0u)
  {
    ApplHallHwSt.dn = 1;
  }

  /* Down Down */
  if (ll_hall_dndn_GetVal() == 0u)
  {
    ApplHallHwSt.dndn = 1;
  }

  ApplHallHwSt.allbit = ApplHallHwSt.dndn + ApplHallHwSt.dn * 2 + ApplHallHwSt.cent * 4 + ApplHallHwSt.up * 8 + ApplHallHwSt.upup * 16 + ApplHallHwSt.aut * 32 + ApplHallHwSt.man * 64;
}

/***************************************************************************************************
 * Function Name:    appl_clear_hall_hw
 *
 * Description:      This function clear hall sensor state.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None.
 **************************************************************************************************/
static void appl_clear_hall_hw(void)
{
  ApplHallHwSt.cent = 0;
  ApplHallHwSt.dn = 0;
  ApplHallHwSt.dndn = 0;
  ApplHallHwSt.man = 0;
  ApplHallHwSt.aut = 0;
  ApplHallHwSt.up = 0;
  ApplHallHwSt.upup = 0;

  ApplHallHwSt.allbit = 0;
}

/***************************************************************************************************
 * Function Name:    appl_calc_lever_pos
 *
 * Description:      This function calculate the lever position.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None.
 **************************************************************************************************/
static void appl_calc_lever_pos(void)
{
  uint8_t hallStateX;
  uint8_t hallStateY;

  // ApplHallHwErrSt = GL_E_NOT_OK ;
  ApplHallHwErrSt = mbb_validate_hall_state(ApplHallHwSt.allbit, &hallStateX, &hallStateY);

  if (0 == ApplHallHwErrSt)
  {
    switch (hallStateX)
    {
    case 0x1:
      ApplLeverPos.x = LEVER_X_POS_AUTO;
      break;
    case 0x2:
      ApplLeverPos.x = LEVER_X_POS_MAN;
      break;
    default:
      ApplLeverPos.x = LEVER_Y_POS_INVALID;
      break;
    }

    switch (hallStateY)
    {
    case 0x1:
      ApplLeverPos.y = LEVER_Y_POS_DNDN;
      break;
    case 0x2:
      ApplLeverPos.y = LEVER_Y_POS_DN;
      break;
    case 0x4:
      ApplLeverPos.y = LEVER_Y_POS_CENT;
      break;
    case 0x8:
      ApplLeverPos.y = LEVER_Y_POS_UP;
      break;
    case 0x10:
      ApplLeverPos.y = LEVER_Y_POS_UPUP;
      break;
    default:
      ApplLeverPos.y = LEVER_Y_POS_INVALID;

      break;
    }
  }
  else
  {
    ApplLeverPos.x = LEVER_Y_POS_INVALID;
    ApplLeverPos.y = LEVER_Y_POS_INVALID;
  }
}
