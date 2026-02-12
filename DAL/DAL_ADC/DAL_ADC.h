#ifndef _DAL_ADC_H_
#define _DAL_ADC_H_

#include <stdint.h>

#define DIAG_KL30_LOW_VOLTAGE            (9000U)
#define DIAG_KL30_HIGH_VOLTAGE           (16000U)

#define DIAG_KL30_LOW_VOLTAGE_HYST       (9300U)
#define DIAG_KL30_HIGH_VOLTAGE_HYST      (15700U)

#define DIAG_KL30_LOW_VOLTAGE_LIMIT      (6000U)

#define DIAG_KL30_STATE_NORMAL          (0u)
#define DIAG_KL30_STATE_LOW             (1u)  
#define DIAG_KL30_STATE_HIGH            (2u)

/* Defines used to check button input 
  实测开路电压4.7-4.8V
  未激活时电压3.5vV
*/
#define ADC_BTN_SHORT_GND_VAL     (500u)  /* 0.5V */
#define ADC_BTN_SHORT_VCC_VAL     (4700u) /* 4.7V */
#define ADC_BTN_OPEN_VAL          (3000u) /* 3V */
#define ADC_BTN_ACTIVE_HI_VAL     (2600u) /* 2.6V */
#define ADC_BTN_ACTIVE_LO_VAL     (1000u) /* 1.0V */
#define ADC_BTN_INACTIVE_HI_VAL   (4500u) /* 4.5V */
#define ADC_BTN_INACTIVE_LO_VAL   (3100u) /* 3.1V */

#define ADC_BTN_STUCK_CNT         (6000u)   /* 6000*10ms=60s */

#define ADC_BTN_INACTIVE            (0)
#define ADC_BTN_ACTIVE              (1)
#define ADC_BTN_STUCK               (2)
#define ADC_BTN_SHORT_GND           (3)
#define ADC_BTN_SHORT_BAT_OR_OPEN   (4)  
#define ADC_BTN_INVALID             (5)




extern void appl_adc_init(void);
extern void DAL_ADC_Init(void);
extern uint8_t appl_adc_get_park_btn_st(void);
extern uint8_t  appl_adc_kl30_get_norm_500ms(void);
extern void appl_adc_task(void);
extern uint8_t appl_get_kl15_3s(void);
extern uint8_t appl_adc_kl30_get_diag_state(void);
extern uint16_t DAL_Get_KL30_Voltage(void);
#endif //_DAL_ADC_H_


