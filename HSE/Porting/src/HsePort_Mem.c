/*******************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HsePort_Mem.c
* Origin Date           :   Jan 9, 2024
* Version               :   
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
*****************************************************************************/
/*************** SOURCE REVISION LOG *****************************************
*
*      Date          Version     Author         Description 
*  Jan 9, 2024			1.0		nxf55009 
*
*******************************************************************************/
/** @file 
 *  @brief This module : HsePort_Mem.c
 */

#ifdef __cplusplus
extern "C"{
#endif


#include "HsePort_Mem.h"

#include "OsIf_Internal.h"
#include "C40_Ip.h"
#include "Cache_Ip.h"

#define DCACHE_CCR_EN_MASK             ((uint32)1U << 16U)

typedef struct
{
    bool        isInit ;

    uint32_t    ItcmStart;
    uint32_t    ItcmEnd;

    uint32_t    DtcmStart;
    uint32_t    DtcmEnd;

    uint32_t    RamStart;
    uint32_t    RamEnd;

    uint32_t    RamCacheableStart;
    uint32_t    RamCacheableEnd;

    uint32_t    RamNonCacheableStart;
    uint32_t    RamNonCacheableEnd;

    uint32_t    RamShareableStart;
    uint32_t    RamShareableEnd;
} hsePort_MemCfg_t;

static hsePort_MemCfg_t gsHseMemCfg;

#if ((C40_IP_SW_MAJOR_VERSION_H == 4) && \
     (C40_IP_SW_MINOR_VERSION_H == 0) && \
     (C40_IP_SW_PATCH_VERSION_H == 0) \
    )

extern uint32_t __INT_ITCM_START;
extern uint32_t __INT_ITCM_END;

extern uint32_t __INT_DTCM_START;
extern uint32_t __INT_DTCM_END;

extern uint32_t __INT_SRAM_START;
extern uint32_t __INT_SRAM_END;

extern uint32_t __RAM_CACHEABLE_START;
//extern uint32_t __RAM_CACHEABLE_END;
extern uint32_t __RAM_CACHEABLE_SIZE;

extern uint32_t __RAM_NO_CACHEABLE_START;
//extern uint32_t __RAM_NO_CACHEABLE_END;
extern uint32_t __RAM_NO_CACHEABLE_SIZE;

extern uint32_t __RAM_SHAREABLE_START;
//extern uint32_t __RAM_SHAREABLE_END;
extern uint32_t __RAM_SHAREABLE_SIZE;

#elif ((C40_IP_SW_MAJOR_VERSION_H == 3) && \
       (C40_IP_SW_MINOR_VERSION_H == 0) && \
       (C40_IP_SW_PATCH_VERSION_H == 0) \
    )

extern uint32_t __INT_ITCM_START;
extern uint32_t __INT_ITCM_END;

extern uint32_t __INT_DTCM_START;
extern uint32_t __INT_DTCM_END;

extern uint32_t __INT_SRAM_START;
extern uint32_t __INT_SRAM_END;

extern uint32_t __RAM_CACHEABLE_START;
extern uint32_t __RAM_CACHEABLE_END;

extern uint32_t __RAM_NO_CACHEABLE_START;
extern uint32_t __RAM_NO_CACHEABLE_END;

extern uint32_t __RAM_SHAREABLE_START;
extern uint32_t __RAM_SHAREABLE_END;

#else

#error "don't support other rtd version!"

#endif

/* Table containing ITCM Backdoor Address Offsets */
const uint32 hsePort_Mem_ItcmAddrOffset[] =
{
    /* ITCM_0 Backdoor Offset */
    0x11000000U,
    /* ITCM_1 Backdoor Offset */
    0x11400000,
    /* ITCM_2 Backdoor Offset */
    0x11800000,
    /* ITCM_3 Backdoor Offset */
    0x11C00000
};

/* Table containing DTCM Backdoor Address Offsets */
const uint32 hsePort_Mem_DtcmAddrOffset[] =
{
    /* DTCM_0 Backdoor Offset */
    0x01000000U,
    /* DTCM_1 Backdoor Offset */
    0x01400000U,
    /* DTCM_2 Backdoor Offset */
    0x01800000U,
    /* DTCM_3 Backdoor Offset */
    0x01C00000U
};


#if ((C40_IP_SW_MAJOR_VERSION_H == 4) && \
     (C40_IP_SW_MINOR_VERSION_H == 0) && \
     (C40_IP_SW_PATCH_VERSION_H == 0) \
    )

void hsePort_Mem_InitConfig(void)
{
    gsHseMemCfg.ItcmStart              =   (uint32_t)&__INT_ITCM_START                  ;
    gsHseMemCfg.ItcmEnd                =   (uint32_t)&__INT_ITCM_END                    ;

    gsHseMemCfg.DtcmStart              =   (uint32_t)&__INT_DTCM_START                  ;
    gsHseMemCfg.DtcmEnd                =   (uint32_t)&__INT_DTCM_END                    ;

    gsHseMemCfg.RamStart               =   (uint32_t)&__INT_SRAM_START                  ;
    gsHseMemCfg.RamEnd                 =   (uint32_t)&__INT_SRAM_END                    ;

    gsHseMemCfg.RamCacheableStart      =   (uint32_t)&__INT_SRAM_START                  ;
    gsHseMemCfg.RamCacheableEnd        =   (uint32_t)&__INT_SRAM_START + \
                                        (2^((uint32_t)&__RAM_CACHEABLE_SIZE))           ;

    gsHseMemCfg.RamNonCacheableStart   =   (uint32_t)&__RAM_NO_CACHEABLE_START          ;
    gsHseMemCfg.RamNonCacheableEnd     =   (uint32_t)&__RAM_NO_CACHEABLE_START + \
                                        (2^((uint32_t)&__RAM_NO_CACHEABLE_SIZE))        ;

    gsHseMemCfg.RamShareableStart      =   (uint32_t)&__RAM_SHAREABLE_START             ;
    gsHseMemCfg.RamShareableEnd        =   (uint32_t)&__RAM_SHAREABLE_START + \
                                        (2^((uint32_t)&__RAM_SHAREABLE_SIZE) )          ;


    gsHseMemCfg.isInit = true;
}

#elif ((C40_IP_SW_MAJOR_VERSION_H == 3) && \
       (C40_IP_SW_MINOR_VERSION_H == 0) && \
       (C40_IP_SW_PATCH_VERSION_H == 0) \
    )

void hsePort_Mem_InitConfig(void)
{
    gsHseMemCfg.ItcmStart              =   (uint32_t)&__INT_ITCM_START           ;
    gsHseMemCfg.ItcmEnd                =   (uint32_t)&__INT_ITCM_END             ;

    gsHseMemCfg.DtcmStart              =   (uint32_t)&__INT_DTCM_START           ;
    gsHseMemCfg.DtcmEnd                =   (uint32_t)&__INT_DTCM_END             ;

    gsHseMemCfg.RamStart               =   (uint32_t)&__INT_SRAM_START           ;
    gsHseMemCfg.RamEnd                 =   (uint32_t)&__INT_SRAM_END             ;

    gsHseMemCfg.RamCacheableStart      =   (uint32_t)&__INT_SRAM_START           ;
    gsHseMemCfg.RamCacheableEnd        =   (uint32_t)&__RAM_CACHEABLE_END        ;

    gsHseMemCfg.RamNonCacheableStart   =   (uint32_t)&__RAM_NO_CACHEABLE_START   ;
    gsHseMemCfg.RamNonCacheableEnd     =   (uint32_t)&__RAM_NO_CACHEABLE_END     ;

    gsHseMemCfg.RamShareableStart      =   (uint32_t)&__RAM_SHAREABLE_START      ;
    gsHseMemCfg.RamShareableEnd        =   (uint32_t)&__RAM_SHAREABLE_END        ;


    gsHseMemCfg.isInit = true;
}

#else

#error "don't support other rtd version!"

#endif


HOST_ADDR hsePort_Mem_AddrHandler
(
    HOST_ADDR Address
)
{
    HOST_ADDR RetVal = (uint32_t)Address;

    if( NULL == (void *)Address )
    {
        return RetVal;
    }

    if( false == gsHseMemCfg.isInit )
    {
        hsePort_Mem_InitConfig();
    }

    /* Get Core ID to determine which address offset to apply */
    uint8_t CoreId = OsIf_GetCoreID();

    /* Check if the address is in ITCM range */
    /* If CRYPTO_ITCM_ADDR_END_U32 == 0U, the device only has general TCM memory, treated as DTCM */
    if( ( gsHseMemCfg.ItcmStart < (uint32_t)Address ) && ((uint32_t)Address < gsHseMemCfg.ItcmEnd) )
    {
//        RetVal += (HOST_ADDR)(hsePort_Mem_ItcmAddrOffset[CoreId]);
        RetVal += 0;
    }
    /* Check if the address is in DTCM range */
    else if( ( gsHseMemCfg.DtcmStart < (uint32_t)Address ) && ((uint32_t)Address < gsHseMemCfg.DtcmEnd) )
    {
        RetVal += (HOST_ADDR)(hsePort_Mem_DtcmAddrOffset[CoreId]);
    }
    /* Check if the address is in sram range */
    else if( ( gsHseMemCfg.RamStart < (uint32_t)Address ) && ((uint32_t)Address < gsHseMemCfg.RamEnd) )
    {
        /* if not disable D-cache, the app core and hse-sbusys will have data sync issue! */
        if( 0 != (S32_SCB->CCR & DCACHE_CCR_EN_MASK) )
        {
            /* check if in non-cacheable / shareable range */
            if(
                  ( ( gsHseMemCfg.RamNonCacheableStart < (uint32_t)Address ) && ((uint32_t)Address < gsHseMemCfg.RamNonCacheableEnd) )
                  ||
                  ( ( gsHseMemCfg.RamShareableStart < (uint32_t)Address ) && ((uint32_t)Address < gsHseMemCfg.RamShareableEnd) )
              )
            {
                /* Do nothing - in non-cacheable / shareable range */
            }
            else
            {
                /* data sync error may occur, relocate mem space */
                while(1);
            }
        }
        else
        {
            /* Do nothing - D-cache is disable */
        }
    }
    else
    {
        /* Address is not in TCM or SRAM range */
    }

    return RetVal;
}





#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
