/*
************************************************************************************************
*   File Name       :Types.h
************************************************************************************************
*   Description     :This is common type define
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
 #include <stdint.h>
// #include "system_ac7803x.h"

#ifndef TYPES_H
#define TYPES_H

#ifndef TRUE
   #define TRUE   1
#endif

#ifndef FALSE
   #define FALSE  0
#endif

#ifndef GL_TRUE
   #define GL_TRUE   1
#endif

#ifndef GL_FALSE
   #define GL_FALSE  0
#endif

#define GL_E_OK        0u
#define GL_E_NOT_OK    1u 

#define E_OK        0u
#define E_NOT_OK    1u 

#define GL_NULL                   ((void *) 0)
	
/*NULL_PTR define with a void pointer to zero definition*/
#ifndef NULL_PTR
   #define NULL_PTR  0
#endif

#define STD_ON       1u                                       
#define STD_OFF      0u

/*_STATIC_ define for abstraction of compiler keyword static*/
#define STATIC       static
	
/*!< global interrupt control */
#define GL_DISABLE_INTERRUPT   DisableInterrupts       
#define GL_ENABLE_INTERRUPT    EnableInterrupts 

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

typedef uint8_t                            GLBOOL;     /*        TRUE .. FALSE           */

typedef int8_t                             GLSINT8;    /*        -128 .. +127            */
typedef uint8_t                            GLUINT8;    /*           0 .. 255             */
typedef int16_t                            GLSINT16;   /*      -32768 .. +32767          */
typedef uint16_t                           GLUINT16;   /*           0 .. 65535           */
typedef int32_t                            GLSINT32;   /* -2147483648 .. +2147483647     */
typedef uint32_t                           GLUINT32;   /*           0 .. 4294967295      */  

typedef GLUINT8 GL_ReturnType;

/* compose from byte stream a 32 bit data */
#define GLMake32Bit(hiHiByte,hiLoByte,loHiByte,loLoByte)           ((GLUINT32)((((GLUINT32)(hiHiByte))<<24)| \
                                                                     (((GLUINT32)(hiLoByte))<<16)| \
                                                                     (((GLUINT32)(loHiByte))<<8) | \
                                                                     ((GLUINT32)(loLoByte))))
																																		 
#define GLGetHiByte(data)                                          ((GLUINT8)(((GLUINT16)(data))>>8))
#define GLGetLoByte(data)                                          ((GLUINT8)(data))


/* decompose 32 bit data in byte stream */
#define GLGetHiHiByte(data)                                        ((GLUINT8)(((GLUINT32)(data))>>24))
#define GLGetHiLoByte(data)                                        ((GLUINT8)(((GLUINT32)(data))>>16))
#define GLGetLoHiByte(data)                                        ((GLUINT8)(((GLUINT32)(data))>>8))
#define GLGetLoLoByte(data)                                        ((GLUINT8)(data))
#endif  /* TYPES_H */
