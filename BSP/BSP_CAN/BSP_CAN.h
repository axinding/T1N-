#ifndef _BSP_CAN_H_
#define _BSP_CAN_H_

#include <stdint.h>
#include "CanIf_Cbk.h"

void BSP_CAN_Init(void);
uint16_t BSP_CAN_Tx(uint16_t ID, uint8_t *CAN_Tx_Data);
Can_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType* PduInfo);


Can_ReturnType Can_SetControllerMode(uint8_t Controller,  Can_StateTransitionType Transition);

void Can_DisableControllerInterrupts(uint8_t Controller); 
void Can_EnableControllerInterrupts(uint8_t Controller);
                                    
void Can_DisableGlobalInterupts(void);    

void Can_EnableGlobalInterupts(void);

#endif //_BSP_CAN_H_

