/****************************************************************************
* Project               :   HseLib_TemplateProject_Rtd300
* Filename              :   HseErrLog_Cfg.h
* Origin Date           :   August 1, 2023
* Version               :   X.X.X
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
*************** INTERFACE CHANGE LIST ****************************************/
/*************** HEADER REVISION LOG *****************************************
*      Date          Version     Author         Description 
*  August 1, 2023	   1.0		nxf92111
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseErrLog_Cfg.h
 * 
 *  This is the header file for the definition :
 */
#ifndef HSEERRLOG_INC_HSEERRLOG_CFG_H_
#define HSEERRLOG_INC_HSEERRLOG_CFG_H_

#ifdef __cplusplus
extern "C"{
#endif
#include <HsePort.h>

typedef void(*HseErrLogSrvCallout) ( uint32_t* pLogData, uint32_t DataLength, void* pCalloutParam );
typedef Fls_CheckStatusType(*HseErrLogSrvWriteFlash) ( uint32_t Address, uint8_t* SourceAddress, uint32_t Length);
typedef Fls_CheckStatusType(*HseErrLogSrvEraseFlash) ( uint32_t Address, uint32_t NoOfSectors);

typedef struct
{
    uint32_t Length;                        /* Number of words for record in data flash */
    uint32_t *pData;                        /* Record the information as RAM image of data flash block */
    HseErrLogSrvCallout pfCallout;          /* HSE error data handler */
} HseErrLog_ConfigType;

typedef struct
{
    uint32_t BlockId;                        /* Id of the block */
    uint32_t *RecCnt;                        /* How many times the block is recorded */
    uint32_t *BlockIndex;                    /* The index of block storage in the page */
    uint32_t BlockSize;                      /* Number of words for record in data flash */
}HseErrLog_BlockHeaderType;

typedef struct
{
    HseErrLog_BlockHeaderType header;        /* Block header for identifying data */
    uint32_t *pData;                         /* Record the error data storage in the data flash block  */
    uint32_t *pDataImage;                    /* Record the information as RAM image of data flash block */
    uint32_t Patten1;
    uint32_t Patten2;
}HseErrLog_DataBlockType;

typedef struct
{
    uint16_t IsActive;                       /* The data flash page is active or not */
    uint16_t PageId;                         /* Page identification */
    uint32_t BlockNumInPage;                 /* The number of blocks in the page */
}HseErrLog_PageHeaderType;

typedef struct
{
    uint32_t PageSum;                        /* Sum of data flash page */
    uint32_t PageSize;                       /* Size of each page, the minimum size must be 8192 */
    uint32_t StartAddr;                      /* The start address of data flash for storage the HSE error */
    uint32_t EndAddr;                        /* The end address of data flash for storage the HSE error */
    uint32_t MiniByteSize;                   /* The minimum byte length for switching to other page */
    HseErrLog_PageHeaderType *header;        /* Header information of data flash page */

    HseErrLogSrvWriteFlash pfWriteFlash;     /* The function for the operation of write data in data flash */
    HseErrLogSrvEraseFlash pfEraseFlash;     /* The function for the operation of Erase data flash */
}HseErrLog_PageConfigType;

/* #define for page configuration */
#define HSEERRLOG_PAGE_SUM              (2U)
#define HSEERRLOG_PAGE_SIZE             (8192U)
#define HSEERRLOG_PAGE_START_ADDR       (0x10000000U)
#define HSEERRLOG_PAGE_MINIBYTE_SIZE    (24U)

/* #define for block configuration */
#define HSEERRLOG_BLOCK_SUM              (3U)

#define HSEERRLOG_BLOCKSIZE_LogData_1    (8U)
#define HSEERRLOG_BLOCKSIZE_LogData_2    (16U)
#define HSEERRLOG_BLOCKSIZE_LogData_3    (24U)

/* #define for logging data configuration */
#define HSEERRLOG_DATALEN_LogData_1      (2U)
#define HSEERRLOG_DATALEN_LogData_2      (4U)
#define HSEERRLOG_DATALEN_LogData_3      (6U)

/* The enum */
typedef enum
{
    LogData_1               = 0u,
    LogData_2               = 1u,
    LogData_3               = 2u,

    LogData_LISTEND         = 3U
} HseErrLog_DataListEnum;

extern HseErrLogSrvCallout HseErrLog_GetLogData_1( uint32_t* pLogData, uint32_t DataLength, void* pCalloutParam );
extern HseErrLogSrvCallout HseErrLog_GetLogData_2( uint32_t* pLogData, uint32_t DataLength, void* pCalloutParam );
extern HseErrLogSrvCallout HseErrLog_GetLogData_3( uint32_t* pLogData, uint32_t DataLength, void* pCalloutParam );

extern const HseErrLog_ConfigType HseErrLog_Table[LogData_LISTEND];
extern const HseErrLog_DataBlockType HseErrLog_BlockCfg[HSEERRLOG_BLOCK_SUM];
extern const HseErrLog_PageConfigType HseErrLog_PageCfg;

extern uint32_t RamImage_LogData_1[HSEERRLOG_DATALEN_LogData_1];
extern uint32_t RamImage_LogData_2[HSEERRLOG_DATALEN_LogData_2];
extern uint32_t RamImage_LogData_3[HSEERRLOG_DATALEN_LogData_3];

extern uint32_t Block_LogCount[HSEERRLOG_BLOCK_SUM];

extern uint32_t RamBlock_LogData_1[HSEERRLOG_DATALEN_LogData_1 + 6];
extern uint32_t RamBlock_LogData_2[HSEERRLOG_DATALEN_LogData_2 + 6];
extern uint32_t RamBlock_LogData_3[HSEERRLOG_DATALEN_LogData_3 + 6];

extern uint32_t BlockNumOfPage;

extern HseErrLog_PageHeaderType HseErrLog_PageHeader[HSEERRLOG_PAGE_SUM];

#ifdef __cplusplus
}
#endif

#endif /* HSEERRLOG_INC_HSEERRLOG_CFG_H_ */
/** @} */
