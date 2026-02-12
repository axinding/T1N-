/*
************************************************************************************************
*   File Name       :Can_Type.h
************************************************************************************************
*   Description     :CAN Driver module type definitions head File, Contains the  common type 
*                    definitions of the module Can Driver.   
*
************************************************************************************************ 
*   Revision History:
* 
*   Version       Date         Initials     CR#           Descriptions
*   ---------   -----------  ------------  ----------  ---------------
*   1.0                        Terry         N/A          Original
*   
*
************************************************************************************************
*/
#ifndef _CAN_TYPE_H_
#define _CAN_TYPE_H_

#include "ComStack_Types.h"
#include "Can_Cfg.h"

/*Represents the hardware object handles of a CAN hardware unit. For CAN hardware units with more 
  than 255 HW objects use extended range.*/
typedef uint8_t Can_HwHandleType;

/*Represents the Identifier of an L-PDU. For extended IDs the most significant bit is set*/
#if (STD_ON == CAN_ENABLE_EXTERNED_ID)  
  typedef uint32_t Can_IdType;
#else
  typedef uint16_t Can_IdType;
#endif

/*Return values of CAN driver API*/
typedef enum
{
  CAN_OK = 0, /*success*/                  
  CAN_NOT_OK, /*error occurred or wakeup event occurred during sleep transition*/    
  CAN_BUSY    /*transmit request could not be processed because no transmit object was available*/    
}Can_ReturnType;

/*State transitions that are used by the function CAN_SetControllerMode*/
typedef enum
{
  CAN_T_NONE = 0,
  CAN_T_START = 1,    
  CAN_T_STOP = 2,     
  CAN_T_SLEEP = 3,    
  CAN_T_WAKEUP =4   
}Can_StateTransitionType;

/*This is the type of the external data structure containing the overall initialization data for 
  the CAN driver and SFR settings affecting all controllers. Furthermore it contains pointers to 
  controller configuration structures. The contents of the initialization data structure are CAN 
  ardware specific.*/
typedef struct
{
  uint8_t  CanControllerNum;    
}Can_ConfigType;

/*This is the type of the external data structure containing the bit timing related initialization 
  data for one CAN controller.The contents of the initialization data structure are CAN hardware 
  specific.*/
typedef struct
{
  uint8_t   CanRegBTR0;
  uint8_t   CanRegBTR1;   
}Can_ControllerBaudrateConfigType;

/*This type is used to provide ID, DLC and SDU from CAN interface to CAN driver.*/
typedef struct
{
  PduIdType   swPduHandle;
  uint8_t     length ;
  Can_IdType  id ;
  uint8_t*    sdu; 
  uint8_t     CANTyte;//CAN or CANFD
}Can_PduType;

typedef struct                               
{                   
  uint8_t controllerRef;  /*logic controller*/
  uint8_t phyHohRef;      /*physical Hardware MB*/
  uint8_t hohType;        /*hohType  bit0:0-receive,1-transmit;bit1:0-basic ,1-full*/
}Can_HardwareObjectConfigType;

typedef enum
{
  CAN_UNINITIALIZED=0,
  CAN_INITIALIZED=1  
}Can_InitType;

#endif
