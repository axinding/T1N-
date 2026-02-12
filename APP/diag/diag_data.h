/*
************************************************************************************************
*   File Name       :appl_diag_did.h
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

#ifndef _APPL_DIAG_DATA_H_
#define _APPL_DIAG_DATA_H_

/**********************************************************************************************************************
 * INCLUDES
 *********************************************************************************************************************/
#include "types.h"


#define DID_F18C_length              16u
#define DID_F190_length              17u
#define DID_F187_length              13u



extern const GLUINT8 DID_VehManSparePartNum[14];  /* 0xF187 */

extern GLUINT8 DID_SysSupplier[3];  /* 0xF18A */

extern GLUINT8 DID_EcuSerialNum[16]; /* 0xF18C */ 

extern GLUINT8 DID_Vin[17];  /* 0xF190  17bytes*/

extern const GLUINT8 DID_HwVersionNum[10];  /* 0xF191 */

extern GLUINT8 DID_SwVersionNum[10];  /* 0xF194 */

extern GLUINT8 DID_PowerVoltage[2];  /* 0xFD00 */ 


extern GLUINT8 DID_hall_sensor_active_state[1]; /* 0xCF10 */

extern GLUINT8 DID_park_button_advalue[1]; /* 0xCF12 */
extern GLUINT8 DID_warning_sts[1];

extern GLUINT8 DID_InternalSwVersionNum[16];/***0x1001***/


/**********************************************************************************************************************
 *  FUNCTION PROTOTYPES
 *********************************************************************************************************************/

extern void diag_data_init(void);
extern void diag_data_eeprom_init(void);
extern void diag_data_read_EcuSerialNum(void) ;
extern void diag_data_write_EcuSerialNum(void);
extern void diag_data_read_Vin(void); 
extern void diag_data_write_Vin(uint16_t blockId,uint8_t* data,uint16_t length);
extern void diag_data_read_KL30_voltage(void); 
extern void diag_data_read_hall_sensor_active_states(void);
extern void diag_data_read_park_button_advalue(void); 
#endif /* _APPL_DIAG_DATA_H_ */
