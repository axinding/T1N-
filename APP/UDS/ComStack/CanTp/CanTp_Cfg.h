/*
************************************************************************************************
*   File Name       :CanTp_Cfg.h
************************************************************************************************
*   Description     :Configuration header file of the CAN Transport Protocol.  
*                       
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
#if !defined(CANTP_CFG_H)
#define CANTP_CFG_H

/* -----------------------------------------------------------------------------
    &&&~ Include files
 ----------------------------------------------------------------------------- */
#include "PduR_CanTp.h"
#include "CanIf.h"
#include "CanIf_Cbk.h"


/**************************************************************************************************
* Global defines
**************************************************************************************************/

/* -----------------------------------------------------------------------------
    CanTpGeneral{CanTpConfiguration}
 ----------------------------------------------------------------------------- */

#define CANTP_DEV_ERROR_DETECT               STD_OFF
#define CANTP_PROD_ERROR_DETECT              STD_OFF
#define CANTP_TC                             STD_ON
#define CANTP_MAIN_FUNCTION_PERIOD           10

/* -----------------------------------------------------------------------------
    CanTpChannel
 ----------------------------------------------------------------------------- */
#define CANTP_CHANNEL_MODE                  CANTP_MODE_FULL_DUPLEX
#define CANTP_FILLPATTERN                   0x00u
/* Maximum number of SDUs supported by the CanTp on this ECU */
#define CANTP_NUM_RX_CHANNELS                2
#define CANTP_NUM_TX_CHANNELS                1
#define CANTP_CAN_CHANNELS                   1

#define CanTp_CanInterruptDisable()          Can_DisableControllerInterrupts(0)
#define CanTp_CanInterruptRestore()          Can_EnableControllerInterrupts(0)

#define CanTp_CanTransmit(txSduIdx,pduInfo)     CanIf_Transmit(0,pduInfo)
/*
* Description : The network layer use  the service function that is provided by the lower layer to transmit N-PDU.
*
*******************************************************************************/

#define CanTp_NUSDataIndication(rxSduIdx,canTpErrorCode)   PduR_CanTpRxIndication(rxSduIdx,canTpErrorCode)/* -- Not used -- */
/*
* Description : This service is used by the network layer to pass status information and received data to
upper communication layers or the application;
*
*******************************************************************************/
#define CanTp_NUSDataConfirm(txSduIdx,canTpErrorCode)     PduR_CanTpTxConfirmation(txSduIdx,canTpErrorCode)/* -- -*/
/*
* Description : This service is used by the network layer to pass status information to higher
communication layers or the application.
*******************************************************************************/
#define CanTp_NUSDataFFIndication(rxSduIdx,length,bufferSizePtr)   PduR_CanTpStartOfReception(rxSduIdx,length,bufferSizePtr)
                                      
/*
* Description : This service is used to signal the beginning of a segmented message reception to the upper layer.
*******************************************************************************/
#define CanTp_NUSDataSFIndication(rxSduIdx,length,bufferSizePtr)   PduR_CanTpStartOfReception(rxSduIdx,length,bufferSizePtr)
                                      
/*
* Description : This service is used to signal the beginning of a segmented message reception to the upper layer.
*******************************************************************************/

#define CanTp_CopyRxData(rxSduIdx,pduInfo,bufferSizePtr)   PduR_CanTpCopyRxData(rxSduIdx,pduInfo,bufferSizePtr)
/*
* Description : The network layer use  the  function that is provided by the upper layer 
        to copy data of received N-PDU to buffer provided by the upper layer .
*******************************************************************************/

#define CanTp_CopyTxData(txSduIdx,pduInfo,NULL_PTR,bufferSizePtr)   PduR_CanTpCopyTxData(txSduIdx,pduInfo,NULL_PTR,bufferSizePtr)
/*
* Description : The network layer use  the  function that is provided by the upper layer 
        to copy data of transmitted N-PDU from buffer provided by the upper layer  to network layer.
*******************************************************************************/
/**************************************************************************************************
* Global data types and structures
**************************************************************************************************/

 /**************************************************************************************************
* Gloable Data definitions
**************************************************************************************************/


#endif /* CANTP_CFG_H */
