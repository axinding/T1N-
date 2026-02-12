

/*
************************************************************************************************
*   File Name       :mbb.c
************************************************************************************************
*   Description     :This is the .c file for timer management.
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
#include "DAL_mbb.h"
#include "common.h"

/**********************************************************************************************************************
 * MACRO DEFINITION 
 *********************************************************************************************************************/ 
#define MBB_X_INVALID_STATE         0x00//0b00000000 
#define MBB_X_AUTO_STATE            0x00//0b00000000
#define MBB_X_MAN_STATE             0x00//0b00000000
#define MBB_X_ALL_ACTIVE_STATE      0x03//0b00000011


#define MBB_Y_INVALID_STATE         0xFF//0b11111111  
#define MBB_Y_INVALID_INDEX         0xff 
#define MBB_Y_INDEX_MAX             9U 
 
/**************************************************************************************************
 * Data declarations
 **************************************************************************************************/
static const uint8_t MbbYHallValidTable[MBB_Y_INDEX_MAX] =
{ 
    0x01,/*dn_dn*/
    0x02,   /*dn*/
    0x3,   /*dn & dn_dn*/
    0x4,   /*cent*/
    0x6,   /*cent & dn*/
    0x8,   /*up*/
    0x0c,   /*cent & up*/
    0x10,   /*up_up*/
    0x18    /*up & up_up  */
};

  
/* Table for valid transitions from old value to new value*/
/* The value 0b11111111 is used for indicating no valid value for that position*/
static const uint8_t MbbYHallValidTransTable[MBB_Y_INDEX_MAX][3U] =
{
    /*Valid transitions for old value*/
    { 0x01, 0x03, 0xff},  /*0b00000001*/
    { 0x02, 0x03, 0x06},  /*0b00000010*/
    { 0x03, 0x01, 0x02},  /*0b00000011*/
    { 0x04, 0x06, 0x0c},  /*0b00000100*/
    { 0x06, 0x02, 0x04},  /*0b00000110*/
    { 0x08, 0x0c, 0x18},  /*0b00001000*/
    { 0x0c, 0x04, 0x08},  /*0b00001100*/
    { 0x10, 0x18, 0xff},  /*0b00010000*/
    { 0x18, 0x10, 0x08}   /*0b00011000*/
};

static const uint8_t MbbYHallUnstableTable[4U] =
{
    /*Valid transitions for old value*/
    0x03,  /*0b00000011*/
    0x06,  /*0b00000110*/
    0x0c,  /*0b00001100*/
    0x18   /*0b00011000*/
}; 

static uint8_t MbbErrDataX[20U] ; 
static uint8_t MbbErrCntX = (uint8_t)0U; 
static uint8_t MbbErrDataY[20U] ;
static uint8_t MbbErrCntY = (uint8_t)0U;



// 获取Y位置索引
static uint8_t mbb_get_y_pos_valid_index(uint8_t state)
{
    uint8_t i;
    uint8_t index = MBB_Y_INVALID_INDEX;

    for (i = (uint8_t)0U; i < MBB_Y_INDEX_MAX; i++)
    {
        if (state == MbbYHallValidTable[i])
        {
            index = i;
            break;
        }
    }

    return index;
}

// 检查Y值是否有效
static uint8_t mbb_is_y_trans_valid(uint8_t oldIndex, uint8_t newState)
{
    uint8_t i;

    if (oldIndex == MBB_Y_INVALID_INDEX)
    {
        oldIndex = mbb_get_y_pos_valid_index(newState); // 获取Y位置索引
    }
    else
    {
    /* Do Nothing */
    }

    for (i= (uint8_t)0U; i < 3U; i++)
    {
        if(MbbYHallValidTransTable[oldIndex][i] != MBB_Y_INVALID_STATE  /* For UPUP and DNDN state */
            && MbbYHallValidTransTable[oldIndex][i] == newState)
        {
            return ZK_SUCCESS;
        }
    }      
    return ZK_ERROR;
}

// 检查Y值是否处于不稳定状态
static uint8_t mbb_is_y_pos_unstable(uint8_t state)
{
    uint8_t i;
    uint8_t returnVal = ZK_ERROR;

    for (i= (uint8_t)0U; i < (sizeof(MbbYHallUnstableTable)/sizeof(*(MbbYHallUnstableTable))); i++)
    {
        if (state == MbbYHallUnstableTable[i])
        {
            returnVal = ZK_SUCCESS;
            break;
        }
    }
    return returnVal;
}

//存储可疑的X数据
static void mbb_store_x_suspect_data(uint8_t state)
{
    (void)MbbErrDataX[0]; // 用于消警告

    if(MbbErrCntX < 20)
    {      
        MbbErrDataX[MbbErrCntX] = state; /* Store the suspisiousXData */
        MbbErrCntX = MbbErrCntX + 1;
    }
    else
    {
    }
}

// 存储可疑的Y数据
static void mbb_store_y_suspect_data(uint8_t state)
{
    (void)MbbErrDataY[0]; // 用于消警告

    /* If invalid data store for diagnose */      
    if(MbbErrCntY < 20)
    {      
        MbbErrDataY[MbbErrCntY] = state; /* Store the suspisiousXData */
        MbbErrCntY = MbbErrCntY + 1;
    }
    else
    {
    } 
}




/***************************************************************************************************
 * Function Name:    mbb_validate_hall_state
 * 
 * Description:      This function validates the Hall sensor state according to the "Make Before Brake" principle.
 * 
 * Input parameter:  state.
 *  
 * Output parameter: valid_state_x:
 *                   valid_state_y
 *  
 * Return value:     ZK_ERROR: Validation unsuccessful
 *                   ZK_SUCCESS:     Validation successful
 **************************************************************************************************/
uint8_t mbb_validate_hall_state(const uint8_t state, uint8_t *valid_state_x, uint8_t *valid_state_y)
{
    static uint8_t oldPosIndexY = MBB_Y_INVALID_INDEX;

    uint8_t posIndexY = MBB_Y_INVALID_INDEX;   

    static uint8_t currentValidYState= (uint8_t)0U;
    static uint8_t currentValidXState= (uint8_t)0U;
        
    uint8_t returnValX = ZK_ERROR;
    uint8_t returnValY = ZK_ERROR;

    uint8_t returnVal = ZK_ERROR;

    uint8_t stateX= (uint8_t)0U; /* AUTO and MAN bits  */
    uint8_t stateY= (uint8_t)0U; /* UpUp Up Cent Dn DnDn bits */ 

    stateX = (state >> 5U) & 0x3U; /* Get AUTO and MAN bits in the rightmost position */
    stateY = state & 0x1fU;        /* Get AUTO and MAN bits in the rightmost position */

    if(stateX == MBB_X_INVALID_STATE) /* Invalid X reading */
    {     
        mbb_store_x_suspect_data(state);  //存储可疑的X数据 
    }  
    else
    {     
        returnValX = ZK_SUCCESS;
        if(stateX != MBB_X_ALL_ACTIVE_STATE) /* Check if between Man and Auto*/
        {
            if(currentValidXState != stateX) /* X position changed*/
            {
                if(stateY == 0x4U) /* Must be in center to change state*/
                {
                    currentValidXState = stateX; /* Valid X transition */
                }
            }
        }
        else /*Unstable X reading*/
        {
            if(stateY != 0x4U) /* only valid when in center*/
            {
                returnValX = ZK_ERROR;
            }
        }    

        posIndexY = mbb_get_y_pos_valid_index(stateY); // 获取Y位置索引
            
        if(posIndexY == MBB_Y_INVALID_INDEX) /* Valid Y reading */
        {
            mbb_store_y_suspect_data(state); // 存储可疑的Y数据   
        }
        else
        {      
            /**/           
            if(ZK_SUCCESS == mbb_is_y_trans_valid(oldPosIndexY, stateY)) // 检查Y值是否有效  /* Valid Y transition */
            {
                returnValY = ZK_SUCCESS;
                if(mbb_is_y_pos_unstable(stateY) == ZK_ERROR)  // 检查Y值是否处于不稳定状态 /* Stable state */
                {
                    currentValidYState = stateY;          
                }
                else
                {
                    
                }
            }
            oldPosIndexY = posIndexY; /*Add <7th,Dec,2017> for mbb issue*/         
        }  
    }

    *valid_state_x = currentValidXState;
    *valid_state_y = currentValidYState;

    if ((returnValX == ZK_SUCCESS) && (returnValY == ZK_SUCCESS))
    {
        returnVal = ZK_SUCCESS;  
    }
    else
    {
        returnVal = ZK_ERROR;
    }
    
    return returnVal;
}



