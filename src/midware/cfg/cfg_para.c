/****************************************************************
file:         cfg_para.c
description:  the source file of parameter definition implementation
date:         2024-07-02 16:59:00 
author        kcy
****************************************************************/
#include "cfg_api.h"
#include "cfg_para_api.h"
#include "cfg_para.h"
#include "cfg_para_def.h"
#include "global.h"
#include "semphr.h"
#include "../flash/flash.h"
#include "../exflash/exflash.h"
#include "../midware/rtc/rtc.h"
#include "global.h"
//#include "rtc_cfg.h"
//#include "sdrv_rtc.h"

extern int sys_start_time;
extern char defalut_sms_phone_number[20];
extern char defalut_call_phone_number[20];

//static unsigned char cfg_para_buf[512];
xSemaphoreHandle cfg_para_mutex;
static bool cfg_para_status = true;
//static CFG_REG_TBL cfg_regtbl;
xSemaphoreHandle cfg_regtbl_mutex;
xSemaphoreHandle cfg_set_mutex;
CFG_PARA_Info cfg_para = {0};

//bool cfg_get_para_status(void);

int cfg_set_default_para(CFG_SET_TYPE type);

void cfg_InitSemaphore()
{
    cfg_para_mutex = xSemaphoreCreateMutex();
    cfg_regtbl_mutex = xSemaphoreCreateMutex();
    cfg_set_mutex = xSemaphoreCreateMutex();
}

void pthread_mutex_lock(xSemaphoreHandle mutex)
{
    xSemaphoreTakeRecursive(mutex, portMAX_DELAY);
}

void pthread_mutex_unlock(xSemaphoreHandle mutex)
{
    xSemaphoreGiveRecursive(mutex);
}

/*********************************************
function:     cfg_para_check
description:  init para
input:        none
output:       none
return:       0 indicates success;
              others indicates failed
*********************************************/
int cfg_para_check(CFG_DATA_TYPE type,  unsigned int len)
{
    switch (type)
    {
        case CFG_DATA_UINT:
            if (len != sizeof(unsigned int))
            {
                return CFG_INVALID_PARAMETER;
            }

            break;

        case CFG_DATA_USHORT:
            if (len != sizeof(unsigned short))
            {
                return CFG_INVALID_PARAMETER;
            }

            break;

        case CFG_DATA_UCHAR:
            if (len != sizeof(unsigned char))
            {
                return CFG_INVALID_PARAMETER;
            }

            break;

        case CFG_DATA_DOUBLE:
            if (len != sizeof(double))
            {
                return CFG_INVALID_PARAMETER;
            }

            break;

        case CFG_DATA_STRING:
            if (len <= sizeof(unsigned char))
            {
                return CFG_INVALID_PARAMETER;
            }

            break;

        default:
            return CFG_INVALID_PARAMETER;
    }

    return 0;
}

/*********************************************
function:     cfg_init_para
description:  init para
input:        none
output:       none
return:       0 indicates success;
              others indicates failed
*********************************************/
uint8_t cfg_init_flag = 0;
int cfg_init_para(void)
{
    int i, j;
    int offset = 0, size = 0;
    int ret;

    memset(cfg_para.buf, 0, sizeof(cfg_para.buf));
    //pthread_mutex_init(&cfg_para_mutex, NULL);

//    cfg_regtbl.used_num = 0;
    //pthread_mutex_init(&cfg_regtbl_mutex, NULL);

    //pthread_mutex_init(&cfg_set_mutex, NULL);
//    cfg_InitSemaphore();

    for (i = 0; i < sizeof(cfg_table) / sizeof(CFG_ITEM_INFO); i++)
    {
        for (j = 0; j < CFG_PARA_MAX_MEMBER_CNT; j++)
        {
            if (cfg_table[i].member[j].type != CFG_DATA_INVALID)
            {
                /* check each field in one cfg item  */
                ret = cfg_para_check(cfg_table[i].member[j].type, cfg_table[i].member[j].len);

                if (ret != 0)
                {
                    Debug_Printf(PRINT_LEVEL_LOG, "cfg_para_check cfg item(%u) member(%u) failed, type:%u, len:%u,name:%s\r\n",
                          i, j, cfg_table[i].member[j].type, cfg_table[i].member[j].len,cfg_table[i].member[j].name);
                    return CFG_CHECK_CFG_TABLE_FAILED;
                }

                size = size + cfg_table[i].member[j].len;
            }
            else
            {
                break;
            }
        }

        /* compute each para length and offset */
        cfg_table[i].offset = offset;
        cfg_table[i].len    = size;  /* cfg item length */
        offset = offset + size;
        size = 0;
    }

    if ((cfg_table[i - 1].offset +  cfg_table[i - 1].len) > CFG_PARA_BUF_LEN)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "cfg para buf overflow, total len:%u\r\n",
              cfg_table[i - 1].offset +  cfg_table[i - 1].len);
        return CFG_PARA_OVERFLOW;
    }
        
    if(cfg_get_data() != 0)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "get cfg data faild!\r\n");
    }
    
//    cfg_set_default_para(0);
    /* 临时增加，初始化后默认ecall和默认短信号码赋值 */
    uint8_t tmplen = 16;
    cfg_get_para(CFG_ITEM_CALL_CENTER_NUM, defalut_call_phone_number, &tmplen);
    cfg_get_para(CFG_ITEM_SMS_FORWARD_NUM, defalut_sms_phone_number, &tmplen);
    cfg_init_flag = 1;

    return 0;
}

/*********************************************
function:     cfg_register
description:  register callback
input:        unsigned short id, cfg item id;
              on_changed onchanged, callback for setting;
output:       none
return:       0 indicates success;
              others indicates failed
*********************************************/
//int cfg_register(CFG_PARA_ITEM_ID id, on_changed onchanged)
//
//{
//    /* the paramerter is invalid */
//    if (NULL == onchanged)
//    {
//        Debug_Printf(PRINT_LEVEL_LOG, "onchanged is NULL\r\n");
//        return CFG_INVALID_PARAMETER;
//    }
//
//    pthread_mutex_lock(cfg_regtbl_mutex);
//
//    if (cfg_regtbl.used_num >= CFG_MAX_REG_ITEM_NUM)
//    {
//        pthread_mutex_unlock(cfg_regtbl_mutex);
//        Debug_Printf(PRINT_LEVEL_LOG, "cfg register table overflow\r\n");
//        return CFG_TABLE_OVERFLOW;
//    }
//
//    cfg_regtbl.cfgtbl[cfg_regtbl.used_num].id        = id;
//    cfg_regtbl.cfgtbl[cfg_regtbl.used_num].onchanged = onchanged;
//    cfg_regtbl.used_num++;
//    pthread_mutex_unlock(cfg_regtbl_mutex);
//
//    return 0;
//}

/*********************************************
function:     cfg_notify_changed
description:  notify the configuration is changed
input:        CFG_PARA_ITEM_ID id, cfg itme id
              const unsigned char *old_para, old para value
              unsigned int para_len, para length
output:       none
return:       none
*********************************************/
//int cfg_notify_changed(CFG_PARA_ITEM_ID id, unsigned char *old_para, unsigned int para_len)
//{
//    int j, ret;
//    unsigned int new_para_len;
//    static unsigned char newpara[CFG_MAX_PARA_LEN];
//
//    for (j = 0; j < cfg_regtbl.used_num; j++)
//    {
//        if (cfg_regtbl.cfgtbl[j].id == id)   /* find the process callback */
//        {
//            new_para_len = CFG_MAX_PARA_LEN;
//            memset(newpara, 0, sizeof(newpara));
//            ret = cfg_get_para(id, newpara, &new_para_len);
//
//            if ((ret != 0) || (new_para_len != para_len))
//            {
//                Debug_Printf(PRINT_LEVEL_LOG, "cfg_get_para failed, para_len:%u, new_para_len:%u,ret:0x%08x\r\n",
//                      para_len, new_para_len, ret);
//                return ret;
//            }
//
//            /* notify the data is changed */
//            ret = cfg_regtbl.cfgtbl[j].onchanged(id, old_para, newpara, para_len);
//
//            if (ret != 0)
//            {
//                Debug_Printf(PRINT_LEVEL_LOG, "onchanged failed, ret:0x%08x\r\n", ret);
//                continue;
//            }
//        }
//    }
//
//    return 0;
//}

/*********************************************
function:     cfg_get_para
description:  get para value
input:        CFG_PARA_ITEM_ID id, cfg item id
              unsigned int *len, the data buf size
output:       unsigned int *len, the para length
return:       0 indicates success;
              others indicates failed
*********************************************/
int cfg_get_para(CFG_PARA_ITEM_ID id, void *data, unsigned int *len)
{
    if ((id >= CFG_ITEM_ID_MAX) || (NULL == data) || (NULL == len))
    {
        Debug_Printf(PRINT_LEVEL_LOG, "invalid parameter\r\n");
        return CFG_INVALID_PARAMETER;
    }

    if (*len < cfg_table[id].len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "invalid length:%u,%u,id=%u\r\n", *len, cfg_table[id].len, id);
        return CFG_INVALID_PARAMETER;
    }

    *len = cfg_table[id].len;

    pthread_mutex_lock(cfg_para_mutex);
    memcpy(data, cfg_para.buf + cfg_table[id].offset, *len);
    pthread_mutex_unlock(cfg_para_mutex);

    return 0;
}

/*********************************************
function:     cfg_set_para_im
description:  set para value immediatly
input:        none
output:       none
return:       0 indicates success;
              -1 indicates failed
*********************************************/
int cfg_set_para_im(CFG_PARA_ITEM_ID id, unsigned char *data, unsigned int len)
{
    if ((id >= CFG_ITEM_ID_MAX) || (NULL == data))
    {
        Debug_Printf(PRINT_LEVEL_LOG, "invalid parameter\r\n");
        return CFG_INVALID_PARAMETER;
    }

    if (len != cfg_table[id].len)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "invalid length,id:%u,%u,%u\r\n", id, len, cfg_table[id].len);
        return CFG_INVALID_PARAMETER;
    }

    pthread_mutex_lock(cfg_para_mutex);
    memcpy(cfg_para.buf + cfg_table[id].offset, data, len);
    pthread_mutex_unlock(cfg_para_mutex);

    return 0;
}

/*********************************************
function:     cfg_set_by_id
description:  setting parameter from ehu or app
input:        const TCOM_MSG_HEADER *msgheader, message header
              const unsigned char *msgbody, message body
output:       none
return:       0 indicates success;
              others indicates failed
*********************************************/
int cfg_set_by_id(CFG_PARA_ITEM_ID id, void *data, unsigned int len, unsigned char silent)
{
    int ret;
    unsigned int paralen;
    static unsigned char oldpara[CFG_MAX_PARA_LEN];

    if (id >= CFG_ITEM_ID_MAX)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "invalid id, id:%u\r\n", id);
        return CFG_INVALID_PARAMETER;
    }

    pthread_mutex_lock(cfg_set_mutex);
    
    /* update configuration */
    memset(oldpara, 0, sizeof(oldpara));
    paralen = CFG_MAX_PARA_LEN;
    ret = cfg_get_para(id, oldpara, &paralen);

    if ((ret != 0) || (paralen != len))
    {
        pthread_mutex_unlock(cfg_set_mutex);
        Debug_Printf(PRINT_LEVEL_LOG, "req len is invalid, reqlen:%u, paralen:%u\r\n", len, paralen);
        return CFG_INVALID_PARAMETER;
    }

    ret = cfg_set_para_im(id, data, len);

    if (ret != 0)
    {
        pthread_mutex_unlock(cfg_set_mutex);
        Debug_Printf(PRINT_LEVEL_LOG, "cfg_set_para_im failed, id:0x%04x\r\n", id);
        return CFG_TABLE_UPDATE_PARA_FAILED;
    }

    if (!silent)
    {
        /* save it into flash or eMMC */
        cfg_save_para();

//        cfg_notify_changed(id, oldpara, len);
    }

    pthread_mutex_unlock(cfg_set_mutex);

    return 0;
}

/*********************************************
function:     cfg_set_para
description:  setting parameter from ehu or app
input:        const TCOM_MSG_HEADER *msgheader, message header
              const unsigned char *msgbody, message body
output:       none
return:       0 indicates success;
              others indicates failed
*********************************************/
extern uint8_t cfg_init_flag;
int cfg_set_para(CFG_PARA_ITEM_ID id, void *data, unsigned int len)
{
	if(cfg_init_flag == 1)
	{
		return cfg_set_by_id(id, data, len, CFG_SET_UNSILENT);
	}
	else
	{
		Debug_Printf(PRINT_LEVEL_LOG,"cfg_init_flag %d!!\r\n", cfg_init_flag);
		return 1;
	}
}

/*********************************************
function:     cfg_set_default_para
description:  get para value
input:        none
output:       none
return:       0 indicates success;
              others indicates failed
*********************************************/
int cfg_set_default_para(CFG_SET_TYPE type)
{
//    uint8_t sim = 0;
//    uint8_t tsp = 0;
    int update_tried = 100;
    int dependecy_check = 100;
//    uint8_t date[20] = "2024-07-01 09:00:00";
//    uint8_t imei[20] = "TT Cann't Read";
    char current_part = 'A';
    char backsoft[10] = {0};
//    char defaultnum[20] = "FFFFFFFFFFFFFFFFFFFF";
    char defaultnum[20] = {0x20};
    char tmp_vin[20] = {0x20};
    char tmp_flow_code[20] = {0x20};
    memset(defaultnum, 0x20, 20);
    memset(tmp_vin, 0x20, 20);
    memcpy(backsoft, ECU_SVER, strlen(ECU_SVER));
    for(uint8_t i = strlen(ECU_SVER); i < 24; i++)
    {
    	backsoft[i] = 0x20;
    }

    uint8_t fingerprintf[10] = "123456789";

    cfg_set_by_id(CFG_ITEM_MCU_SW_VERSION, ECU_SVER, 20, type);
    cfg_set_by_id(CFG_ITEM_MCU_HW_VERSION, ECU_HVER, 20, type);
    cfg_set_by_id(CFG_ITEM_DBC_VERSION, DBC_VER, 25, type);
    cfg_set_by_id(CFG_ITEM_VIN, tmp_vin, 17, type);
//    cfg_set_by_id(CFG_ITEM_TT_SIGNAL, &signal, 1, 1);
//    cfg_set_by_id(CFG_ITEM_REG_NET, &reg_net, 1, 1);
//    cfg_set_by_id(CFG_ITEM_SYS_TIME, date, 20, 1);
//    cfg_set_by_id(CFG_ITEM_IMEI, imei, 20, 1);

    uint8_t real_current_part = 0;
    uint8_t real_current_part_len = 1;
    cfg_get_para(CFG_ITEM_CURRENT_PART, &real_current_part, &real_current_part_len);

    if(real_current_part != 'B')
    	cfg_set_by_id(CFG_ITEM_CURRENT_PART, &current_part, 1, type);

    cfg_set_by_id(CFG_ITEM_FINGERPRINTF, &fingerprintf, 9, type);
    cfg_set_by_id(CFG_ITEM_UPDATE_TRIED, &update_tried, 4, type);
    // cfg_set_by_id(CFG_ITEM_DEPENDECY_CHECK, &dependecy_check, 4, type);

    cfg_set_by_id(CFG_ITEM_BACKSOFT, backsoft, 9, type);
    
    cfg_set_by_id(CFG_ITEM_ECALL_PHONE, defaultnum, 20, type);
    cfg_set_by_id(CFG_ITEM_SMS_NUMBER, defaultnum, 20, type);
    cfg_set_by_id(CFG_ITEM_CALL_CENTER_NUM, defaultnum, 16, type);
    cfg_set_by_id(CFG_ITEM_SMS_FORWARD_NUM, defaultnum, 16, type);
    cfg_set_by_id(CFG_ITEM_SBOX_PHONE, defaultnum, 20, type);

    cfg_set_by_id(CFG_ITEM_FLOW_CODE, tmp_flow_code, 20, type);

    cfg_set_by_id(CFG_ITEM_IMEI, tmp_flow_code, 16, type);
    cfg_set_by_id(CFG_ITEM_IMEI_TT, tmp_flow_code, 16, type);

    PamBuffer.Blacklist[0][0] = 5;//OTA bin size比较标杆，默认500KB
	Debug_Printf(PRINT_LEVEL_LOG," set ota size%d!\r\n",PamBuffer.Blacklist[0][0]);
	PamBuffer.SinReg = 0;
	write_param();
    return 0;
}

/*********************************************
function:    cfg_upgrade_new_para
description: if you want to set default value,
             you must add here when make a new version
input:       none
output:      none
return:      0 indicates success;
             others indicates failed
*********************************************/
//int cfg_upgrade_new_para(void)
//{
//    return 0;
//}

void cfg_update_once()
{
    if(CFG_flash_write(&cfg_para, sizeof(CFG_PARA_Info)) == 0)
    {
        Debug_Printf(PRINT_LEVEL_LOG,"cfg_update_once faild!!!\r\n");
    }
}

int cfg_get_data()
{
	CFG_flash_read(&cfg_para, sizeof(cfg_para.buf));
}

/*********************************************
function:     cfg_save_para
description:  save para value
input:        none
output:       none
return:       none
*********************************************/
void cfg_save_para()
{
    pthread_mutex_lock(cfg_para_mutex);
    cfg_update_once();
    pthread_mutex_unlock(cfg_para_mutex);
}

/*********************************************
function:     cfg_restore_para
description:  restore para value
input:        none
output:       none
return:       0 indicates success;
              others indicates failed
*********************************************/
int cfg_restore_para(void)
{
//    unsigned int len = 0;
//    char ver[COM_APP_VER_LEN];
//    int ret;
//
//    len = sizeof(cfg_para_buf);
//    pthread_mutex_lock(&cfg_para_mutex);
//    ret = rds_get(RDS_SYS_CFG, cfg_para_buf, &len, ver);
//    pthread_mutex_unlock(&cfg_para_mutex);
//
//    if (ret != 0)
//    {
//        /* file is not exist, set default data */
//        cfg_set_default_para(CFG_SET_SILENT);
//        cfg_save_para();
//        cfg_para_status = false;
//    }
//    else
//    {
//        Debug_Printf(PRINT_LEVEL_LOG, "cfg data ver:%s\r\n", ver);
//    }

    /* if add new para in the new version, upgrade the para */
//    if (0 != strcmp(COM_APP_MAIN_VER, ver))
//    {
//        Debug_Printf(PRINT_LEVEL_LOG, "cfg ver:%s\r\n", ver);
//        cfg_upgrade_new_para();
//    }

    return 0;
}

/*********************************************
function:     cfg_get_para_status
description:  get para restore status
input:        none
output:       none
return:       false indicates abnormal;
              true indicates normal;
*********************************************/
//bool cfg_get_para_status(void)
//{
//    return cfg_para_status;
//}

/************************************************************
function:     cfg_dump_para
description:  dump all para
input:        none
output:       none
return:       0 indicates success;
              others indicates failed;
***********************************************************/
int cfg_dump_para()
{
    int i, j, k;
    unsigned char *para;

    /****************************** tmp add start ***********************************/
    struct app_rtc_time tm;

    if (rtc_time_get(&tm) < 0) {
    	Debug_Printf(PRINT_LEVEL_LOG,  "%s ret get time fialed\r\n", __func__);
    }

    uint8_t date[20] = "";
    snprintf(date, 20, "%4d-%2d-%2d %2d:%2d:%2d",tm.tm_year, tm.tm_mon, tm.tm_mday,
             tm.tm_hour, tm.tm_min, tm.tm_sec);
    cfg_set_by_id(CFG_ITEM_SYS_TIME, date, 20, 1);

    int now_time = xTaskGetTickCount();
    int run_time = (now_time - sys_start_time) / 1000;
    cfg_set_by_id(CFG_ITEM_RUN_TIME, &run_time, sizeof(unsigned short), 1);
    /****************************** tmp add end ***********************************/

    for (i = 0; i < sizeof(cfg_table) / sizeof(CFG_ITEM_INFO); i++)
    {
        /* dump cfg item id with index i */
        para = cfg_para.buf + cfg_table[i].offset;

        for (j = 0; j < CFG_PARA_MAX_MEMBER_CNT; j++)
        {
            if (CFG_DATA_INVALID == cfg_table[i].member[j].type)
            {
                break;
            }

            /* dump all para */
            switch (cfg_table[i].member[j].type)
            {
                case CFG_DATA_UCHAR:
                	Debug_Printf(PRINT_LEVEL_LOG, " %-32s : %c   \r\n", cfg_table[i].member[j].name, *para);
                    break;

                case CFG_DATA_USHORT:
                	Debug_Printf(PRINT_LEVEL_LOG, " %-32s : %u  \r\n", cfg_table[i].member[j].name, *((unsigned short *)para));
                    break;

                case CFG_DATA_UINT:
                	Debug_Printf(PRINT_LEVEL_LOG, " %-32s : %u  \r\n", cfg_table[i].member[j].name, *((unsigned int *)para));
                    break;

                case CFG_DATA_STRING:
                    if (strcmp("VehiConfig", cfg_table[i].member[j].name) == 0)
                    {
                        unsigned char *array_para;
                        Debug_Printf(PRINT_LEVEL_LOG, " %-32s :", cfg_table[i].member[j].name);
						array_para = para; 
						for(k = 0; k < cfg_table[i].member[j].len; k++)
						{	
							Debug_Printf(PRINT_LEVEL_LOG, " %02X",*(char *)array_para);
							array_para++;
						}
						Debug_Printf(PRINT_LEVEL_LOG, "\n");
                    }
                    else
                    {
                    	Debug_Printf(PRINT_LEVEL_LOG, " %-32s : %.*s\r\n",
                                cfg_table[i].member[j].name, cfg_table[i].member[j].len, (char *)para);
                    }
                    break;

                case CFG_DATA_DOUBLE:
                	Debug_Printf(PRINT_LEVEL_LOG, " %-32s : %f  \r\n", cfg_table[i].member[j].name, *((double *)para));
                    break;

                default:
                	Debug_Printf(PRINT_LEVEL_LOG, " unknow type\r\n");
                	Debug_Printf(PRINT_LEVEL_LOG, " --------------------------------dataover--------------------------------\r\n");
                    return  CFG_INVALID_DATA;
                    break;
            }

            para = para + cfg_table[i].member[j].len;
        }
    }

    Debug_Printf(PRINT_LEVEL_LOG, " --------------------------------dataover--------------------------------\r\n");
    return 0;
}

/*********************************************
function:     cfg_set_default
description:  get para value
input:        none
output:       none
return:       0 indicates success;
              others indicates failed
*********************************************/
int cfg_set_default()
{
    cfg_set_default_para(CFG_SET_UNSILENT);
    Debug_Printf(PRINT_LEVEL_LOG," set default para ok\r\n");

    return 0;
}

/*********************************************
function:     del_enter
description:  del para of '\r' '\n'
input:        none
output:       none
return:       none
*********************************************/
void del_enter(CFG_PARA_ITEM_ID id, uint8_t len, uint8_t *data)
{
    static uint8_t last_data = 0;

    uint8_t tmp_len = 0;
    uint8_t tmp_data[50] = {0};
    memcpy(tmp_data, data, len);

    if(len < 3)
        return;
    if(len > 50)
        len = 50;

    for(uint8_t i = 0; i < len; i++)
    {
        tmp_len = i;
        if(last_data == '\r' && tmp_data[i] == '\n')
        {
            break;
        }
        last_data = tmp_data[i];
    }
    memset(&tmp_data[tmp_len], 0, len - tmp_len + 1);
    if (0 != cfg_set_by_id(id, tmp_data, len, 0))
    {
        Debug_Printf(PRINT_LEVEL_LOG," set id %d failed\r\n", id);
    }  
}
