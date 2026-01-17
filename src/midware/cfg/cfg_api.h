
/****************************************************************
file:         cfg_api.h
description:  the header file of configuration manager api definition
date:         2024-07-02 16:59:00 
author        kcy
****************************************************************/

#ifndef __CFG_API_H__
#define __CFG_API_H__

#include "global.h"

#define CFG_ITEM_INVALID    0xffffffff

typedef enum CFG_PARA_ITEM_ID
{
    /*FIRST and SECOND must continus*/
    CFG_ITEM_SN = 0,
    CFG_ITEM_VIN,            /* 1 */
    CFG_ITEM_MAC,            /* 2 */
    CFG_ITEM_IMSI,           /* 3 */
//    CFG_ITEM_IMEI,           /* 4 */
    CFG_ITEM_ICCID,          /* 5 */
    CFG_ITEM_CURRENT_PART,   /* 6 */
//	CFG_ITEM_AUTO_PART,      /* 7 */
    CFG_ITEM_FINGERPRINTF,   /* 8 */
	CFG_ITEM_UPDATE_TRIED,   /* 9 */
	// CFG_ITEM_DEPENDECY_CHECK,/* 10*/
	CFG_ITEM_BACKSOFT,
    CFG_ITEM_BT_VERSION,     /* 11*/
    CFG_ITEM_TT_SW_VERSION,  /* 12*/
    CFG_ITEM_TT_HW_VERSION,  /* 13*/
    CFG_ITEM_MCU_SW_VERSION, /* 14*/
    CFG_ITEM_MCU_HW_VERSION, /* 15*/
    CFG_ITEM_DBC_VERSION,    /* 16*/
    CFG_ITEM_SYS_TIME,       /* 17*/
    CFG_ITEM_RUN_TIME,       /* 18*/
	CFG_ITEM_ECALL_PHONE,    /* 19*/
	CFG_ITEM_SMS_NUMBER,     /* 20*/
	CFG_ITEM_SBOX_PHONE,     /* 21*/
    CFG_ITEM_VEHI_CONFIG,
    CFG_ITEM_CALL_CENTER_NUM,
    CFG_ITEM_SMS_FORWARD_NUM,
	CFG_ITEM_FLOW_CODE,
	CFG_ITEM_IMEI,
	CFG_ITEM_IMEI_TT,
    CFG_ITEM_ID_MAX,         
} CFG_PARA_ITEM_ID;

typedef enum CFG_PARA_ERROR_CODE
{
    CFG_INVALID_PARAMETER = (MCU_MID_CFG << 16) | 0x01,
    CFG_TABLE_OVERFLOW,
    CFG_TABLE_UPDATE_PARA_FAILED,
    CFG_CREATE_THREAD_FAILED,
    CFG_CHECK_CFG_TABLE_FAILED,
    CFG_PARA_OVERFLOW,
    CFG_FN_NOT_FOUND,
    CFG_INVALID_STRING,
    CFG_OPEN_FAILED,
    CFG_STAT_FAILED,
    CFG_INVALID_DATA,
} CFG_PARA_ERROR_CODE;

typedef int (*on_changed)(CFG_PARA_ITEM_ID id, unsigned char *old_para,
                          unsigned char *new_para, unsigned int len);
/* initiaze configuration manager module*/
int cfg_init();

/* starup configuration manager module*/
int cfg_run(void);

/* register configuration changed function */
//int cfg_register(CFG_PARA_ITEM_ID id, on_changed onchanged);

/* get para value */
int cfg_get_para(CFG_PARA_ITEM_ID id, void *data, unsigned int *len);

/* set para value */
int cfg_set_para(CFG_PARA_ITEM_ID id, void *data, unsigned int len);
int cfg_get_data();
/* get para restore staus */
//bool cfg_get_para_status(void);

/* set para value immediatly */
int cfg_set_para_im(CFG_PARA_ITEM_ID id, unsigned char *data, unsigned int len);

#endif
