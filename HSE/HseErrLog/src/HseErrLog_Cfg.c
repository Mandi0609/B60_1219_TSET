/*******************************************************************************
* Project               :   HseLib_TemplateProject_Rtd300
* Filename              :   HseErrLog_Cfg.c
* Origin Date           :   August 1, 2023
* Version               :   
* Compiler              :   
* Target                :   
* Notes                 :   
* Author                :   nxf92111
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
*  August 1, 2023	    1.0		nxf92111
*
*******************************************************************************/
/** @file 
 *  @brief This module : HseErrLog_Cfg.c
 */

#ifdef __cplusplus
extern "C"{
#endif
#include "HseErrLog_Cfg.h"

uint32_t RamImage_LogData_1[HSEERRLOG_DATALEN_LogData_1] = {0};
uint32_t RamImage_LogData_2[HSEERRLOG_DATALEN_LogData_2] = {0};
uint32_t RamImage_LogData_3[HSEERRLOG_DATALEN_LogData_3] = {0};

uint32_t Block_LogCount[HSEERRLOG_BLOCK_SUM] = {0};

uint32_t RamBlock_LogData_1[HSEERRLOG_DATALEN_LogData_1 + 6] = {0};
uint32_t RamBlock_LogData_2[HSEERRLOG_DATALEN_LogData_2 + 6] = {0};
uint32_t RamBlock_LogData_3[HSEERRLOG_DATALEN_LogData_3 + 6] = {0};

uint32_t BlockNumOfPage = 0;

HseErrLog_PageHeaderType HseErrLog_PageHeader[HSEERRLOG_PAGE_SUM] = {0};
/* Error logging data information */
const HseErrLog_ConfigType HseErrLog_Table[LogData_LISTEND]=
{
    {HSEERRLOG_DATALEN_LogData_1, RamImage_LogData_1, HseErrLog_GetLogData_1},
    {HSEERRLOG_DATALEN_LogData_2, RamImage_LogData_2, HseErrLog_GetLogData_2},
    {HSEERRLOG_DATALEN_LogData_3, RamImage_LogData_3, HseErrLog_GetLogData_3}

};

const HseErrLog_DataBlockType HseErrLog_BlockCfg[HSEERRLOG_BLOCK_SUM] =
{
    {
        {
            0,
            &Block_LogCount[0],
            &BlockNumOfPage,
            (HSEERRLOG_BLOCKSIZE_LogData_1 + 24)
        },
        RamImage_LogData_1,
        RamBlock_LogData_1,
        0xAAAAAAAA,
        0x55555555
    },
    {
        {
            1,
            &Block_LogCount[1],
            &BlockNumOfPage,
            (HSEERRLOG_BLOCKSIZE_LogData_2 + 24)
        },
        RamImage_LogData_2,
        RamBlock_LogData_2,
        0xAAAAAAAA,
        0x55555555
    },
    {
        {
            2,
            &Block_LogCount[2],
            &BlockNumOfPage,
            (HSEERRLOG_BLOCKSIZE_LogData_3 + 24)
        },
        RamImage_LogData_3,
        RamBlock_LogData_3,
        0xAAAAAAAA,
        0x55555555
    }
};

const HseErrLog_PageConfigType HseErrLog_PageCfg =
{
    HSEERRLOG_PAGE_SUM,
    HSEERRLOG_PAGE_SIZE,
    HSEERRLOG_PAGE_START_ADDR,
    (HSEERRLOG_PAGE_START_ADDR + (HSEERRLOG_PAGE_SIZE * HSEERRLOG_PAGE_SUM)),
    HSEERRLOG_PAGE_MINIBYTE_SIZE,
    HseErrLog_PageHeader,
    HsePort_Flash_Write,
    HsePort_Flash_Erase
};


/* This is the App code for user */
HseErrLogSrvCallout HseErrLog_GetLogData_1( uint32_t* pLogData, uint32_t DataLength, void* pCalloutParam )
{

}

HseErrLogSrvCallout HseErrLog_GetLogData_2( uint32_t* pLogData, uint32_t DataLength, void* pCalloutParam )
{

}

HseErrLogSrvCallout HseErrLog_GetLogData_3( uint32_t* pLogData, uint32_t DataLength, void* pCalloutParam )
{

}


#ifdef __cplusplus
}
#endif

/*************** END OF FILES ***************************************************************************/
/** @} */
