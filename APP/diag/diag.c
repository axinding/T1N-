/*
************************************************************************************************
*   File Name       :appl_diag.c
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
#include "appl_can.h"
#include "appl_hall_hw.h"
#include "diag_data.h"
#include "diag_can.h"
#include "diag_hw.h"
#include "diag.h"
#include "common.h"
#include "DAL_IWDG.h"
#include "DAL_ADC.h"
#include "BSP_IWDG.h"
#include "DAL_eeprom.h"

/**********************************************************************************************************************
 * MACRO DEFINITION
 *********************************************************************************************************************/
#define DIAG_TASK_TIM (GLUINT16)40 /* 40*250us = 10ms */
#define DIAG_10MS_TIM (GLUINT16)40 /* 40*250us = 10ms */

DiagDTCDataRAMType DiagDTCTable[DIAG_DTC_END_IX] __attribute__((aligned(4))) =
    {
        /*   dtcCode,  dtcStatus */
        /*                  monitoringCycle*/
        /*                     detectionTime*/
        /*                        dtcSnapshotData*/
        /*                                     maturationTime*/
        /*                                           dematurationTime*/
        /*                                                agingCycles*/
        /*                                                       failureLevel*/

        /*DIAG_DTC_CAN_BUS_OFF_IX */
        {GL_TRUE, 0xC07388, {0}, 0, 0, {0xff, 0xffff, 0xffff, 0xff, 0xffffffff, 0xff}, 0, 0, DIAG_DEFAULT_AGING_CYCLE, 0},
        /*DIAG_DTC_SYS_VOLTAGE_LOW_IX*/
        {GL_TRUE, 0x560016, {0}, 0, 0, {0xff, 0xffff, 0xffff, 0xff, 0xffffffff, 0xff}, 0, 0, DIAG_DEFAULT_AGING_CYCLE, 0},
        /*DIAG_DTC_SYS_VOLTAGE_HIGH_IX*/
        {GL_TRUE, 0x560017, {0}, 0, 0, {0xff, 0xffff, 0xffff, 0xff, 0xffffffff, 0xff}, 0, 0, DIAG_DEFAULT_AGING_CYCLE, 0},
        /*DIAG_DTC_LOST_COMMUN_BCM2_IX*/
        {GL_TRUE, 0xC14087, {0}, 0, 0, {0xff, 0xffff, 0xffff, 0xff, 0xffffffff, 0xff}, 0, 0, DIAG_DEFAULT_AGING_CYCLE, 0},
        /*DIAG_DTC_LOST_COMMUN_TCU_IX*/
        {GL_TRUE, 0xC10187, {0}, 0, 0, {0xff, 0xffff, 0xffff, 0xff, 0xffffffff, 0xff}, 0, 0, DIAG_DEFAULT_AGING_CYCLE, 0},
        /*DIAG_DTC_PARK_BUTTON_STUCK_IX*/
        {GL_TRUE, 0x560829, {0}, 0, 0, {0xff, 0xffff, 0xffff, 0xff, 0xffffffff, 0xff}, 0, 0, DIAG_DEFAULT_AGING_CYCLE, 0},
        /*DIAG_DTC_PARK_BUTTON_OPEN_IX*/
        {GL_TRUE, 0x560815, {0}, 0, 0, {0xff, 0xffff, 0xffff, 0xff, 0xffffffff, 0xff}, 0, 0, DIAG_DEFAULT_AGING_CYCLE, 0},
        /*DIAG_DTC_HALL_SENSOR_ERROR_IX*/
        {GL_TRUE, 0x560929, {0}, 0, 0, {0xff, 0xffff, 0xffff, 0xff, 0xffffffff, 0xff}, 0, 0, DIAG_DEFAULT_AGING_CYCLE, 0},

};

/**************************************************************************************************
 * STATIC VARIABLE
 **************************************************************************************************/
static GLUINT32 DiagTimeStampsMs = 0;

static GLBOOL DiagClearDtcFlg = GL_FALSE;
static GLBOOL DiagControlDTCSettingOn = GL_TRUE;

/**************************************************************************************************
 * STATIC FUNCTION DECLARE
 **************************************************************************************************/
static void diag_dtc_eep2ram(void);

/***************************************************************************************************
 * Function Name:    diag_init
 *
 * Description:      This function init diag.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_init(void)
{
  DiagClearDtcFlg = GL_FALSE;
  DiagControlDTCSettingOn = GL_TRUE;
  diag_data_init();
  diag_can_init();
  diag_hw_init();
  diag_dtc_eep2ram();
  DiagTimeStampsMs = 0;
}

/***************************************************************************************************
 * Function Name:    diag_task
 *
 * Description:      This function main task of diag.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_task(void)
{
  if (DAL_Check_TimeOut(APP.TaskTimer.Diag_Timer, APP.ecu.timer_Cnt) >= DIAG_TASK_TIM) // 10ms
  {
    APP.TaskTimer.Diag_Timer = APP.ecu.timer_Cnt;
    diag_can_task();
    diag_hw_task();
  }
  else
  {
    ;
  }

  if (DAL_Check_TimeOut(APP.TaskTimer.Diag_Stamps, APP.ecu.timer_Cnt) >= DIAG_10MS_TIM) // 10ms
  {
    APP.TaskTimer.Diag_Stamps = APP.ecu.timer_Cnt;
    DiagTimeStampsMs = DiagTimeStampsMs + 10;
  }
  else
  {
    ;
  }
}

/***************************************************************************************************
 * Function Name:    diag_report_error
 *
 * Description:      This function report diag error.
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_report_error(const GLUINT8 index)
{
  GLUINT8 LastTestFailedBit = 0U;

  if ((DiagControlDTCSettingOn == 1U) && (index < DIAG_DTC_END_IX))
  {
    /* For OccurenceCounter */
    LastTestFailedBit = DiagDTCTable[index].dtcStatus.bit.testFailed;

    /* Set status to fail */
    DiagDTCTable[index].dtcStatus.bit.testFailed = (uint8_t)1U;

    /* If not confirmed error*/
    if (DiagDTCTable[index].dtcStatus.bit.confirmedDTC == 0U)
    {
      /* First detection of error, detectionTime == 0U*/
      if (DiagDTCTable[index].detectionTime == 0)
      {
        DiagDTCTable[index].detectionTime = DiagTimeStampsMs;
      }

      if ((DiagTimeStampsMs - DiagDTCTable[index].detectionTime) >= DiagDTCTable[index].maturationTime)
      {
        /* If error has been detected for maturation time it is a confirmed error*/
        /* Record the ECU Power Voltage */
        DiagDTCTable[index].dtcSnapshotData.batPowerVolt = DAL_Get_KL30_Voltage();

        /* Record VehicleSpeed */
        DiagDTCTable[index].dtcSnapshotData.vehiclespeed = 0x00;

        /* Record the sensor active status */
        DiagDTCTable[index].dtcSnapshotData.gear = appl_can_get_tcu_pos_display();

        /* Record Original Odometer */
        DiagDTCTable[index].dtcSnapshotData.odo = appl_can_get_bcm_total_odo();

        /* Record Shift lever Position */
        DiagDTCTable[index].dtcSnapshotData.shiftLevelPos = appl_can_get_shift_lever_pos();

        DiagDTCTable[index].dtcStatus.bit.confirmedDTC = (GLUINT8)1U;
      }
    }

    /* OccurenceCounter */
    if (LastTestFailedBit != DiagDTCTable[index].dtcStatus.bit.testFailed)
    {
      /* OccurenceCounter */
      if (DiagDTCTable[index].dtcSnapshotData.occurenceCounter >= 0xFFU)
      {
        DiagDTCTable[index].dtcSnapshotData.occurenceCounter = 1U; /* reset */
      }
      else
      {
        DiagDTCTable[index].dtcSnapshotData.occurenceCounter += 1U;
      }
    }
    else
    {
      /* keep OccurenceCounter */
    }

    /* Reset the aging cycles */
    DiagDTCTable[index].agingCycles = DIAG_DEFAULT_AGING_CYCLE;
  }
}

/***************************************************************************************************
 * Function name: diag_clearError
 *
 * Brief description: This function clears an error in DiagDTCTable.
 *
 * Input parameter(s): index - Index of error in table.
 *
 * Output parameter(s): None.
 *
 * Return value: None.
 **************************************************************************************************/
void diag_clear_error(const GLUINT8 index)
{
  GLUINT32 currentStamp;

  if ((DiagControlDTCSettingOn == GL_TRUE) && (index < DIAG_DTC_END_IX))
  {
    /* Has it been an error */
    if (DiagDTCTable[index].dtcStatus._byte != 0U)
    {
      if (DiagDTCTable[index].dtcStatus.bit.testFailed == 1U)
      {
        DiagDTCTable[index].dtcStatus.bit.testFailed = (GLUINT8)0U;
      }

      /* Is the error confirmed */
      if (DiagDTCTable[index].dtcStatus.bit.confirmedDTC == 0U)
      {
        currentStamp = DiagTimeStampsMs;

        /* Is error cleared before maturation time*/
        if ((currentStamp - DiagDTCTable[index].detectionTime) < DiagDTCTable[index].maturationTime)
        {
          /* Clear error*/
          DiagDTCTable[index].detectionTime = (GLUINT8)0U;
          DiagDTCTable[index].dtcStatus.bit.testFailed = (GLUINT8)0U;
        }
        else
        {
          /* Error cleared after maturation time, hence it is to late to clear all error flags*/
          /* Can the error be cleared this cycle*/
          if (DiagDTCTable[index].dematurationTime != 0xffffU)
          {
            /* Has dematuration taken place*/
            if ((currentStamp - DiagDTCTable[index].detectionTime) > DiagDTCTable[index].dematurationTime)
            {
              DiagDTCTable[index].detectionTime = (GLUINT8)0U;
            }
          }
        }
      }
      else
      {
        /*leave blank*/
      }
    }
  }
  else
  {
  }
}
/***************************************************************************************************
 * Function name: diag_store_dtc_e2p
 *
 * Brief description:Store diagnostics information to EEPROM.
 *
 * Input parameter(s): None
 *
 * Output parameter(s): None.
 *
 * Return value:None
 **************************************************************************************************/
void diag_store_dtc_e2p(void)
{

  volatile GLUINT8 index = 0;

  DiagDTCDataEEPROMType eepromData;
  //	DiagDTCDataEEPROMType eepromDataRead;

  for (index = 0U; index < (GLUINT8)DIAG_DTC_END_IX; index++)
  {
    if (DiagDTCTable[index].dtcStatus.bit.confirmedDTC == 1U)
    {
      eepromData.dtcCode = DiagDTCTable[index].dtcCode;

      eepromData.agingCycles = DiagDTCTable[index].agingCycles - 1u;
      if (eepromData.agingCycles == 0u)
      {
        eepromData.dtcStatus._byte = 0x00u;
      }
      else
      {
        eepromData.dtcStatus._byte = 0x08u; /*because only support comfirmed DTC*/
      }

      // eepromData.monitoringCycle = DiagDTCTable[index].monitoringCycle;
      eepromData.dtcSnapshotData = DiagDTCTable[index].dtcSnapshotData;
      eepromData.dtcSnapshotData.occurenceCounter = DiagDTCTable[index].dtcSnapshotData.occurenceCounter;
#if 1
      DAL_eeprom_Write(index, (uint8_t *)((void *)&eepromData));
      DAL_IWDG_Feed(); /* Check Feed Wdg */
#endif
    }
    else if ((DiagDTCTable[index].dtcStatus.bit.confirmedDTC == 0U) && (GL_TRUE == DiagClearDtcFlg))
    {
      eepromData.dtcCode = DiagDTCTable[index].dtcCode;

      eepromData.dtcStatus._byte = 0x00u;
      // eepromData.monitoringCycle = DiagDTCTable[index].monitoringCycle;
      eepromData.dtcSnapshotData = DiagDTCTable[index].dtcSnapshotData;
      eepromData.dtcSnapshotData.occurenceCounter = DiagDTCTable[index].dtcSnapshotData.occurenceCounter;
#if 1
      DAL_eeprom_Write(index, (uint8_t *)((void *)&eepromData));
      DAL_IWDG_Feed(); /* Check Feed Wdg */
#endif
    }
    else
    {
      /* do nothing */
    }
  }

  DAL_IWDG_Feed(); /* Check Feed Wdg */
}

/***************************************************************************************************
 * Function Name:    diag_set_controlDTCSettingOn
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_set_controlDTCSettingOn(GLBOOL state)
{
  DiagControlDTCSettingOn = state;
}

/***************************************************************************************************
 * Function Name:    diag_readDtcByMaskIndex
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
GLUINT8 diag_readDtcByMaskIndex(const GLUINT8 mask, GLUINT8 *response)
{
  GLUINT8 i;
  GLUINT8 length = 0U;
  DiagDTCDataRAMType *dtcIndex = &DiagDTCTable[0];

  for (i = (GLUINT8)0U; i < DIAG_DTC_END_IX; i++)
  {
    if ((mask & dtcIndex->dtcStatus._byte) != 0u)
    {
      *response = (GLUINT8)i;
      response++;
      length++;
    }
    dtcIndex++;
  }
  return length;
}

/***************************************************************************************************
 * Function Name:    diag_readStatusByDtcIndex
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
void diag_readStatusByDtcIndex(const GLUINT8 index, DiagDTCStatusType *response)
{
  DiagDTCDataRAMType *dtcIndex = &DiagDTCTable[index];
  *response = dtcIndex->dtcStatus;
}

/***************************************************************************************************
 * Function Name:    diag_getDtcByIndex
 *
 * Description:      This function is
 * Input parameter:  None.
 *
 * Output parameter: None.
 *
 * Return value:     None
 **************************************************************************************************/
GLUINT32 diag_getDtcByIndex(const GLUINT8 index)
{
  DiagDTCDataRAMType *dtcIndex = &DiagDTCTable[index];
  return dtcIndex->dtcCode;
}

/***************************************************************************************************
 * Function name: diag_clear_ram
 *
 * Brief description:Clear diagnostics in ram.
 *
 * Input parameter(s): None
 *
 * Output parameter(s): None.
 *
 * Return value:None
 **************************************************************************************************/
void diag_clear_ram(void)
{
  static const DiagDTCStatusType dtcDefaultStatus = {0};
  // static const uint16_t defaultMonitoringCycle = 0U;
  static const DiagDTCSnapshotType dtcDefaultSnapshotData = {0, 0, 0, 0, 0, 0};

  GLUINT8 i = 0U;

  for (; i < (GLUINT8)DIAG_DTC_END_IX; i++)
  {
    DiagDTCTable[i].dtcStatus = dtcDefaultStatus;
    DiagDTCTable[i].detectionTime = 0;
    DiagDTCTable[i].dtcSnapshotData = dtcDefaultSnapshotData;
    // DiagDTCTable[i].monitoringCycle = defaultMonitoringCycle;
  }
}

/***************************************************************************************************
 * Function name: diag_clear_eeprom
 *
 * Brief description:Clear diagnostics in eeprom.
 *
 * Input parameter(s): None
 *
 * Output parameter(s): None.
 *
 * Return value:None
 **************************************************************************************************/
void diag_clear_eeprom(void)
{
  DiagClearDtcFlg = GL_TRUE;
}

/***************************************************************************************************
 * Function name: diag_dtc_eep2ram
 *
 * Brief description: If dtc confirmed and stored in EEPROM, copy to RAM
 *
 * Input parameter(s): None
 *
 * Output parameter(s): None.
 *
 * Return value:None
 **************************************************************************************************/
static void diag_dtc_eep2ram(void)
{

  GLUINT8 index = 0;
  DiagDTCDataEEPROMType eepromDataRead;
  for (index = 0U; index < (GLUINT8)DIAG_DTC_END_IX; index++)
  {
    BSP_IWDG_Feed(); // Î¹¹·
    DAL_eeprom_Read(index, NO_OFFSET, ((uint8_t *)(void *)&eepromDataRead), DIAG_SAVE_SIZE);
    if ((eepromDataRead.dtcCode == DiagDTCTable[index].dtcCode) && (eepromDataRead.dtcStatus.bit.confirmedDTC == 1U))
    {
      DiagDTCTable[index].dtcStatus = eepromDataRead.dtcStatus;
      // DiagDTCTable[index].monitoringCycle = eepromDataRead.monitoringCycle;
      DiagDTCTable[index].dtcSnapshotData = eepromDataRead.dtcSnapshotData;
      DiagDTCTable[index].agingCycles = eepromDataRead.agingCycles;
      DiagDTCTable[index].dtcSnapshotData.occurenceCounter = eepromDataRead.dtcSnapshotData.occurenceCounter;
    }
  }
}

