#ifndef _BSP_ADC_H_
#define _BSP_ADC_H_

/*******Includes***************************************************************/
#include "adc_drv.h"
#include "dma_drv.h"

/*******Definitions************************************************************/
/*! @brief DMA channel number */
#define DMA_CHANNEL            0U
#define ADC_INSTANCE           0U                                  // ADC号

#define AD_KL30_EN_PIN         GPIOA, 1U

/*! @brief ADC pinmux define */
#define AD_KL30_PIN         GPIOC, 2U, GPIO_PIN_MUX_DISABLED
#define P_Button_PIN        GPIOC, 1U, GPIO_PIN_MUX_DISABLED

#define NORMAL_SEQUENCE_LEN    2U                                  // ADC正常序列长度


/*! @brief ADC channel define */
#define AD_KL30          ADC_EXTERNAL_CHANNEL2
#define P_Button         ADC_EXTERNAL_CHANNEL15

/*******Variables**************************************************************/
/*! @brief DMA transfer configuration */
extern dma_channel_config_t g_adcDmaConfig;


extern void BSP_ADC_Init(uint32_t instance);
extern void BSP_Get_ADC_Val(void);
extern uint16_t BSP_Get_kl30_voltage(void);


#endif //_BSP_ADC_H_

