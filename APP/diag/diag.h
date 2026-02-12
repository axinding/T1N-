/*
************************************************************************************************
*   File Name       :appl_diag.h
************************************************************************************************
*   Description     :This is the .h file for 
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

#ifndef _APPL_DIAG_H_
#define _APPL_DIAG_H_
/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
#include "types.h"
#include "common.h"

/*******************************************************************************
* Public Macros
*******************************************************************************/
#define DIAG_DEFAULT_AGING_CYCLE                      (41u)  /* Add one time because storing DTC in the current IG cycle minus 1 */

#define DIAG_SAVE_SIZE                           sizeof(DiagDTCDataEEPROMType)

/*testFailed, confirmedDTC, TestNotCompletedSinceLastClear, testFailedSinceLastClear, TestNotCompleatedThisMonitoringCycle*/
#define DIAG_DTC_VALID_STATUS_MASK                    (0x09U)

/* Diag DTC Index */     
#define   DIAG_DTC_CAN_BUS_OFF_IX          		 (0U)
#define   DIAG_DTC_SYS_VOLTAGE_LOW_IX      		 (1U)
#define   DIAG_DTC_SYS_VOLTAGE_HIGH_IX     		 (2U)
#define   DIAG_DTC_LOST_COMMUN_BCM2_IX     		 (3U)
#define   DIAG_DTC_LOST_COMMUN_TCU_IX      		 (4U)
#define   DIAG_DTC_PARK_BUTTON_STUCK_IX        (5U)
#define   DIAG_DTC_PARK_BUTTON_OPEN_IX         (6U)
#define   DIAG_DTC_HALL_SENSOR_ERROR_IX        (7U)

#define   DIAG_DTC_END_IX                      (8U)  /* IMPORTANT: Always update and keep last*/

typedef union DiagDTCStatusTypeTag
{
  GLUINT8 _byte;
  struct
  {
    GLUINT8 testFailed:1;
    GLUINT8 :1;
    GLUINT8 :1;
    GLUINT8 confirmedDTC:1;
    GLUINT8 testNotCompleteSinceLastClear:1;
    GLUINT8 testFailedSinceLastClear:1;
    GLUINT8 testNotCompleteThisMonitoringCycle:1;
    GLUINT8 :1;
  }bit;
}DiagDTCStatusType; /* 1 byte*/

typedef struct DiagDTCSnapshotTypeTag
{
	GLUINT8   occurenceCounter;
  GLUINT16  batPowerVolt;  
  GLUINT16  vehiclespeed;
  GLUINT8   gear;  
  GLUINT32  odo;
  GLUINT8   shiftLevelPos;  
	
}DiagDTCSnapshotType; /* 11 bytes */

typedef struct DiagDTCDataByStatusMaskTypeTag
{
  GLUINT32 dtcCode;
  DiagDTCStatusType dtcStatus;
}DiagDTCDataByStatusMaskType;

typedef struct DiagDTCDataRAMTypeTag
{
  GLUINT8 isSupport;
  GLUINT32 dtcCode;
  DiagDTCStatusType dtcStatus;
  GLUINT8 monitoringCycle;
  GLUINT32 detectionTime; /*Not needed in EEPROM*/
  DiagDTCSnapshotType dtcSnapshotData;
  GLUINT16 maturationTime; /*Not needed in EEPROM*/
  GLUINT16 dematurationTime; /*Not needed in EEPROM*/
  GLUINT8 agingCycles;
  GLUINT8 failureLevel;     /*Not needed in EEPROM*/
}DiagDTCDataRAMType; /* 21bytes */

typedef struct DTCDataEEPROMTypeTag
{
    GLUINT32 dtcCode;
    DiagDTCStatusType dtcStatus;
  //GLUINT8 monitoringCycle;
    GLUINT8 agingCycles;
    DiagDTCSnapshotType dtcSnapshotData;   /* 11 bytes */    
}DiagDTCDataEEPROMType;   /* 17 bytes */




extern DiagDTCDataRAMType DiagDTCTable[DIAG_DTC_END_IX];

/**********************************************************************************************************************
 *  FUNCTION PROTOTYPES
 *********************************************************************************************************************/
extern void diag_init(void);

extern void diag_task(void);

extern void diag_report_error(const GLUINT8 index);

extern void diag_clear_error(const GLUINT8 index);

extern void diag_store_dtc_e2p(void);

extern void diag_set_controlDTCSettingOn(GLBOOL state);

extern GLUINT8 diag_readDtcByMaskIndex(const GLUINT8 mask, GLUINT8 *response);

extern void diag_readStatusByDtcIndex(const GLUINT8 index, DiagDTCStatusType *response);

extern GLUINT32 diag_getDtcByIndex(const GLUINT8 index);

extern void diag_clear_ram(void);

extern void diag_clear_eeprom(void);

#endif /* _APPL_DIAG_H_ */
