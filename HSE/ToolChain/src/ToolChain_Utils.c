/*******************************************************************************
* Project               :   HseLib_TemplateProject
* Filename              :   ToolChain_Utils.c
* Origin Date           :   May 31, 2023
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
*      Date          Version     Author         Description 
*  May 31, 2023        1.0      nxf55009
*
*****************************************************************************/
/** @file 
 *  @brief This module : ToolChain_Utils.c 
 */

#ifdef __cplusplus
extern "C"{
#endif


#include "ToolChain_Utils.h"

void ToolChain_Utils_MemCpy(void *pavDest2, const void *pcoavSource2, uint32_t u32Length2)
{
    /* BYTE pointers */
    uint8_t *pau8Dst2 = (uint8_t *)pavDest2;
    const uint8_t *pcoau8Src2 = (const uint8_t *)pcoavSource2;

    /*Check if the pointers given as arguments are valid*/
    if((NULL != pavDest2) && (NULL != pcoavSource2))
    {
        while (u32Length2-- > 0)
        {
            *pau8Dst2++ = *pcoau8Src2++;
        }
    }
    else
    {
        /*Nothing to do, One or both arguments not valid*/
    }
}


void ToolChain_Utils_MemSet(void *pavDest3, uint8_t u8Fill3, uint32_t u32Length3)
{
    /* BYTE pointer */
    uint8_t  *pau8Dst3 = (uint8_t *)pavDest3;

    if( NULL != pau8Dst3 )
    {
        while (u32Length3-- > 0)
        {
            *pau8Dst3++ = u8Fill3 ;
        }
    }
    else
    {
        /*Nothing to do, One or both arguments not valid*/
    }
}

int32_t ToolChain_Utils_MemCmp(const void *src,const void *cmp , uint32_t i )
{
    uint8_t* c_src = (uint8_t*)src ;
    uint8_t* c_cmp = (uint8_t*)cmp ;

    if(!i)
    {
        return 0;
    }

    while ( --i && (*c_src == *c_cmp) )
    {
        c_src++;
        c_cmp++;
    }

    return ( *c_src - *c_cmp ) ;
}

uint32_t ToolChain_Utils_Strlen(const char pcozsStr8[])
{
    uint32_t u32Length8 = 0U;

    if( NULL != pcozsStr8 )
    {
        while ( pcozsStr8[u32Length8] != '\0' )
        {
            u32Length8++;
        }
    }
    else
    {

    }

    return u32Length8;
}


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
