#ifndef _COMMON_H_
#define _COMMON_H_


#include <stdint.h>
#include "system_IM90.h"
#include <stdbool.h>



typedef uint8_t  uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;
typedef _Bool    boolean;


#define TRUE 1
#define FALSE 0



// /************************************************************************************************* 
//  *                                  开发 与 发布 区分
// ************************************************************************************************ */
#define  debug_version       0x0              // 开发版本
#define  relese_version      0x1              // 发布版本

#define  used_version        relese_version    // 使用版本


/************************************************************************************************* 
 *                                  开关中断
**************************************************************************************************/
#define ZK_Disable_Interrupts        __asm("CPSID I")        // 关中断
#define ZK_Enable_Interrupts         __asm("CPSIE I")        // 开中断

/************************************************************************************************* 
 *                                       普通 宏定义
*************************************************************************************************/
#define  ZK_TRUE              0x1    // 真
#define  ZK_FALSE             0x0    // 假

#define  ZK_SUCCESS           0x0    // 成功
#define  ZK_ERROR             0x1    // 失败

#define  ZK_CNT_MAX           200    // 计数最大限制


/************************************************************************************************* 
 *                                       DFlash地址 宏定义
*************************************************************************************************/
//app有效标志位
#define APP_VALID_FLAG_Addr           0x1001F000            // APP有效标志位地址

#define Update_Flag_Addr              0x18000000             // 更新 标志位   地址

/*******Dflash方式读写 固定地址 多个数据写在同一页**********/
#define BootAndAPPUse_Addr    0x1800F800       //存放 PgrmCounter（编程次数） PgrmAttempCounter（编程尝试次数)等 


/************************************************************************************************* 
 *                                   CAN相关 宏定义
*************************************************************************************************/
#define UDS_TX_ID_7D8      0x7D8    // 诊断对于板子 发送 id为 0x7D8
#define UDS_RX_ID_7D0      0x7D0    // 诊断对于板子 接收 id为 0x758

#define CAN_RX_ID_420      0x420    // 接收报文ID GBC   0x420
#define CAN_RX_ID_391      0x391    // 接收报文ID BCM_1 0x391
#define CAN_RX_ID_430      0x430    // 接收报文ID ICM1  0x430
#define CAN_RX_ID_503      0x503    // 接收报文ID TCUG  0x503
#define CAN_RX_ID_2E9      0x2E9    // 接收报文ID ABS   0x2E9



/************************************************************************************************* 
 *                                         eeprom 相关变量
*************************************************************************************************/
#define    ZK_DTC_SAVE_SIZE              DIAG_SAVE_SIZE             // 要存的单个DTC的大小 

#define    ZK_EEPROM_PART0_BASE_ADDRESS  0x18001000     // eeprom 块0 起始地址
#define    ZK_EEPROM_PART1_BASE_ADDRESS  0x18008000     // eeprom 块1 起始地址
#define    ZK_EEPROM_PART_SIZE           0x7000

#define    NO_OFFSET                    0x0            // 不偏移(默认使用不偏移)

#define    DTC_ID0                      0              // eeprom 块0  存DTC0的数据
#define    DTC_ID1                      1              // eeprom 块1  存DTC1的数据
#define    DTC_ID2                      2              // eeprom 块2  存DTC2的数据
#define    DTC_ID3                      3              // eeprom 块3  存DTC3的数据
#define    DTC_ID4                      4              // eeprom 块4  存DTC4的数据
#define    DTC_ID5                      5              // eeprom 块5  存DTC5的数据
#define    DTC_ID6                      6              // eeprom 块6  存DTC6的数据
#define    DTC_ID7                      7              // eeprom 块7  存DTC7的数据

#define    EcuSerialNum                 8             // 序列号
#define    VinNum                       9             // VIN码
#define    ZK_EEPROM_BLOCK_NUM          10             // eeprom 块数



/************************************************************************************************* 
 *                                         ECU 相关变量
*************************************************************************************************/
typedef struct _ECU_T{   
    uint32_t      clock;                         // 时钟频率
    uint32_t      timer_Cnt;                     // 定时器计数值
    uint16_t      wTimerIncrement;
    uint8_t       state;                         // 状态
    uint8_t       Session;                       // 当前会话
    uint8_t       Debuging;                      // 调试状态
}ECU_T; 

/************************************************************************************************* 
 *                                         采集值
*************************************************************************************************/
typedef struct _VALUE_T{   
    
    uint16_t KL30_Val;           // KL30 电压
    uint16_t Pbutton_Val;        // P按键 电压

}VALUE_T; 


/************************************************************************************************* 
 *                                          时间
************************************************************************************************ */
//各个任务定时触发，时间变量
typedef struct _TASK_TIMER_T{ 
    uint32_t       EGSM_0x1B2;                // 0x1B2报文发送任务 
    uint32_t       Diag_Timer;                 // 故障诊断任务
    uint32_t       Diag_Stamps;                 //Diag Stamps任务
    uint32_t       Hall_Timer;                 // hall激活检测任务
    uint32_t       ADC_Timer;                 // ADC button 任务
    uint32_t       LED_Timer;                   // LED任务 
    uint32_t       DiagCanTaskTimer;              //诊断接收与发送任务
    uint32_t       DiagHwTaskTimer;             // 硬件诊断任务
    uint32_t       WaitSleep_Timer;              // 等待休眠任务
    uint32_t       ApplEcuPreSleepTimer1;        // 等待休眠任务1
    uint32_t       ApplEcuPreSleepTimer2;        // 等待休眠任务2 
    uint32_t       ApplCanBusRecoveryTimer;      // bus off检测任务 
    uint32_t       TP_Timer;                  // CAN TP 层任务
    uint32_t       UDS_Timer;                 // CAN UDS 任务
    uint32_t       Eep_Timer;                 // EEPROM 周期性擦除块任务
    uint32_t       WdgTimer;                  // 周期性喂狗任务
}TASK_TIMER_T; 

/************************************************************************************************* 
 *                                   总 结构体
************************************************************************************************ */

typedef struct _APP_T{
    ECU_T ecu;
    TASK_TIMER_T TaskTimer;
    VALUE_T Value;
}APP_T;


//与BOOT中的_NEED_SAVE结构体保持一致，避免读写位置错误
typedef struct _NEED_SAVE{   
    uint8_t       PgrmCounter[1];                 // 编程次数
    uint8_t       PgrmAttempCounter[1];            // 编程尝试次数
    uint8_t       FristEepinit[2];                 // 首次编程
    uint8_t       ProgramDate[4];                 // 编程日期
    uint8_t       testnumber[16];                 // 测试数字 
}NEED_SAVE; 

extern NEED_SAVE need_save;

extern APP_T APP;

void ZK_delay_ms(uint32_t ms);
void ZK_Reset(void);






















/************************************************************************************************* 
 *                                   待整理 宏定义
*************************************************************************************************/
#define GL_E_OK        0u
#define GL_E_NOT_OK    1u 

#define E_OK           0u
#define E_NOT_OK       1u 

#define GL_NULL        ((void *) 0)
	
/*NULL_PTR define with a void pointer to zero definition*/
#ifndef NULL_PTR
    #define NULL_PTR  0
#endif

#define STD_ON       1u                                       
#define STD_OFF      0u

/* P2VAR macro for the declaration and definition of pointers in RAM, pointing to variables
   ptrtype     type of the referenced variable memclass
   memclass    classification of the pointer’s variable itself
   ptrclass    defines the classification of the pointer’s distance
 */
#define P2VAR(ptrtype, memclass, ptrclass) ptrtype*


/* FUNC macro for the declaration and definition of functions, that ensures correct syntax of function declarations
   rettype     return type of the function
   memclass    classification of the function itself*/
#define FUNC(rettype, memclass) rettype


typedef uint8_t GL_ReturnType;

///* compose from byte stream a 32 bit data */
//#define GLMake32Bit(hiHiByte,hiLoByte,loHiByte,loLoByte)           ((uint32_t)((((uint32_t)(hiHiByte))<<24)| \
//                                                                               (((uint32_t)(hiLoByte))<<16)| \
//                                                                               (((uint32_t)(loHiByte))<<8) | \
//                                                                               ((uint32_t)(loLoByte))))
//                                                                  
//																																		 
//#define GLGetHiByte(data)                                          ((uint8_t)(((uint16_t)(data))>>8))
//#define GLGetLoByte(data)                                          ((uint8_t)(data))

///* decompose 32 bit data in byte stream */
//#define GLGetHiHiByte(data)                                        ((uint8_t)(((uint32_t)(data))>>24))
//#define GLGetHiLoByte(data)                                        ((uint8_t)(((uint32_t)(data))>>16))
//#define GLGetLoHiByte(data)                                        ((uint8_t)(((uint32_t)(data))>>8))
//#define GLGetLoLoByte(data)                                        ((uint8_t)(data))	







#endif //_COMMON_H_

