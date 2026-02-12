/*
*
--------------------------------------------------------------------------------------------------
|   文件名：BSP_PWM.c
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
#include "ipwm_drv.h"
#include "gpio_drv.h"
#include "BSP_PWM.h"
#include "common.h"
/*************************************************************************************************
 *                                           define
 *************************************************************************************************/

/*************************************************************************************************
 *                                        static  variable
 *************************************************************************************************/
static ipwm_dual_edge_capture_ch_config_t s_channelConfig = {
    .channel = IPWM_CH_2, /*!< Channel number */
    .counterConfig = {
        /*!< Counter config */
        .localClkPsc = 6 - 1U,   /*!< Local clock prescaler */
        .cntEn = true,           /*!< Enable/Disable counter */
        .initValue = 0U,         /*!< Initial counter value */
        .modValue = 0xffffU,     /*!< Maximum counter value */
        .overflowIntEn = true,   /*!< Enable/Disable CNTOF interrupt */
        .underflowIntEn = false, /*!< Enable/Disable CNTUF interrupt */
        .cntOverflowFreq = 0U,   /*!< CNTOF frequency */
    },
    .mode = IPWM_DUAL_EDGE_CAPTURE_CONTINOUS_MODE,    /*!< Channel work mode */
    .captureType = IPWM_POSITIVE_PLUSE_WIDTH_CAPTURE, /*!< Channel dual edge capture type */
    .chFilterValue = 0U,                              /*!< Channel filter value */
    .eventaRst = true,                                /*!< Enable/Disable channel event a cnt reset */
    .eventbRst = true,                                /*!< Enable/Disable channel event b cnt reset */
    .eventaIntEn = true,                              /*!< Enable/Disable channel event a interrupt */
    .eventaFreq = IPWM_CH_EVENT_RATIO_1,              /*!< CHFa Interrupt ratio */
    .eventbIntEn = true,                              /*!< Enable/Disable channel event b interrupt */
    .eventbFreq = IPWM_CH_EVENT_RATIO_1,              /*!< CHFb Interrupt ratio */
};

/*! @brief IPWM dual edge capture config structure */
ipwm_dual_edge_capture_config_t g_dualEdgeCaptureConfig = {
    .channelNum = 1U,                     /*!< Number of dual edge capture channels */
    .globalPscVal = 8 - 1U,               /*!< Global clk psc */
    .globalPscEn = true,                  /*!< Global clk psc enable */
    .channelConfig = &s_channelConfig,    /*!< Input capture channels configuration */
    .filterPsc = IPWM_INPUT_FILTER_PSC_1, /*!< Input filter psc */
    .hallEn = false,                      /*!< Enable/Disable hall mode */
    .intEn = true,                        /*!< Enable/Disable NVIC irq */
#if (CONFIG_IPWM_UNIFIED_IRQ_FEATURE == 1U)
    .callBack = NULL, /*!< Interrupt callback pointer */
#else
    .channelCallBack = NULL,  /*!< Channel interrupt callback pointer */
    .overflowCallBack = NULL, /*!< Overflow interrupt callback pointer */
#endif
};

/*************************************************************************************************
 *                                           variable
 *************************************************************************************************/

/*************************************************************************************************
 *                                        static  function
 *************************************************************************************************/
// PWM输入捕获中断回调函数
static void IPWM_InterruptCallback(uint32_t instance, void *param)
{
  static uint16_t s_cnvA = 0U;
  static uint16_t s_cnvB = 0U;
  static uint32_t s_cycleNum = 0U;
  static uint32_t s_calculateBegin = 0U;

  uint32_t clkPsc = 0U;
  ipwm_int_state_t *intStatus = (ipwm_int_state_t *)param;
  uint8_t captureChannel = (uint8_t)g_dualEdgeCaptureConfig.channelConfig->channel;

  if (intStatus->channelStatus)
  {
    if (intStatus->channelStatus & (0x1U << (captureChannel * 0x2U)))
    {
      s_cnvA = IPWM_GetCVa(instance, (ipwm_channel_t)captureChannel);
      /* cnvA of first two cycle avoid to be used to calculate */
      if (s_cycleNum++ > 2U)
      {
        s_calculateBegin = 1U;
      }
    }

    if (intStatus->channelStatus & (0x2U << (captureChannel * 0x2U)))
    {
      s_cnvB = IPWM_GetCVb(instance, (ipwm_channel_t)captureChannel);
      if (s_calculateBegin == 1U)
      {
        /* Calculate duty time, duty cycle and frequency */
        APP.Value.PWM_Duty_Cycle = DUTY_CYCLE_PERSENT((s_cnvB + 1U), (s_cnvA + 1U));
        clkPsc = (g_dualEdgeCaptureConfig.channelConfig->counterConfig.localClkPsc + 1U) * (g_dualEdgeCaptureConfig.globalPscVal + 1U);
        APP.Value.PWM_Wave_FreqHz = WAVE_FREQ_HZ((s_cnvB + s_cnvA + 2U), clkPsc);
      }
    }
  }
}

/*************************************************************************************************
 *                                        function
 *************************************************************************************************/
