/****************************************************************************
* Project               :   HseLib_TemplateProject_Rtd300
* Filename              :   HsePort_Mutex.h
* Origin Date           :   Aug 1, 2023
* Version               :   X.X.X
* Compiler              :   
* Target                :   
* Notes                 : 
* Author                :   nxf55009
*
*   (c) Copyright 2020 NXP Semiconductors
*   All Rights Reserved.
*
*   NXP Confidential. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
*************** INTERFACE CHANGE LIST ****************************************/
/*************** HEADER REVISION LOG *****************************************
*      Date          Version     Author         Description 
*  Aug 1, 2023			1.0		nxf55009 
*
*****************************************************************************/
/** @file 
 *  @brief This module : HsePort_Mutex.h
 * 
 *  This is the header file for the definition :
 */
#ifndef PORTING_INC_HSEPORT_MUTEX_H_
#define PORTING_INC_HSEPORT_MUTEX_H_

#ifdef __cplusplus
extern "C"{
#endif


/* HSE GPR reg 3
 * Secure BAF and HSE FW updates status bits on HSE GPR Register 3 (0x4039C028) in HSE RM Rev 2.0
 * check if the Secure BAF and HSE FW reading or writing Flash
 * After the HSE service is executed, the HSE may continue to occupy the flash and put a lock on the flash,
 * automatically unlocked when unoccupied.
 *
 * The M7 core cannot read the PFCBLK_SSPELOCK/PFCBLK_SPELOCK of the flash controller
 * to get the real status of flash lock.
 * */
#define HSE_GPR_3_ADDR          (0x4039C028u)

#define HSE_READ_BLOCK_UTEST    ( ((uint32_t)(((uint32_t)(1)) << 16)) )
#define HSE_READ_BLOCK_0        ( ((uint32_t)(((uint32_t)(1)) << 17)) )
#define HSE_READ_BLOCK_1        ( ((uint32_t)(((uint32_t)(1)) << 18)) )
#define HSE_READ_BLOCK_2        ( ((uint32_t)(((uint32_t)(1)) << 19)) )
#define HSE_READ_BLOCK_3        ( ((uint32_t)(((uint32_t)(1)) << 20)) )
#define HSE_READ_BLOCK_4        ( ((uint32_t)(((uint32_t)(1)) << 21)) )
#define HSE_READ_BLOCK_LOCK     ( HSE_READ_BLOCK_UTEST | HSE_READ_BLOCK_0 | HSE_READ_BLOCK_1 | HSE_READ_BLOCK_2 | HSE_READ_BLOCK_3 | HSE_READ_BLOCK_4 )

#define HSE_WRITE_BLOCK_UTEST   ( ((uint32_t)(((uint32_t)(1)) << 24)) )
#define HSE_WRITE_BLOCK_0       ( ((uint32_t)(((uint32_t)(1)) << 25)) )
#define HSE_WRITE_BLOCK_1       ( ((uint32_t)(((uint32_t)(1)) << 26)) )
#define HSE_WRITE_BLOCK_2       ( ((uint32_t)(((uint32_t)(1)) << 27)) )
#define HSE_WRITE_BLOCK_3       ( ((uint32_t)(((uint32_t)(1)) << 28)) )
#define HSE_WRITE_BLOCK_4       ( ((uint32_t)(((uint32_t)(1)) << 29)) )
#define HSE_WRITE_BLOCK_LOCK    ( HSE_WRITE_BLOCK_UTEST | HSE_WRITE_BLOCK_0 | HSE_WRITE_BLOCK_1 | HSE_WRITE_BLOCK_2 | HSE_WRITE_BLOCK_3 | HSE_WRITE_BLOCK_4 )

#define HSE_FLASH_LOCK          ( HSE_READ_BLOCK_LOCK | HSE_WRITE_BLOCK_LOCK )

#define HSE_FLASH_BLOCK_UTEST   (1u)
#define HSE_FLASH_BLOCK_0       (2u)
#define HSE_FLASH_BLOCK_1       (3u)
#define HSE_FLASH_BLOCK_2       (4u)

#define HSE_FLASH_BLOCK_3       (5u)
#define HSE_FLASH_BLOCK_4       (6u)
#define HSE_FLASH_BLOCK_ERROR   (7u)

#define HSE_FLASH_CHECK         (0u)
#define C40_FLASH_CHECK         (1u)

bool HsePort_Mutex_CheckHseFlashLock(uint32_t TargetAddress, uint32_t Length);
bool HsePort_Mutex_CheckHseFlashStatus(void);
bool HsePort_Mutex_CheckFlashStatus(uint32_t CheckObject);



#ifdef __cplusplus
}
#endif

#endif /* PORTING_INC_HSEPORT_MUTEX_H_ */
/** @} */
