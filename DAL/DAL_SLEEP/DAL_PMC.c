

/*************************************************************************************************
 *                                           include
 *************************************************************************************************/
#include "DAL_PMC.h"
#include "DAL_PWM.h"
#include "DAL_Timer.h"
#include "DAL_ADC.h"
#include "DAL_eeprom.h"
#include "DAL_IWDG.h"
#include "gpio_drv.h"
#include "spwm_drv.h"
#include "pmc_drv.h"
#include "timer_drv.h"
#include "clock_drv.h"
#include "adc_drv.h"
#include "can_drv.h"
#include "wdg_drv.h"
#include "erm_drv.h"
#include "common.h"
#include "BSP_GPIO.h"
#include "BSP_Clock.h"
#include "BSP_CAN.h"
#include "BSP_ADC.h"
#include "BSP_GPIO.h"
#include "ipwm_reg_access.h"

/*************************************************************************************************
 *                                           define
 *************************************************************************************************/

/*************************************************************************************************
 *                                        static  variable
 *************************************************************************************************/

/*************************************************************************************************
 *                                           variable
 *************************************************************************************************/
uint8_t ApplSbcKl15 = 0;

/*************************************************************************************************
 *                                        static  function
 *************************************************************************************************/
static void appl_read_kl15(void);

/*************************************************************************************************
 *                                        function
 *************************************************************************************************/

// 读取KL15状态
void read_kl15_state(uint8_t *ptr)
{
  if (IGNITION_STS() == GPIO_PIN_LEVEL_LOW)
  {
    *ptr = 1;
  }
  else
  {
    *ptr = 0;
  }
}

static void appl_read_kl15(void)
{
  read_kl15_state(&ApplSbcKl15);
}

uint8_t appl_read_then_get_kl15(void)
{
  appl_read_kl15();
  return ApplSbcKl15;
}

/* 芯片休眠流程设置 */
void mcu_enter_low_power_mode(void)
{
  Sleep_GPIO_SET(); // 休眠前设置GPIO
  // 外设反初始化
  TIMER_Deinit(0);
  ADC_Deinit(0);
  DMA_Deinit();
  WDG_Deinit(0);
  IPWM_Deinit(0);
  SPWM_Deinit(0);
  CLOCK_GetCurrentConfig(&clockConfig); // 获取当前时钟设置 

  if (IGNITION_STS() == GPIO_PIN_LEVEL_HIGH)  //KL15 = OFF
  {
    PMC_EnterPowerMode(POWER_MODE_STOP); // 进入休眠模式
  }
  else
  {
    ;
  }

  /* 芯片唤醒后系统软复位 */
  NVIC_SystemReset();
}

// GPIOE 中断 上KL15电
void GPIOE_IRQHandler(void)
{
  /* Clear GPIOE interrupt Flag*/
  GPIO_ClearPortIntFlag(GPIOE);
}
