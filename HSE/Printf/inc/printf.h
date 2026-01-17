/**
 *   @file    printf.h
 *
 *   @brief   printf header
 *
 *   @addtogroup printf
 *   @{
 */
/*==================================================================================================
*
*   Copyright 2019-2020 NXP
*
*   This software is owned or controlled by NXP and may only be used strictly in accordance with
*   the applicable license terms. By expressly accepting such terms or by downloading, installing,
*   activating and/or otherwise using the software, you are agreeing that you have read, and that
*   you agree to comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain, install, activate or
*   otherwise use the software.
==================================================================================================*/

#ifndef PRINTF_H
#define PRINTF_H

#include "printf_cfg.h"

#if ( 1 == PRINTF_SUPPORT )

/*=============================================================================
                       INCLUDE FILES
=============================================================================*/

/*=============================================================================
                       MACROS
=============================================================================*/


/*=============================================================================
                       ENUMS
=============================================================================*/

/*=============================================================================
                       STRUCTURES AND OTHER TYPEDEFS
=============================================================================*/


/*=============================================================================
                      GLOBAL VARIABLE DECLARATIONS
=============================================================================*/


/*=============================================================================
                        FUNCTION PROTOTYPES
=============================================================================*/


#include <stdarg.h>
#include <stddef.h>


/**
 * Tiny printf implementation
 * You have to implement _putchar if you use printf()
 * To avoid conflicts with the regular printf() API it is overridden by macro defines
 * and internal underscore-appended functions like printf_() are used
 * \param format A string that specifies the format of the output
 * \return The number of characters that are written into the array, not counting the terminating null character
 */
#define printf printf_
int printf_(const char* format, ...);


/**
 * Tiny sprintf implementation
 * Due to security reasons (buffer overflow) YOU SHOULD CONSIDER USING (V)SNPRINTF INSTEAD!
 * \param buffer A pointer to the buffer where to store the formatted string. MUST be big enough to store the output!
 * \param format A string that specifies the format of the output
 * \return The number of characters that are WRITTEN into the buffer, not counting the terminating null character
 */
#define sprintf sprintf_
int sprintf_(char* buffer, const char* format, ...);


/**
 * Tiny snprintf/vsnprintf implementation
 * \param buffer A pointer to the buffer where to store the formatted string
 * \param count The maximum number of characters to store in the buffer, including a terminating null character
 * \param format A string that specifies the format of the output
 * \param va A value identifying a variable arguments list
 * \return The number of characters that COULD have been written into the buffer, not counting the terminating
 *         null character. A value equal or larger than count indicates truncation. Only when the returned value
 *         is non-negative and less than count, the string has been completely written.
 */
#define snprintf  snprintf_
#define vsnprintf vsnprintf_
int  snprintf_(char* buffer, size_t count, const char* format, ...);
int vsnprintf_(char* buffer, size_t count, const char* format, va_list va);


/**
 * Tiny vprintf implementation
 * \param format A string that specifies the format of the output
 * \param va A value identifying a variable arguments list
 * \return The number of characters that are WRITTEN into the buffer, not counting the terminating null character
 */
#define vprintf vprintf_
int vprintf_(const char* format, va_list va);


/**
 * printf with output function
 * You may use this as dynamic alternative to printf() with its fixed _putchar() output
 * \param out An output function which takes one character and an argument pointer
 * \param arg An argument pointer for user data passed to output function
 * \param format A string that specifies the format of the output
 * \return The number of characters that are sent to the output function, not counting the terminating null character
 */
int fctprintf(void (*out)(char character, void* arg), void* arg, const char* format, ...);

#if 0
#define HSE_LIB_BKPT      __asm("BKPT #0")
#else
#define HSE_LIB_BKPT
#endif

#define PRINTF printf_
#define printf printf_

//#define fprintf printf_

#define LOGP( format )      PRINTF( "\r\n " format " \r\n" )
#define LOGD( tag , format, ... ) PRINTF( "\r\n * %s , FUNC : %s * \r\n * "format" * \r\n", tag, __func__, ##__VA_ARGS__)
#define LOGI( tag , format, ... ) PRINTF( "\r\n * %s , INFO : "format" ---\r\n * ", tag, ##__VA_ARGS__)
#define LOGW( tag , format, ... ) PRINTF( "\r\n * %s , WARNING : "format" ---\r\n * ", tag,  ##__VA_ARGS__)
#define LOGE( tag , format, ... ) PRINTF( "\r\n * %s , FILE : "__FILE__" , LINE: %d , FUNC : %s * \r\n * ERROR : "format" * \r\n", tag, __LINE__, __func__, ##__VA_ARGS__)

#define _TRY_START      \
do  \
{

#define _TRY_END        \
}while(0)

#if 1
#define _THROW_DIFF( val , ret )    \
    if( val != ret )  \
    {   \
        LOGE("throw diff", "return : %0x", ret);    \
        break;\
    }

#define _THROW_EQUAL( val , ret )    \
    if( val == ret )  \
    {   \
        LOGE("throw equal", "return : %0x", ret);    \
        break;\
    }
#else
#define _THROW_DIFF( val , ret )    \
    if( val != ret )  \
    {   \
        LOGD("throw diff", "return : %0x", ret);    \
        HSE_LIB_BKPT;      \
        break;\
    }

#define _THROW_EQUAL( val , ret )    \
    if( val == ret )  \
    {   \
        LOGD("throw equal", "return : %0x", ret);    \
        HSE_LIB_BKPT;      \
        break;\
    }
#endif

#else

#define PRINTF (void)

#define LOGP( format )      PRINTF( )
#define LOGD( tag , format, ... ) PRINTF( )
#define LOGI( tag , format, ... ) PRINTF( )
#define LOGW( tag , format, ... ) PRINTF( )
#define LOGE( tag , format, ... ) PRINTF( )

#define _TRY_START      \
do  \
{

#define _TRY_END        \
}while(0)


#define _THROW_DIFF( val , ret )    \
    if( val != ret )  \
    {   \
        ;    \
        break;\
    }

#define _THROW_EQUAL( val , ret )    \
    if( val == ret )  \
    {   \
        ;    \
        break;\
    }

#endif /* PRINTF_SUPPORT */



#endif /* PRINTF_H */

