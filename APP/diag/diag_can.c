/*
************************************************************************************************
*   File Name       :diag_can.c
************************************************************************************************
*   Description     :This is the .c file for diag_can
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
#include "appl_can.h"
#include "diag_can.h"
#include "diag.h"
#include "diag_data.h"
/**********************************************************************************************************************
 * MACRO DEFINITION 
 *********************************************************************************************************************/ 
#define   DIAG_CAN_TASK_TIM      (GLUINT16)40        /* 40*250us = 10ms */

/**************************************************************************************************
 * STATIC VARIABLE 
 **************************************************************************************************/ 
 static GLUINT16 DiagCanIsConditionEn = GL_FALSE;    /* Is diagnostic condition enable */
  
/**************************************************************************************************
 * STATIC FUNCTION DECLARE
 **************************************************************************************************/
static void diag_check_enable_condition(void);
static void diag_can_check_bus_off(void);
static void diag_can_check_tcu_rx_timeout(void);
static void diag_can_check_bcm2_rx_timeout(void);




/***************************************************************************************************
 * Function Name:    diag_can_init
 * 
 * Description:      
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
void diag_can_init(void)
{
  APP.TaskTimer.DiagCanTaskTimer = APP.ecu.timer_Cnt;
}

/***************************************************************************************************
 * Function Name:    diag_can_task
 * 
 * Description:      This function is check can related fault.
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
void diag_can_task(void)
{
  if(DAL_Check_TimeOut(APP.TaskTimer.DiagCanTaskTimer, APP.ecu.timer_Cnt) >= DIAG_CAN_TASK_TIM)  /* 10ms */
  { 
    APP.TaskTimer.DiagCanTaskTimer = APP.ecu.timer_Cnt; 
    diag_check_enable_condition();
    diag_can_check_bus_off();          
    diag_can_check_tcu_rx_timeout(); 
		diag_can_check_bcm2_rx_timeout();	
  } 
  else 
  {
   ;
  }
}

/***************************************************************************************************
 * Function Name:    diag_check_enable_condition
 * 
 * Description:      
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
static void diag_check_enable_condition(void)
{
	if((GL_TRUE==appl_adc_kl30_get_norm_500ms())&&(GL_TRUE==appl_get_kl15_3s())&&(0==appl_can_get_busoff_counter())
    &&(GL_TRUE==appl_can_get_com_state()))
  {
    appl_can_check_rx_timeout();  /* set timeout flag */ 
    DiagCanIsConditionEn = GL_TRUE;
  }
  else
  {    
    appl_can_clear_all_rx_timeout();/* clear timeout flag */
    DiagCanIsConditionEn = GL_FALSE;    
  }

}
GLUINT8 diag_get_DiagCondition(void)
{
	return DiagCanIsConditionEn;
}

/***************************************************************************************************
 * Function Name:    diag_can_check_bus_off
 * 
 * Description:      
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
static void diag_can_check_bus_off(void)
{	
  if((appl_can_get_busoff_counter()>=BUS_OFF_COUNT)&&(GL_TRUE==appl_adc_kl30_get_norm_500ms())&&(GL_TRUE==appl_get_kl15_3s()))
  {
    diag_report_error(DIAG_DTC_CAN_BUS_OFF_IX);	
  }
  else
  {
    diag_clear_error(DIAG_DTC_CAN_BUS_OFF_IX);	
  }

}

/***************************************************************************************************
 * Function Name:    diag_can_check_tcu_rx_timeout
 * 
 * Description:      
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
static void diag_can_check_tcu_rx_timeout(void)
{	  
  if((GL_TRUE==appl_can_get_tcu_rx_timeout_flg())&&(GL_TRUE==DiagCanIsConditionEn))
  {
    diag_report_error(DIAG_DTC_LOST_COMMUN_TCU_IX);
  }
  else 
  {
    diag_clear_error(DIAG_DTC_LOST_COMMUN_TCU_IX);
  } 
}
/***************************************************************************************************
 * Function Name:    diag_can_check_bcm2_rx_timeout
 * 
 * Description:      
 * Input parameter:  None.
 *  
 * Output parameter: None.
 *  
 * Return value:     None
 **************************************************************************************************/
static void diag_can_check_bcm2_rx_timeout(void)
{	  
  if((GL_TRUE==appl_can_get_bcm2_rx_timeout_flg())&&(GL_TRUE==DiagCanIsConditionEn))
  {
    diag_report_error(DIAG_DTC_LOST_COMMUN_BCM2_IX);
  }
  else 
  {
    diag_clear_error(DIAG_DTC_LOST_COMMUN_BCM2_IX);
  } 
}
