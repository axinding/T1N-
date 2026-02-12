/*
 * AppDcm_Security.c
 *
 *  Created on: 2020?3?24?
 *      Author: terry
 */

#include <stdlib.h>
#include "AppDcm_Common.h"


/* For 0x27 */
#define  SecurityLevel1_Hanle       0u
#define  SecurityLevel61_Hanle      1u

#define L1_TOPBIT               0x8000
#define L1_POLYNOM_1            0x8408
#define L1_POLYNOM_2            0x8025
#define L1_BITMASK              0x0080
#define L1_INITIAL_REMINDER     0xFFFE
#define L1_MSG_LEN              2 

#define L61_TOPBIT               0x8000
#define L61_POLYNOM_1            0x2346
#define L61_POLYNOM_2            0x8752
#define L61_BITMASK              0x0080
#define L61_INITIAL_REMINDER     0xFFFE
#define L61_MSG_LEN              2


/* For 0x27 */
//static GLUINT8 gSecuritySeedL1[2]={0x01,0x02};
//static GLUINT8 gSecurityKeyL1[2]={0x01,0x02};
static GLUINT8 gSecuritySeedL1[2]={0x01,0x02};
static GLUINT8 gSecurityKeyL1[2]={0x01,0x02};

static GLUINT8 gSecuritySeedL61[2]={0x01,0x02};
static GLUINT8 gSecurityKeyL61[2]={0x01,0x02};



#if(DCM_SERVICE_27_ENABLED==STD_ON)
static void CalculateKeyL1(void);
static void CalculateKeyL61(void);



/******************************************************************************
* Name         :App_GetSeed_L1
* Called by    :Dcm
* Preconditions:Dcm_MsgContextType* pMsgContext
* Parameters   :N/A
* Return code  :N/A
* Description  :N/A
*
******************************************************************************/
void App_GetSeed_L1(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[1]=pMsgContext->reqData[1];

  gSecuritySeedL1[0]=(GLUINT8)rand();
  gSecuritySeedL1[1]=(GLUINT8)rand();

  for(i=0;i<gDcmDspSecurityRow[SecurityLevel1_Hanle].DcmDspSecuritySeedSize;i++)
  {
    /* add user code here ,generate App Seed */
    gMsgContextType.resData[2+i]=gSecuritySeedL1[i];
  }
  pMsgContext->resDataLen=gDcmDspSecurityRow[0].DcmDspSecuritySeedSize+2;
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_CompareKey_L1
* Called by    :Dcm
* Preconditions:Dcm_MsgContextType* pMsgContext
* Parameters   :N/A
* Return code  :N/A
* Description  :N/A
*
******************************************************************************/
void App_CompareKey_L1(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i,temp=0;

  CalculateKeyL1();
  for(i=0;i<gDcmDspSecurityRow[SecurityLevel1_Hanle].DcmDspSecurityKeySize;i++)
  {
    /* add user code here ,check key according App Seed */
    if(pMsgContext->reqData[2+i]!=gSecurityKeyL1[i])
    {
      temp++;
      i= gDcmDspSecurityRow[0].DcmDspSecurityKeySize;
    }
    else
    {

    }
  }

  if(temp==0)
  {
    DsdInternal_SecurityAccessKeyCompared(DCM_SEC_LEV_L1,KEY_IS_VALID);
    pMsgContext->resDataLen=2;
    DsdInternal_ProcessingDone(pMsgContext);
  }
  else
  {
    DsdInternal_SecurityAccessKeyCompared(DCM_SEC_LEV_L1,KEY_IS_NOT_VALID);
    DsdInternal_SetNegResponse(pMsgContext,DCM_E_INVALIDKEY);
  }
}


/******************************************************************************
* Name         :App_GetSeed_L61
* Called by    :Dcm
* Preconditions:Dcm_MsgContextType* pMsgContext
* Parameters   :N/A
* Return code  :N/A
* Description  :N/A
*
******************************************************************************/
void App_GetSeed_L61(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i;
  pMsgContext->resData[1]=pMsgContext->reqData[1];

  gSecuritySeedL61[0]=(GLUINT8)rand();
  gSecuritySeedL61[1]=(GLUINT8)rand();  

  for(i=0;i<gDcmDspSecurityRow[SecurityLevel61_Hanle].DcmDspSecuritySeedSize;i++)
  {
    /* add user code here ,generate App Seed */
    gMsgContextType.resData[2+i]=gSecuritySeedL61[i];
  }
  pMsgContext->resDataLen=gDcmDspSecurityRow[SecurityLevel61_Hanle].DcmDspSecuritySeedSize+2;
  DsdInternal_ProcessingDone(pMsgContext);
}

/******************************************************************************
* Name         :App_CompareKey_L61
* Called by    :Dcm
* Preconditions:Dcm_MsgContextType* pMsgContext
* Parameters   :N/A
* Return code  :N/A
* Description  :N/A
*
******************************************************************************/
void App_CompareKey_L61(Dcm_MsgContextType* pMsgContext)
{
  GLUINT8 i,temp=0;

  CalculateKeyL61();
  for(i=0;i<gDcmDspSecurityRow[SecurityLevel61_Hanle].DcmDspSecurityKeySize;i++)
  {
    /* add user code here ,check key according App Seed */
    if(pMsgContext->reqData[2+i]!=gSecurityKeyL61[i])
    {
      temp++;
      i= gDcmDspSecurityRow[SecurityLevel61_Hanle].DcmDspSecurityKeySize;
    }
    else
    {

    }
  }

  if(temp==0)
  {
    DsdInternal_SecurityAccessKeyCompared(DCM_SEC_LEV_L61,KEY_IS_VALID);
    pMsgContext->resDataLen=2;
    DsdInternal_ProcessingDone(pMsgContext);
  }
  else
  {
    DsdInternal_SecurityAccessKeyCompared(DCM_SEC_LEV_L61,KEY_IS_NOT_VALID);
    DsdInternal_SetNegResponse(pMsgContext,DCM_E_INVALIDKEY);
  }
}

/******************************************************************************
* Name         :GetKey
* Called by    :
* Preconditions:
* Parameters   :N/A
* Return code  :N/A
* Description  :N/A
*
******************************************************************************/
static void CalculateKeyL1(void)
{
  GLUINT8  bSeed[2];
  GLUINT16 remainder;
  GLUINT8  n;
  GLUINT8  i;
  
  bSeed[0]= gSecuritySeedL1[0];
  bSeed[1]= gSecuritySeedL1[1];
  
  remainder = L1_INITIAL_REMINDER;
  
  for(n=0;n<L1_MSG_LEN;n++)
  {
    /* Bring the next byte into the remainder */
    remainder^= ((bSeed[n])<<8);
    
    /* Perform modulo-2 division, a bit at a time */
    for(i=0;i<8;i++)
    {
      /* Try to divide the current data bit. */
      if(remainder & L1_TOPBIT)  //0x8000
      {
        if(remainder & L1_BITMASK)  //0x0080
        {
          remainder = (remainder<<1)^L1_POLYNOM_1; //0x4632
        }
        else
        {
          remainder = (remainder<<1)^L1_POLYNOM_2; //0x8752
        }      
      }
      else
      {
        remainder = (remainder<<1);
      }      
    }  
  }    
  /* The final remainder is the key */
  gSecurityKeyL1[0]=(GLUINT8)(remainder>>8);
  gSecurityKeyL1[1]=(GLUINT8)remainder; 
}

/******************************************************************************
* Name         :GetKey
* Called by    :
* Preconditions:
* Parameters   :N/A
* Return code  :N/A
* Description  :N/A
*
******************************************************************************/
static void CalculateKeyL61(void)
{
  GLUINT8  bSeed[2];
  GLUINT16 remainder;
  GLUINT8  n;
  GLUINT8  i;
  
  bSeed[0]= gSecuritySeedL61[0];
  bSeed[1]= gSecuritySeedL61[1];
  
  remainder = L61_INITIAL_REMINDER;
  
  for(n=0;n<L61_MSG_LEN;n++)
  {
    /* Bring the next byte into the remainder */
    remainder^= ((bSeed[n])<<8);
    
    /* Perform modulo-2 division, a bit at a time */
    for(i=0;i<8;i++)
    {
      /* Try to divide the current data bit. */
      if(remainder & L61_TOPBIT)  //0x8000
      {
        if(remainder & L61_BITMASK)  //0x0080
        {
          remainder = (remainder<<1)^L61_POLYNOM_1; //0x2346
        }
        else
        {
          remainder = (remainder<<1)^L61_POLYNOM_2; //0x8752
        }      
      }
      else
      {
        remainder = (remainder<<1);
      }      
    }  
  }    
  /* The final remainder is the key */
  gSecurityKeyL61[0]=(GLUINT8)(remainder>>8);
  gSecurityKeyL61[1]=(GLUINT8)remainder;  
}


#endif

