/*
*
--------------------------------------------------------------------------------------------------
|   文件名：BSP_ADC.c
|   作  者：liyimin
|   日  期：2025-1-21
|   描  述：
|   备  注：
--------------------------------------------------------------------------------------------------
*
*/

/*************************************************************************************************
 *                                           include
 *************************************************************************************************/
#include "adc_drv.h"
#include "gpio_drv.h"
#include "os_adapter.h"
#include "BSP_ADC.h"
#include "common.h"
#include "stdio.h"
#include "dma_drv.h"

/*************************************************************************************************
 *                                           define
 *************************************************************************************************/
/*! @brief ADC high voltage reference(mv) */
#define ADC_VREFH 5000

/*! @brief ADC low voltage reference */
#define ADC_VREFL 0

/*************************************************************************************************
 *                                        static  variable
 *************************************************************************************************/

/*******Variables**************************************************************/
uint16_t adcMax; // 存放 adc 采样精度
uint32_t Actual_Voltage_KL30;
uint32_t Actual_Voltage_Pbtn;
uint32_t s_normalSampleData[NORMAL_SEQUENCE_LEN]; // DMA搬运目的数组

/*! @brief DMA transfer config */
dma_channel_config_t g_adcDmaConfig =
    {
        .channel = DMA_CHANNEL,                        /*!< Channel Id */
        .srcAddress = (uint32_t)(&ADC0->NDR[0]),       /*!< Memory address pointing to the source data */
        .destAddress = (uint32_t)&s_normalSampleData,  /*!< Memory address pointing to the destination data */
        .srcAddressIncrement = true,                   /*!< The source address is incremented after each transfer */
        .destAddressIncrement = true,                  /*!< The destination address is incremented after each transfer */
        .srcTransferWidth = DMA_TRANSFER_WIDTH_32BIT,  /*!< Source transfer width: 8/16/32 bits  */
        .destTransferWidth = DMA_TRANSFER_WIDTH_32BIT, /*!< Destination transfer width: 8/16/32 bits */
        .transferSize = NORMAL_SEQUENCE_LEN,           /*!< Transfer size: 0~4095 */
        .transferType = DMA_TRANSFER_PERIPH2MEM,       /*!< Transfer type: M->M?M->P?P->M?P->P */
        .srcPeriphRequest = DMA_REQ_ADC0,              /*!< Source peripheral request id */
        .destPeriphRequest = DMA_REQ_DISABLE,          /*!< Destination peripheral request id */
        .circularModel = true,                         /*!< Whether to enable cyclic mode */
        .completeIntEnable = true,                     /*!< Whether to enable transmission completion interrupt */
        .errorIntEnable = true,                        /*!< Whether to enable transmission error interrupt */
        .callback = NULL,                              /*!< DMA callback function */
        .callbackParam = NULL,                         /*!< DMA callback function parameters */
};

adc_normal_ch_config_t g_normalChannelConfig[NORMAL_SEQUENCE_LEN] =
    {
        {
            .channel = AD_KL30,                 /*!< ADC input channel */
            .sampleTime = ADC_SAMPLE_10_CYCLES, /*!< ADC sample time */
            .neocIntEn = false,                 /*!< ADC end of normal channel conversion interrupt enable */
            .awdIntEn = false,                  /*!< ADC channel analog watchdog interrupt enable */
            .awdTrigEn = false,                 /*!< ADC channel analog watchdog trigger icm enable */
            .awdEn = false,                     /*!< ADC channel analog watchdog enable */
            .awdSel = ADC_ANALOG_WATCHDOG0,     /*!< ADC channel analog watchdog select */
        },
        {
            .channel = P_Button,                /*!< ADC input channel */
            .sampleTime = ADC_SAMPLE_10_CYCLES, /*!< ADC sample time */
            .neocIntEn = false,                 /*!< ADC end of normal channel conversion interrupt enable */
            .awdIntEn = false,                  /*!< ADC channel analog watchdog interrupt enable */
            .awdTrigEn = false,                 /*!< ADC channel analog watchdog trigger icm enable */
            .awdEn = false,                     /*!< ADC channel analog watchdog enable */
            .awdSel = ADC_ANALOG_WATCHDOG0,     /*!< ADC channel analog watchdog select */
        }};

/*! @brief ADC normal sequence config */
adc_normal_sequence_config_t g_normalSequenceConfig =
    {
        .triggerType = ADC_SOFTWARE_TRIGGER,     /*!< ADC conversion trigger type */
        .mode = ADC_SCAN_MODE,                   /*!< ADC normal channel sequence work mode */
        .neosIntEn = false,                      /*!< ADC end of normal channel sequence conversion interrupt enable */
        .sequenceLen = NORMAL_SEQUENCE_LEN - 1U, /*!< ADC normal channel sequence length,
                                                      0 indicates that the actual sequence length is 1 */
        .chConfig = g_normalChannelConfig,       /*!< ADC normal channel config */
};

/*! @brief ADC conversion config */
adc_conversion_config_t g_conversionConfig =
    {
        .adcEn = true,                            /*!< Enable/Disable ADC */
        .intEn = false,                           /*!< Enable/Disable ADC interrupt */
        .resolution = ADC_RESOLUTION_12BIT,       /*!< Sample resolution */
        .averageTimes = ADC_AVERAGE_4,            /*!< Average times */
        .averageEn = false,                       /*!< Enable/disable average */
        .dmaMode = ADC_NORMAL_CHANNEL_DMA_ENABLE, /*!< ADC dma work mode */
        .vrefpSel = ADC_VDDA,                     /*!< ADC positive reference voltage select */
#if (CONFIG_ADC_SUPPORT_VREFL == 1U)
        .vrefnSel = ADC_GND, /*!< ADC negative reference voltage select */
#endif
        .normalSequence = &g_normalSequenceConfig, /*!< Normal channel sequence config */
        .srcClk = ADC_CLK_SRC_PERI1,               /*!< Source clock select */
        .callback = NULL,                          /*!< Interrupt callback pointer */
};

/*************************************************************************************************
 *                                        function
 *************************************************************************************************/
// ADC初始化
void BSP_ADC_Init(uint32_t instance)
{

  // KL30_EN 引脚
  GPIO_SetPinFunc(AD_KL30_EN_PIN, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(AD_KL30_EN_PIN, GPIO_PIN_MODE_OUTPUT);
  GPIO_SetPinSlewRate(AD_KL30_EN_PIN, GPIO_PIN_SLEW_RATE_SLOW);
  GPIO_SetPinDriveStrength(AD_KL30_EN_PIN, GPIO_PIN_DRV_5MA);
  GPIO_WritePin(AD_KL30_EN_PIN, GPIO_PIN_LEVEL_HIGH);

  /* Configure ADC pins */
  GPIO_SetPinFunc(AD_KL30_PIN);
  GPIO_SetPinFunc(P_Button_PIN);

  // 获取ADC转换比例
  if (g_conversionConfig.resolution == ADC_RESOLUTION_8BIT)
  {
    adcMax = (1U << 8U) - 1;
  }
  else if (g_conversionConfig.resolution == ADC_RESOLUTION_10BIT)
  {
    adcMax = (1U << 10U) - 1;
  }
  else
  {
    adcMax = (1U << 12U) - 1;
  }

  /* Configure adc conversion sequence */
  ADC_Init(0U, &g_conversionConfig);
  DMA_ChannelInit(&g_adcDmaConfig);
  DMA_StartChannel(DMA_CHANNEL);
}

// 获取ADC采样值
void BSP_Get_ADC_Val(void)
{
  Actual_Voltage_KL30 = (s_normalSampleData[0] * (ADC_VREFH - ADC_VREFL) / adcMax);
  Actual_Voltage_Pbtn = (s_normalSampleData[1] * (ADC_VREFH - ADC_VREFL) / adcMax);
  //APP.Value.KL30_Val = ((Actual_Voltage_KL30 * 29265U) / 5000U) + 350; // 350为电压补偿 29265为电阻分压系数 5000为参考电压5000mV
  APP.Value.KL30_Val = (uint16_t)(((Actual_Voltage_KL30 * 5853) / 1000U) + 350); // 分数简化
  APP.Value.Pbutton_Val = (uint16_t)(Actual_Voltage_Pbtn);
}

uint16_t BSP_Get_kl30_voltage(void)
{
  return APP.Value.KL30_Val;
}
