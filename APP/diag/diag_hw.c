/*
************************************************************************************************
*   File Name       :diag_hw.c
************************************************************************************************
*   Description     :This is the .c file for diag_hw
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
#include "DAL_ADC.h"
#include "appl_hall_hw.h"
#include "appl_can.h"
#include "diag_data.h"
#include "diag.h"
#include "diag_hw.h"
#include "diag_can.h"
#include "common.h"

/**********************************************************************************************************************
 * MACRO DEFINITION
 *********************************************************************************************************************/
#define DIAG_HW_TASK_TIM (GLUINT16)400 /* 160*250us = 100ms */

/**************************************************************************************************
 * STATIC VARIABLE
 **************************************************************************************************/

/**************************************************************************************************
 * STATIC FUNCTION DECLARE
 **************************************************************************************************/
static void diag_hw_check_kl30(void);
static void diag_hw_check_hall(void);
static void diag_hw_check_park_btn(void);

/***************************************************************************************************
 * Function Name:    diag_hw_init
 *
 * Description:
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_hw_init(void)
{
  APP.TaskTimer.DiagHwTaskTimer = APP.ecu.timer_Cnt;
}

/***************************************************************************************************
 * Function Name:    diag_voltage_task
 *
 * Description:      This function check hardware related fault.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_hw_task(void)
{
  if (DAL_Check_TimeOut(APP.TaskTimer.DiagHwTaskTimer, APP.ecu.timer_Cnt) >= DIAG_HW_TASK_TIM)
  {
    APP.TaskTimer.DiagHwTaskTimer = APP.ecu.timer_Cnt;
    diag_hw_check_kl30();
    diag_hw_check_hall();
    diag_hw_check_park_btn();
  }
  else
  {
  }
}

/***************************************************************************************************
 * Function Name:    diag_voltage_task
 *
 * Description:      This function check kl30 voltage.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
static void diag_hw_check_kl30(void)
{
  static uint8_t kl30_state_old = DIAG_KL30_STATE_NORMAL;

  static uint8_t kl30_state_last_cnt = 0;

  uint8_t kl30_state = appl_adc_kl30_get_diag_state();

  if (kl30_state != kl30_state_old)
  {
    kl30_state_last_cnt = 0; // 10*100=1000ms
  }

  if (kl30_state_last_cnt < 11)
  {
    kl30_state_last_cnt++;
  }

  /* Low Voltage Fault detect and clear */
  if ((kl30_state == DIAG_KL30_STATE_LOW) && (kl30_state_last_cnt >= 11) && (GL_FALSE==appl_can_get_crank3s_state()))
  {
    diag_report_error(DIAG_DTC_SYS_VOLTAGE_LOW_IX);
  }
  else
  {
    diag_clear_error(DIAG_DTC_SYS_VOLTAGE_LOW_IX);
  }

  /* High Voltage Fault detect and clear */
  if ((kl30_state == DIAG_KL30_STATE_HIGH) && (kl30_state_last_cnt >= 11))
  {
    diag_report_error(DIAG_DTC_SYS_VOLTAGE_HIGH_IX);
  }
  else
  {
    diag_clear_error(DIAG_DTC_SYS_VOLTAGE_HIGH_IX);
  }

  kl30_state_old = kl30_state;
}

/***************************************************************************************************
 * Function Name:    diag_hw_check_hall
 *
 * Description:      This function check hall sensor.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
static void diag_hw_check_hall(void)
{
  if ((GL_E_NOT_OK == appl_get_hall_err_state()) && (GL_TRUE == appl_adc_kl30_get_norm_500ms()))
  {
    diag_report_error(DIAG_DTC_HALL_SENSOR_ERROR_IX);
  }
  else
  {
    diag_clear_error(DIAG_DTC_HALL_SENSOR_ERROR_IX);
  }
}

/***************************************************************************************************
 * Function Name:    diag_hw_check_park_btn
 *
 * Description:      This function check park button stuck.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
static void diag_hw_check_park_btn(void)
{
  /* Stuck Error */
  if ((ADC_BTN_STUCK == appl_adc_get_park_btn_st()) && (GL_TRUE == appl_adc_kl30_get_norm_500ms()))
  {
    diag_report_error(DIAG_DTC_PARK_BUTTON_STUCK_IX);
  }
  else
  {
    diag_clear_error(DIAG_DTC_PARK_BUTTON_STUCK_IX);
  }

  /*  P Button  Short to  GND or  Short to BAT */
  if (((ADC_BTN_SHORT_BAT_OR_OPEN == appl_adc_get_park_btn_st()) || (ADC_BTN_SHORT_GND == appl_adc_get_park_btn_st())) && (GL_TRUE == appl_adc_kl30_get_norm_500ms()))
  {
    diag_report_error(DIAG_DTC_PARK_BUTTON_OPEN_IX);
  }
  else
  {
    diag_clear_error(DIAG_DTC_PARK_BUTTON_OPEN_IX);
  }
}
