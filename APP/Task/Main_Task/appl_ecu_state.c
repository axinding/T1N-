/*
************************************************************************************************
*   File Name       :appl_ecu_state.c
************************************************************************************************
*   Description     :This is the .c file for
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
#include "DAL_IWDG.h"
#include "DAL_ADC.h"
#include "DAL_PWM.h"
#include "DAL_PMC.h"
#include "DAL_eeprom.h"
#include "BSP_GPIO.h"
#include "BSP_eeprom.h"
#include "diag.h"
#include "appl_hall_hw.h"
#include "appl_can.h"
#include "appl_led.h"
#include "appl_ecu_state.h"
#include "gpio_drv.h"
/**********************************************************************************************************************
 * MACRO DEFINITION
 *********************************************************************************************************************/
#define APPL_ECU_WAIT_SLEEP_TIM (GLUINT16)8000 /* 8000*250us = 2000ms */

#define APPL_ECU_PRE_SLEEP_TIM1 (GLUINT16)4000 /* 4000*250us = 1s */

#define APPL_ECU_WAIT_RESET_TIM (GLUINT16)160 /* 160*250us = 40ms */

#define APPL_ECU_PRE_SLEEP_TIM2 (GLUINT16)40 /* 40*250us = 10ms */

#define APPL_ECU_PRE_SLEEP_CNT (GLUINT16)3 /* 3s */

/**************************************************************************************************
 * STATIC VARIABLE
 **************************************************************************************************/
static GLUINT8 ApplEcuPreSleepCnt = 0;

static GLUINT8 ApplEcuState = ECU_STATE_INIT_PRE;

/**
 * @brief ECU状态初始化函数
 * @details 此函数用于初始化ECU的状态机，将ECU状态设置为预初始化状态
 *          作为整个状态机的起点，为后续的状态转换做准备
 */
void appl_ecu_state_init(void)
{
  ApplEcuState = ECU_STATE_INIT_PRE;
}

/**
 * @brief ECU状态管理主任务函数
 * @details 此函数是系统的核心状态机，负责管理ECU的各种工作状态，包括初始化、
 *          正常运行、准备休眠、休眠和复位等状态的切换和处理
 * @note 函数在main函数的while(1)循环中被反复调用
 */
void appl_ecu_state_task(void)
{
  DAL_IWDG_Feed(); // 喂狗操作，防止看门狗复位系统

  /**
   * @brief 状态机处理：根据当前ECU状态执行相应的处理逻辑
   */
  switch (ApplEcuState)
  {
  case ECU_STATE_INIT_PRE:
  {
    // 预初始化状态：切换到初始化等待状态，并设置等待定时器
    ApplEcuState = ECU_STATE_INIT_WAIT;
    APP.TaskTimer.WaitSleep_Timer = APP.ecu.timer_Cnt;
    break;
  }

  case ECU_STATE_INIT_WAIT:
  {
    // 初始化等待状态：直接切换到正常预运行状态
    ApplEcuState = ECU_STATE_NORMAL_PRE;
    break;
  }

  case ECU_STATE_NORMAL_PRE:
  {
    // 正常预运行状态：初始化各功能模块
    appl_hall_hw_init(); // 初始化霍尔硬件
    appl_led_init();     // 初始化LED指示灯
    appl_can_init();     // 初始化CAN通信
    appl_adc_init();     // 初始化ADC模数转换
    diag_init();         // 初始化诊断功能

    // 根据KL15信号（点火信号）决定进入正常状态还是休眠状态
    if (appl_read_then_get_kl15() == GL_TRUE)
    {
      ApplEcuState = ECU_STATE_NORMAL;
    }
    else
    {
      ApplEcuState = ECU_STATE_SLEEP;
    }
    break;
  }

  case ECU_STATE_NORMAL:
  {
    // 正常运行状态：检查KL15信号
    if (appl_read_then_get_kl15() == GL_TRUE)
    {
      // KL15信号为真时，执行各功能任务
      appl_adc_task();               // ADC采样任务
      diag_task();                   // 诊断任务
      appl_led_task();               // LED指示灯任务
      appl_hall_hw_task();           // 霍尔硬件处理任务
      appl_can_task();               // CAN通信任务
      appl_eeprom_clear_prat_task(); // 周期判断是否要清除eeprom的part1或part2
      DAL_IWDG_Feed();               // 喂狗操作
    }
    else
    {
      // KL15信号为假时，准备进入休眠状态
      APP.TaskTimer.ApplEcuPreSleepTimer1 = APP.ecu.timer_Cnt;
      ApplEcuPreSleepCnt = 0;
      ApplEcuState = ECU_STATE_PREPARE_SLEEP1;
    }

    break;
  }

  case ECU_STATE_PREPARE_SLEEP1:
  {
    // 准备休眠状态1：再次检查KL15信号
    if (appl_read_then_get_kl15() == GL_TRUE)
    {
      // KL15信号恢复为真，返回正常运行状态
      ApplEcuState = ECU_STATE_NORMAL;
    }
    else
    {
      // KL15信号仍为假，检查休眠准备定时器
      if (DAL_Check_TimeOut(APP.TaskTimer.ApplEcuPreSleepTimer1, APP.ecu.timer_Cnt) >= APPL_ECU_PRE_SLEEP_TIM1) /* 1S */
      {
        APP.TaskTimer.ApplEcuPreSleepTimer1 = APP.ecu.timer_Cnt;
        ApplEcuPreSleepCnt = ApplEcuPreSleepCnt + 1;
      }

      // 根据休眠准备计数决定是否进入下一个休眠准备阶段
      if (ApplEcuPreSleepCnt >= APPL_ECU_PRE_SLEEP_CNT) // 3S
      {
        APP.TaskTimer.ApplEcuPreSleepTimer2 = APP.ecu.timer_Cnt;
        ApplEcuState = ECU_STATE_PREPARE_SLEEP2;
      }
      else
      {
        // 休眠准备期间继续执行必要的任务
        appl_adc_task();
        diag_task();
        appl_hall_hw_task();
        appl_can_task();
        appl_eeprom_clear_prat_task(); // 周期判断是否要清除eeprom的part1或part2
      }
    }
    break;
  }
  case ECU_STATE_PREPARE_SLEEP2:
  {
    // 准备休眠状态2：最后检查KL15信号
    if (GL_TRUE == appl_read_then_get_kl15())
    {
      // KL15信号恢复为真，返回初始化等待状态
      ApplEcuState = ECU_STATE_INIT_WAIT;
    }
    else
    {
      // KL15信号仍为假，检查最终休眠准备定时器
      if (DAL_Check_TimeOut(APP.TaskTimer.ApplEcuPreSleepTimer2, APP.ecu.timer_Cnt) >= APPL_ECU_PRE_SLEEP_TIM2) /*  */
      {
        diag_store_dtc_e2p(); /* 将新的DTC(诊断故障码)存储到EEPROM */
        ApplEcuState = ECU_STATE_SLEEP;
      }
    }
    break;
  }

  case ECU_STATE_SLEEP: // 进入休眠
  {
    /* 等待MCU进入休眠模式 */
    mcu_enter_low_power_mode();        // 主MCU进入休眠
    ApplEcuState = ECU_STATE_INIT_PRE; // 重置状态为预初始化，以便唤醒后重新开始
    break;
  }

  case ECU_STATE_RESET_PRE:
  {
    // 预复位状态：切换到复位等待状态
    ApplEcuState = ECU_STATE_RESET_WAIT;
    break;
  }

  case ECU_STATE_RESET_WAIT:
  {
    // 复位等待状态：切换到复位执行状态
    ApplEcuState = ECU_STATE_RESET;
    break;
  }
  case ECU_STATE_RESET:
  {
    // 复位执行状态：重置状态为预初始化，准备重新启动
    ApplEcuState = ECU_STATE_INIT_PRE;
    break;
  }

  default:
  {
    // 默认状态：遇到未知状态时，重置为预初始化状态
    ApplEcuState = ECU_STATE_INIT_PRE;
    break;
  }
  }
}
