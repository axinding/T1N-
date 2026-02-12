#ifndef _BSP_GPIO_H_
#define _BSP_GPIO_H_


#include "common.h"
#include "gpio_drv.h"

#define CAN_STB       GPIOA, 7   //CAN STBÒý½Å 

#define HALL_AUTO			    GPIOD, 2
#define HALL_MAN				GPIOB, 13
#define HALL_DNDN				GPIOD, 16
#define HALL_DN					GPIOE, 9
#define HALL_CENT				GPIOB, 5
#define HALL_UP					GPIOB, 4
#define HALL_UPUP				GPIOB, 1


#define Hall_PWR_CTRL		    GPIOD, 0

#define IGNITON		            GPIOE, 5  //KL15



#define ll_hall_auto_GetVal()    (GPIO_ReadPin(HALL_AUTO))
#define ll_hall_man_GetVal()     (GPIO_ReadPin(HALL_MAN))
#define ll_hall_dndn_GetVal()    (GPIO_ReadPin(HALL_DNDN))
#define ll_hall_dn_GetVal()      (GPIO_ReadPin(HALL_DN))
#define ll_hall_cent_GetVal()    (GPIO_ReadPin(HALL_CENT))
#define ll_hall_up_GetVal()      (GPIO_ReadPin(HALL_UP))
#define ll_hall_upup_GetVal()    (GPIO_ReadPin(HALL_UPUP))

#define IGNITION_STS()           (GPIO_ReadPin(IGNITON))

/*************KNOB Park LED*************************************/
#define KNOB_P_LED_PIN				GPIOE, 8
#define KONB_P_LED_ON				do{GPIO_WritePin(KNOB_P_LED_PIN,GPIO_PIN_LEVEL_HIGH);}while(0)
#define KONB_P_LED_OFF				do{GPIO_WritePin(KNOB_P_LED_PIN,GPIO_PIN_LEVEL_LOW);}while(0)
/*************KNOB Reverse LED*************************************/
#define KNOB_R_LED_PIN				GPIOC, 15
#define KONB_R_LED_ON				do{GPIO_WritePin(KNOB_R_LED_PIN,GPIO_PIN_LEVEL_HIGH);}while(0)
#define KONB_R_LED_OFF				do{GPIO_WritePin(KNOB_R_LED_PIN,GPIO_PIN_LEVEL_LOW);}while(0)
/*************KNOB Netural LED*************************************/
#define KNOB_N_LED_PIN				GPIOC, 14
#define KONB_N_LED_ON				do{GPIO_WritePin(KNOB_N_LED_PIN,GPIO_PIN_LEVEL_HIGH);}while(0)
#define KONB_N_LED_OFF				do{GPIO_WritePin(KNOB_N_LED_PIN,GPIO_PIN_LEVEL_LOW);}while(0)
/*************KNOB Driver LED*************************************/
#define KNOB_D_LED_PIN				GPIOC, 9
#define KONB_D_LED_ON				do{GPIO_WritePin(KNOB_D_LED_PIN,GPIO_PIN_LEVEL_HIGH);}while(0)
#define KONB_D_LED_OFF				do{GPIO_WritePin(KNOB_D_LED_PIN,GPIO_PIN_LEVEL_LOW);}while(0)
/*************KNOB Manual LED*************************************/
#define KNOB_M_LED_PIN				GPIOC, 8
#define KONB_M_LED_ON				do{GPIO_WritePin(KNOB_M_LED_PIN,GPIO_PIN_LEVEL_HIGH);}while(0)
#define KONB_M_LED_OFF				do{GPIO_WritePin(KNOB_M_LED_PIN,GPIO_PIN_LEVEL_LOW);}while(0)



void BSP_GPIO_Init(void);
void Sleep_GPIO_SET(void);

#endif //_BSP_GPIO_H_


