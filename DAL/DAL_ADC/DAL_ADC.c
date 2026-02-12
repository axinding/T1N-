/*
*
--------------------------------------------------------------------------------------------------
|   文件名：DAL_ADC.c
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
#include "DAL_ADC.h"
#include "DAL_PMC.h"
#include "BSP_ADC.h"
#include "common.h"
#include "DAL_Timer.h"

/*************************************************************************************************
 *                                           define
 *************************************************************************************************/
#define APPL_ADC_TASK_TIM (uint8_t)40 /* 40*250us = 10ms */

#define APPL_KL30_DELAY_THR (uint8_t)50 /* 50*10ms = 500ms for power on diagnostic delay */

#define APPL_KL15_3S_CNT (uint16_t)300 /* 300*10ms = 3000ms */

/*************************************************************************************************
 *                                        static  variable
 *************************************************************************************************/
static uint8_t ApplParkBtnSt = ADC_BTN_INACTIVE; /* Park Button State */
static uint16_t ApplParkStuckCnt = 0;            /* The counter park button stuck check */

static uint8_t ApplKl30State = DIAG_KL30_STATE_NORMAL;
static uint8_t ApplKl30IsNorm500ms = 0;
static uint16_t ApplKl30Norm500msCnt = APPL_KL30_DELAY_THR;

static uint8_t ApplSbcIsKl15Last3s = 0;

/*************************************************************************************************
 *                                           variable
 *************************************************************************************************/

/*************************************************************************************************
 *                                        static  function
 *************************************************************************************************/
static void appl_adc_check_park_btn(void);
static void appl_kl30_check_norm(void);
static void appl_check_kl15_3s(void);

/*************************************************************************************************
 *                                        function
 *************************************************************************************************/

void appl_adc_init(void)
{
  APP.TaskTimer.ADC_Timer = APP.ecu.timer_Cnt;
}

/**
 * @brief ADC采样任务函数
 * @details 此函数负责周期性地执行ADC采样任务，包括触发ADC转换、获取采样值以及进行相关状态检测
 * @note 函数以10ms的周期执行，采用两步采样流程：先触发转换，然后在下一个周期获取值
 */
void appl_adc_task(void)
{
  static uint8_t adc_step = 0;  // ADC采样步骤状态机，用于跟踪采样流程
  
  // 检查是否达到10ms的执行周期
  if (DAL_Check_TimeOut(APP.TaskTimer.ADC_Timer, APP.ecu.timer_Cnt) >= APPL_ADC_TASK_TIM) // 10ms
  {
    // 更新定时器，为下一次周期做准备
    APP.TaskTimer.ADC_Timer = APP.ecu.timer_Cnt;
    
    // ADC采样两步流程
    if (adc_step == 0)
    {
      // 第一步：触发ADC通道0的软件转换（使用DMA方式）
      ADC_SetNormalChSoftwareTrigger(0U); // DMA 转化
      adc_step = 0x01;  // 转换到第二步
    }
    else
    {
      // 第二步：获取KL30和P按键的ADC采样值
      BSP_Get_ADC_Val(); // 获取 KL30 P按键 AD值
      adc_step = 0x00;  // 重置为第一步，准备下一次采样循环
    }
    
    // 执行相关状态检测
    appl_kl30_check_norm();    // 检测KL30（常电源）是否正常
    appl_adc_check_park_btn(); // P按键（停车档按键）状态检测
    appl_check_kl15_3s();      // 检查KL15（点火信号）3秒状态
  }
  else
  {
    // 未达到执行周期，不执行任何操作
  }
}

// ADC初始化
void DAL_ADC_Init(void)
{
  BSP_ADC_Init(ADC_INSTANCE);
}
// 获取KL30电压
uint16_t DAL_Get_KL30_Voltage(void)
{
  return BSP_Get_kl30_voltage();
}

// 获取KL30状态
uint8_t appl_adc_kl30_get_norm_500ms(void)
{
  return ApplKl30IsNorm500ms;
}
// 获取P按键状态
uint8_t appl_adc_get_park_btn_st(void)
{
  return ApplParkBtnSt;
}
// 检测P按键状态
static void appl_adc_check_park_btn(void)
{

  uint16_t adcData = 0;
  adcData = APP.Value.Pbutton_Val;

  if (adcData <= ADC_BTN_SHORT_GND_VAL) /* Short to GND */
  {
    ApplParkBtnSt = ADC_BTN_SHORT_GND;
  }
  else if ((adcData > ADC_BTN_ACTIVE_LO_VAL) && (adcData < ADC_BTN_ACTIVE_HI_VAL)) /* Active */
  {
    if (ApplParkStuckCnt < ADC_BTN_STUCK_CNT)
    {
      ApplParkStuckCnt++;
      ApplParkBtnSt = ADC_BTN_ACTIVE;
    }
    else
    {
      ApplParkBtnSt = ADC_BTN_STUCK;
    }
  }
  else if ((adcData >= ADC_BTN_ACTIVE_HI_VAL) && (adcData <= ADC_BTN_INACTIVE_LO_VAL))
  {
    /* In between state, do nothing */
  }
  else if ((adcData > ADC_BTN_INACTIVE_LO_VAL) && (adcData < ADC_BTN_INACTIVE_HI_VAL)) /* Inactive */
  {
    ApplParkStuckCnt = 0;
    ApplParkBtnSt = ADC_BTN_INACTIVE;
  }
  else if (adcData > ADC_BTN_SHORT_VCC_VAL) /* Short to Bat/Open Circuit */
  {
    ApplParkBtnSt = ADC_BTN_SHORT_BAT_OR_OPEN;
  }
  else
  {
    ApplParkBtnSt = ADC_BTN_INVALID;
  }
}

static void appl_kl30_check_norm(void)
{
  uint16_t adcData_kl30 = 0;
  adcData_kl30 = DAL_Get_KL30_Voltage();
  /* Check the voltage whether in normal or not */
  /* Check the voltage whether in normal or not */
  if (adcData_kl30 < DIAG_KL30_LOW_VOLTAGE)
  {
    ApplKl30State = DIAG_KL30_STATE_LOW;
  }
  else if (adcData_kl30 < DIAG_KL30_LOW_VOLTAGE_HYST)
  {
    /* Keep last status */
  }
  else if (adcData_kl30 < DIAG_KL30_HIGH_VOLTAGE_HYST)
  {
    ApplKl30State = DIAG_KL30_STATE_NORMAL;
  }
  else if ((adcData_kl30 <= DIAG_KL30_HIGH_VOLTAGE))
  {
    /* Keep last status */
  }
  else if (adcData_kl30 > DIAG_KL30_HIGH_VOLTAGE)
  {
    ApplKl30State = DIAG_KL30_STATE_HIGH;
  }
  else
  {
    /* Do Nothing */
  }

  /* Check voltage recovery more than 500ms or not */
  if (ApplKl30State == DIAG_KL30_STATE_NORMAL)
  {
    if (ApplKl30Norm500msCnt > 0)
    {
      ApplKl30Norm500msCnt--;
    }
    else
    {
      ApplKl30IsNorm500ms = 1;
    }
  }
  else
  {
    ApplKl30IsNorm500ms = 0;
    ApplKl30Norm500msCnt = APPL_KL30_DELAY_THR;
  }
}
// 检测KL15上电持续3S以上
static void appl_check_kl15_3s(void)
{
  static uint16_t ApplSbcKl15Cnt = 0;

  if (appl_read_then_get_kl15() == true)
  {
    if (ApplSbcKl15Cnt > 0)
    {
      ApplSbcKl15Cnt--;
    }
    else
    {
      ApplSbcIsKl15Last3s = 1;
    }
  }
  else
  {
    ApplSbcIsKl15Last3s = 0;
    ApplSbcKl15Cnt = APPL_KL15_3S_CNT;
  }
}

uint8_t appl_get_kl15_3s(void)
{
  return ApplSbcIsKl15Last3s;
}
/* get KL30 Voltage state */
uint8_t appl_adc_kl30_get_diag_state(void)
{
  return ApplKl30State;
}
