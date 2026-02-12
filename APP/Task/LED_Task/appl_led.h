/*
************************************************************************************************
*   File Name       :appl_led.h
************************************************************************************************
*   Description     :This is the .h file for 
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
#ifndef _APPL_LED_H_
#define _APPL_LED_H_

#ifdef __cplusplus
extern "C" {
#endif
/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
 #include "types.h"




#define	DIAG_IO_CTRL_ILLUMINATION_NORMAL_MODE           (0u)
#define	DIAG_IO_CTRL_ILLUMINATION_IO_MODE               (1u)


#define PANEL_INDICATION_DARK     8700-1U    //夜间模式 指示灯亮度 10000-8000=2000 20% 
#define PANEL_INDICATION_DAY      2667-1u  //白天模式 指示灯亮度   10000-2667=7333 73.33%  
#define PANEL_INDICATION_OFF      0U       //

#define PANEL_BACKGROUND_NORMAL   8867-1u  // 背景灯 亮度 10000-8667=1333 13.33% 
#define PANEL_BACKGR0OUND_OFF      0u

#define KNOB_INDICATION_NORMAL   933-1u     //水晶球头灯亮度 933/10000 = 9.33%
#define KNOB_INDICATION_OFF      0U

/**********************************************************************************************************************
 *  FUNCTION PROTOTYPES
 *********************************************************************************************************************/
extern void appl_led_init(void);

extern void appl_led_task(void);
extern void appl_led_set_illumination_state(uint8_t state);
extern void appl_led_set_illumination_data(uint8_t data);
#endif 

/*************<end>********************/
