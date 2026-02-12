/*
************************************************************************************************
*   File Name       :appl_linm.c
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
#include "DAL_PWM.h"
#include "BSP_GPIO.h"
#include "appl_can.h"
#include "appl_led.h"
#include "appl_hall_hw.h"

/**********************************************************************************************************************
 * MACRO DEFINITION
 *********************************************************************************************************************/
#define APPL_LED_TASK_TIM           (uint16_t)80 /* 80*250us = 20ms */

#define TIME_2S                     (uint16_t)100 /* 20*100us = 2000ms */
#define TIME_1S                     (uint16_t)50  /* 20*50us = 1000ms */
/**************************************************************************************************
* STATIC VARIABLE
**************************************************************************************************/
static uint8_t DiagIlluminationFlg = DIAG_IO_CTRL_ILLUMINATION_NORMAL_MODE;
static uint8_t DiagIlluminationdata = 0xFF;

/**************************************************************************************************
 * STATIC FUNCTION DECLARE
 **************************************************************************************************/
static void appl_led_calc_led_ind(void);
static void appl_led_calc_bkg(void);

/***************************************************************************************************
 * Function name: appl_led_init
 *
 * Brief description:
 *
 * Input parameter(s): None
 *
 * Output parameter(s): None.
 *
 * Return value:None
 **************************************************************************************************/
void appl_led_init(void)
{
  PWM_HW_Init();
  APP.TaskTimer.LED_Timer = APP.ecu.timer_Cnt;
}

/***************************************************************************************************
 * Function name: appl_led_task
 *
 * Brief description:
 *
 * Input parameter(s): None
 *
 * Output parameter(s): None.
 *
 * Return value:None
 **************************************************************************************************/
void appl_led_task(void)
{
  if (DAL_Check_TimeOut(APP.TaskTimer.LED_Timer, APP.ecu.timer_Cnt) >= APPL_LED_TASK_TIM) /* 20ms */
  {
    appl_led_calc_bkg();
    appl_led_calc_led_ind();
    APP.TaskTimer.LED_Timer = APP.ecu.timer_Cnt;
  }
}

/***************************************************************************************************
 * Function name: appl_linm_calc_led_ind
 *
 * Brief description:
 *
 * Input parameter(s): None
 *
 * Output parameter(s): None.
 *
 * Return value:None
 **************************************************************************************************/
static void appl_led_calc_led_ind(void)
{
  GLUINT8 tcu_gearPos = appl_can_get_tcu_pos_display();
  LeverPosType lever_pos = appl_get_lever_state();
  static GLUINT8 timer_inverse = 0;
  static GLUINT8 tcu_gearPos_pre = 0;

  if (timer_inverse < TIME_2S)
  {
    timer_inverse++;
  }
  else
  {
    timer_inverse = 0;
  }
  if (DiagIlluminationFlg == DIAG_IO_CTRL_ILLUMINATION_NORMAL_MODE)
  {
    switch (tcu_gearPos)
    {
    case CAN_TCU_POS_NO_DISPLAY:
    {
      KONB_P_LED_OFF;
      KONB_R_LED_OFF;
      KONB_N_LED_OFF;
      KONB_D_LED_OFF;
      KONB_M_LED_OFF;
      break;
    }
    case CAN_TCU_POS_DISPLAY_P:
    {
      KONB_P_LED_ON;
      KONB_R_LED_OFF;
      KONB_N_LED_OFF;
      KONB_D_LED_OFF;
      if ((lever_pos.x) == LEVER_X_POS_MAN)
      {
        KONB_M_LED_ON;
      }
      else
      {
        KONB_M_LED_OFF;
      }
      break;
    }
    case CAN_TCU_POS_DISPLAY_R:
    {
      KONB_P_LED_OFF;
      KONB_R_LED_ON;
      KONB_N_LED_OFF;
      KONB_D_LED_OFF;
      if ((lever_pos.x) == LEVER_X_POS_MAN)
      {
        KONB_M_LED_ON;
      }
      else
      {
        KONB_M_LED_OFF;
      }
      break;
    }
    case CAN_TCU_POS_DISPLAY_N:
    {
      KONB_P_LED_OFF;
      KONB_R_LED_OFF;
      KONB_N_LED_ON;
      KONB_D_LED_OFF;
      if ((lever_pos.x) == LEVER_X_POS_MAN)
      {
        KONB_M_LED_ON;
      }
      else
      {
        KONB_M_LED_OFF;
      }
      break;
    }
    case CAN_TCU_POS_DISPLAY_D:
    {
      KONB_P_LED_OFF;
      KONB_R_LED_OFF;
      KONB_N_LED_OFF;
      KONB_D_LED_ON;
      if ((lever_pos.x) == LEVER_X_POS_MAN)
      {
        KONB_M_LED_ON;
      }
      else
      {
        KONB_M_LED_OFF;
      }
      break;
    }
    case CAN_TCU_POS_DISPLAY_INVALID:
      if (tcu_gearPos != tcu_gearPos_pre)
      {
        timer_inverse = 0;
      }
      if (timer_inverse < TIME_1S) /**on all led*****/
      {
        KONB_P_LED_ON;
        KONB_R_LED_ON;
        KONB_N_LED_ON;
        KONB_D_LED_ON;
        KONB_M_LED_ON;
        break;
      }
      else
      {
        KONB_P_LED_OFF; /**off all led*****/
        KONB_R_LED_OFF;
        KONB_N_LED_OFF;
        KONB_D_LED_OFF;
        KONB_M_LED_OFF;
        break;
      }
    default:
      break;
    }
  }
  else /**IO control mode***/
  {
    switch (DiagIlluminationdata)
    {
    case 0x00: /*P****/
      KONB_P_LED_ON;
      KONB_R_LED_OFF;
      KONB_N_LED_OFF;
      KONB_D_LED_OFF;
      KONB_M_LED_OFF;
      break;
    case 0x01: /*R****/
      KONB_P_LED_OFF;
      KONB_R_LED_ON;
      KONB_N_LED_OFF;
      KONB_D_LED_OFF;
      KONB_M_LED_OFF;
      break;
    case 0x02: /*N****/
      KONB_P_LED_OFF;
      KONB_R_LED_OFF;
      KONB_N_LED_ON;
      KONB_D_LED_OFF;
      KONB_M_LED_OFF;
      break;
    case 0x03: /*D****/
      KONB_P_LED_OFF;
      KONB_R_LED_OFF;
      KONB_N_LED_OFF;
      KONB_D_LED_ON;
      KONB_M_LED_OFF;
      break;
    case 0x04: /*M****/
      KONB_P_LED_OFF;
      KONB_R_LED_OFF;
      KONB_N_LED_OFF;
      KONB_D_LED_OFF;
      KONB_M_LED_ON;
      break;
    case 0x05: /*M+****/
      KONB_P_LED_OFF;
      KONB_R_LED_OFF;
      KONB_N_LED_OFF;
      KONB_D_LED_OFF;
      KONB_M_LED_ON;
      break;
    case 0x06: /*M-****/
      KONB_P_LED_OFF;
      KONB_R_LED_OFF;
      KONB_N_LED_OFF;
      KONB_D_LED_OFF;
      KONB_M_LED_ON;
      break;
    case 0x07: /*ALL ON****/
      KONB_P_LED_ON;
      KONB_R_LED_ON;
      KONB_N_LED_ON;
      KONB_D_LED_ON;
      KONB_M_LED_ON;
      break;
    case 0x08: /*ALL OFF****/
      KONB_P_LED_OFF;
      KONB_R_LED_OFF;
      KONB_N_LED_OFF;
      KONB_D_LED_OFF;
      KONB_M_LED_OFF;
      break;
    default:
      break;
    }
  }

  tcu_gearPos_pre = tcu_gearPos;
}
/***************************************************************************************************
 * Function name: appl_led_calc_bkg
 *
 * Brief description:
 *
 * Input parameter(s): None
 *
 * Output parameter(s): None.
 *
 * Return value:None
 **************************************************************************************************/
static void appl_led_calc_bkg(void)
{
  if (CAN_BCM_PARK_TAIL_LIGHT_STS_ACTIVE == appl_can_get_ParkTailLightSts())
  {
    PWM_Knob_B_SetValue(KNOB_INDICATION_NORMAL); 
    PWM_LED_I_SetValue(PANEL_INDICATION_DARK);   // night mode
  }
  else
  {
    PWM_Knob_B_SetValue(KNOB_INDICATION_OFF); 
    PWM_LED_I_SetValue(PANEL_INDICATION_DAY); // day mode
  }
   PWM_LED_B_SetValue(PANEL_BACKGROUND_NORMAL); // background light keep same value
  
}

/***************************************************************************************************
 * Function name: appl_led_set_illumination_state
 *
 * Brief description:
 *
 * Input parameter(s): None
 *
 * Output parameter(s): None.
 *
 * Return value:None
 **************************************************************************************************/
void appl_led_set_illumination_state(uint8_t state)
{
  DiagIlluminationFlg = state;
}
/***************************************************************************************************
 * Function name: appl_led_set_illumination_data
 *
 * Brief description:
 *
 * Input parameter(s): None
 *
 * Output parameter(s): None.
 *
 * Return value:None
 **************************************************************************************************/
void appl_led_set_illumination_data(uint8_t data)
{
  DiagIlluminationdata = data;
}
