/*
*
--------------------------------------------------------------------------------------------------
|   文件名：BSP_GPIO.c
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
#include "gpio_drv.h"
#include "spwm_drv.h"
#include "pmc_drv.h"
#include "common.h"
#include "BSP_GPIO.h"
#include "BSP_ADC.h"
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

/*************************************************************************************************
 *                                        static  function
 *************************************************************************************************/

/*************************************************************************************************
 *                                        function
 *************************************************************************************************/
void BSP_GPIO_Init(void)
{
  // 使能CAN STB
  GPIO_SetPinFunc(CAN_STB, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(CAN_STB, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(CAN_STB, GPIO_PIN_LEVEL_LOW);
  // 初始化hall
  GPIO_SetPinFunc(HALL_AUTO, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(HALL_AUTO, GPIO_PIN_MODE_INPUT);
  GPIO_SetPinPull(HALL_AUTO, GPIO_PIN_PULL_UP);

  GPIO_SetPinFunc(HALL_MAN, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(HALL_MAN, GPIO_PIN_MODE_INPUT);
  GPIO_SetPinPull(HALL_MAN, GPIO_PIN_PULL_UP);

  GPIO_SetPinFunc(HALL_DNDN, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(HALL_DNDN, GPIO_PIN_MODE_INPUT);
  GPIO_SetPinPull(HALL_DNDN, GPIO_PIN_PULL_UP);

  GPIO_SetPinFunc(HALL_DN, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(HALL_DN, GPIO_PIN_MODE_INPUT);
  GPIO_SetPinPull(HALL_DN, GPIO_PIN_PULL_UP);

  GPIO_SetPinFunc(HALL_CENT, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(HALL_CENT, GPIO_PIN_MODE_INPUT);
  GPIO_SetPinPull(HALL_CENT, GPIO_PIN_PULL_UP);

  GPIO_SetPinFunc(HALL_UP, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(HALL_UP, GPIO_PIN_MODE_INPUT);
  GPIO_SetPinPull(HALL_UP, GPIO_PIN_PULL_UP);

  GPIO_SetPinFunc(HALL_UPUP, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(HALL_UPUP, GPIO_PIN_MODE_INPUT);
  GPIO_SetPinPull(HALL_UPUP, GPIO_PIN_PULL_UP);

  GPIO_SetPinFunc(Hall_PWR_CTRL, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(Hall_PWR_CTRL, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(Hall_PWR_CTRL, GPIO_PIN_LEVEL_LOW);

  /* 初始化灯光GPIO */
  GPIO_SetPinFunc(KNOB_P_LED_PIN, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(KNOB_P_LED_PIN, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(KNOB_P_LED_PIN, GPIO_PIN_LEVEL_LOW);

  GPIO_SetPinFunc(KNOB_R_LED_PIN, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(KNOB_R_LED_PIN, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(KNOB_R_LED_PIN, GPIO_PIN_LEVEL_LOW);

  GPIO_SetPinFunc(KNOB_N_LED_PIN, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(KNOB_N_LED_PIN, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(KNOB_N_LED_PIN, GPIO_PIN_LEVEL_LOW);

  GPIO_SetPinFunc(KNOB_D_LED_PIN, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(KNOB_D_LED_PIN, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(KNOB_D_LED_PIN, GPIO_PIN_LEVEL_LOW);

  GPIO_SetPinFunc(KNOB_M_LED_PIN, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(KNOB_M_LED_PIN, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(KNOB_M_LED_PIN, GPIO_PIN_LEVEL_LOW);

  // KL15 初始化
  GPIO_SetPinFunc(IGNITON, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(IGNITON, GPIO_PIN_MODE_INPUT);

  // 清除GPIO中断为下一次进中断做准备
  NVIC_DisableIRQ(GPIOE_IRQn);
}

/* 芯片休眠前GPIO的相关设置 */
void Sleep_GPIO_SET(void)
{
  // HALL_DD
  GPIO_SetPinFunc(GPIOD, 16u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinPull(GPIOD, 16u, GPIO_PIN_PULL_FLOATING);

  GPIO_SetPinFunc(GPIOB, 5u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinPull(GPIOB, 5u, GPIO_PIN_PULL_FLOATING);

  GPIO_SetPinFunc(GPIOB, 4u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinPull(GPIOB, 4u, GPIO_PIN_PULL_FLOATING);

  GPIO_SetPinFunc(GPIOB, 1u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinPull(GPIOB, 1u, GPIO_PIN_PULL_FLOATING);

  GPIO_SetPinFunc(GPIOD, 2u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinPull(GPIOD, 2u, GPIO_PIN_PULL_FLOATING);

  GPIO_SetPinFunc(GPIOB, 13u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinPull(GPIOB, 13u, GPIO_PIN_PULL_FLOATING);

  GPIO_SetPinFunc(GPIOE, 9u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinPull(GPIOE, 9u, GPIO_PIN_PULL_FLOATING);

  // CPU_BUTTON_B
  GPIO_SetPinFunc(GPIOD, 15u, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(GPIOD, 15u, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(GPIOD, 15u, GPIO_PIN_LEVEL_LOW);
  // CPU_BUTTON_I
  GPIO_SetPinFunc(GPIOD, 3u, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(GPIOD, 3u, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(GPIOD, 3u, GPIO_PIN_LEVEL_LOW);

  // IGNITION
  GPIO_SetPinFunc(GPIOE, 5u, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(GPIOE, 5u, GPIO_PIN_MODE_INPUT);

  // ILL
  GPIO_SetPinFunc(GPIOC, 3u, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(GPIOC, 3u, GPIO_PIN_MODE_INPUT);

  // CPU_LED_B
  GPIO_SetPinFunc(GPIOB, 2u, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(GPIOB, 2u, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(GPIOB, 2u, GPIO_PIN_LEVEL_LOW);

  // CPU_LED_I
  GPIO_SetPinFunc(GPIOA, 0u, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(GPIOA, 0u, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(GPIOA, 0u, GPIO_PIN_LEVEL_LOW);

  // CPU_P_LED
  GPIO_SetPinFunc(GPIOE, 8u, GPIO_PIN_MUX_DISABLED);

  // CPU_M_LED
  GPIO_SetPinFunc(GPIOC, 8u, GPIO_PIN_MUX_DISABLED);

  // CPU_D_LED
  GPIO_SetPinFunc(GPIOC, 9u, GPIO_PIN_MUX_DISABLED);

  // CPU_N_LED
  GPIO_SetPinFunc(GPIOC, 14u, GPIO_PIN_MUX_DISABLED);

  // CPU_R_LED
  GPIO_SetPinFunc(GPIOC, 15u, GPIO_PIN_MUX_DISABLED);

  // HALL_PWR_CTL
  GPIO_SetPinFunc(GPIOD, 0u, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(GPIOD, 0u, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(GPIOD, 0u, GPIO_PIN_LEVEL_HIGH);

  // AD_KL30_EN
  GPIO_SetPinFunc(GPIOA, 1u, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(GPIOA, 1u, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(GPIOA, 1u, GPIO_PIN_LEVEL_LOW);

  // CAN_STB
  GPIO_SetPinFunc(GPIOA, 7u, GPIO_PIN_MUX_GPIO);
  GPIO_SetPinMode(GPIOA, 7u, GPIO_PIN_MODE_OUTPUT);
  GPIO_WritePin(GPIOA, 7u, GPIO_PIN_LEVEL_HIGH);
  
  //未使用引脚配置
  GPIO_SetPinFunc(GPIOE, 4u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinFunc(GPIOC, 5u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinFunc(GPIOB, 3u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinFunc(GPIOD, 1u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinFunc(GPIOA, 13u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinFunc(GPIOA, 12u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinFunc(GPIOC, 6u, GPIO_PIN_MUX_DISABLED);
  GPIO_SetPinFunc(GPIOC, 7u, GPIO_PIN_MUX_DISABLED);
  
  // sleep wake up setting
  /* Configure  GPIOE 5 for the wake-up process */
  GPIO_SetPinInt(GPIOE, 5U, GPIO_PIN_INT_FALLING_EDGE); // IGNITION
  NVIC_ClearPendingIRQ(GPIOE_IRQn);
  NVIC_EnableIRQ(GPIOE_IRQn); // 使能GPIOE中断
  /* Configure the wake up function */
  PMC_SetWakeupEnable(WAKEUP_SOURCE_GPIO, true);
}
