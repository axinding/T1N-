/*
************************************************************************************************
*   File Name       :CanTp_PBcfg.c
************************************************************************************************
*   Description     :This file contains the post-build time configurable parameters of CanTp module. 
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

/* -----------------------------------------------------------------------------
    &&&~ Include files
 ----------------------------------------------------------------------------- */
#include "CanTp.h"
#include "CanTp_Cfg.h"

/* -----------------------------------------------------------------------------
    &&&~ CanTp Overall (ROM)
 ----------------------------------------------------------------------------- */
/* Struct to hold the complete CanTp-configuration */

const CanTp_RxNsduCfgType CanTp_RxNsduCfg[];
const CanTp_TxNsduCfgType CanTp_TxNsduCfg[];
const CanTp_RxPduMapType CanTp_RxPduMap[];
const CanTp_CfgType CanTp_Cfg = 
{
    CanTp_RxNsduCfg /* Pointer to RxNsdu-cfg-table */, 
    CanTp_TxNsduCfg /* Pointer to TxNsdu-cfg-table */, 
    CanTp_RxPduMap /* Extended SDU indirection table */,  
    2 /*  NumCanTpRxSduId */,
    1 /*  NumCanTpTxSduId */,   
};

/* -----------------------------------------------------------------------------
    &&&~ RxNsdu (ROM)
 ----------------------------------------------------------------------------- */

const CanTp_RxNsduCfgType CanTp_RxNsduCfg[] = 
{
  /*Channel 0:Functional & Standars addressing*/
    {
        0 /* CANTP_RXNSDU_ID; to    PduR */, 
        0 /* CANTP_RXNPDU_ID; from  CanIf */, 
        0  /* CANTP_TXFC_NPDU_ID; to CanIf */, 
        1 /* CANTP_DL */, 
        70 /* CANTP_NAR */, 
        70 /* CANTP_NBR (N_Br+N_Ar) < 0.9*N_Bs*/, 
        150 /* CANTP_NCR */, 
        CANTP_ON /* CANTP_PADDING_ACTIVATION */, 
        CANTP_PHYSICAL /* CANTP_TA_TYPE */, 
        CANTP_STANDARD /* CANTP_ADDRESSING_FORMAT */,  
        0 /* CANTP_BS */, 
        20 /* CANTP_STMIN */, 
        0 /* CANTP_WFTMAX */, 
        CANTP_UNUSED /* CANTP_RX_NAE */,
        CANTP_UNUSED /* CANTP_RX_NSA */, 
        CANTP_UNUSED /* CANTP_RX_NTA */, 
    } /* Channel 0 */, 
  /*Channel 1:Phsical & Standars addressing*/
    { 
        1 /* CANTP_RXNSDU_ID; to    PduR */, 
        1 /* CANTP_RXNPDU_ID; from  CanIf */, 
        CANTP_UNUSED /* CANTP_TXFC_NPDU_ID; to CanIf */, 
        1 /* CANTP_DL */, 
        20 /* CANTP_NAR */, 
        0 /* CANTP_NBR */, 
        150 /* CANTP_NCR */,    
        CANTP_ON /* CANTP_PADDING_ACTIVATION */, 
        CANTP_FUNCTIONAL /* CANTP_TA_TYPE */, 
        CANTP_STANDARD /* CANTP_ADDRESSING_FORMAT */, 
        0 /* CANTP_BS */, 
        10 /* CANTP_STMIN */, 
        0 /* CANTP_WFTMAX */, 
        CANTP_UNUSED /* CANTP_RX_NAE */,
        CANTP_UNUSED /* CANTP_RX_NSA */, 
        CANTP_UNUSED /* CANTP_RX_NTA */, 
    }, /* Channel 1 */
};


/* -----------------------------------------------------------------------------
    &&&~ TxNsdu (ROM)
 ----------------------------------------------------------------------------- */

const CanTp_TxNsduCfgType CanTp_TxNsduCfg[] = 
{
  /*Channel 0:Phsical & Standars addressing,maped Rx channel:0&1*/
    {
        0 /* CANTP_TXNSDU_ID;  from PduR */, 
        0 /* CANTP_TXNPDU_ID; to CanIf */, 
        0 /* CANTP_RXFC_NPDU_ID; from CanIf */,
        1 /* CANTP_DL */, 
        70 /* CANTP_NAS */, 
        150 /* CANTP_NBS */, 
        70 /* CANTP_NCS */,  
        CANTP_ON /* CANTP_PADDING_ACTIVATION */, 
        CANTP_PHYSICAL /* CANTP_TA_TYPE */, 
        CANTP_STANDARD /* CANTP_ADDRESSING_FORMAT */,  
        CANTP_UNUSED /* CANTP_TX_NAE */,
        CANTP_UNUSED /* CANTP_TX_NSA */, 
        CANTP_UNUSED /* CANTP_TX_NTA */, 
    }, /* Channel 0 */
};


/* -----------------------------------------------------------------------------
    &&&~ RxPdu mapping table
 ----------------------------------------------------------------------------- */

const CanTp_RxPduMapType CanTp_RxPduMap[] = 
{
    {
        0,  /*RxSduIdx*/
        0   /*TxSduIdx*/
    }, 
  
    {
        1,  /*RxSduIdx*/
        0   /*TxSduIdx*/
    },
};
