#ifndef __UDS_EFLASH__
#define __UDS_EFLAsh__

#define EFLASH_DRIVER_ADDR  (0x00000002)
#define EFLASH_APP_ADDR     (0x00000001)
#define EFLASH_BT_ADDR      (0x00600000)


typedef struct __uds_reprogramm_st
{
    unsigned char if_request_flashdriver;   /* 请求下载flash文件标志 */
    unsigned char if_request_app;   /* 请求下载app文件标志 */ 
    unsigned char if_transfer;      /* 请求下载文件确认标志 */
    unsigned int  erasememoryflag;      /* download flash drive flag */
    unsigned char C_Erasermemory;   /*擦除完成标志*/
    unsigned char C_CheckProgrammingPreconditions;  /*预编程条件检查*/

    unsigned char C_appDownload;    /*APP下载记录标志 如果已完成app文件下载，则该位置1*/
    unsigned char C_flashDownload;  /*flashdriver下载记录标志 如果已完成flashdriver下载，则该位置1*/

    unsigned char C_Fingerprint;    /*指纹信息写入标志*/
    unsigned char C_program;    /*编程模式标志*/

    unsigned char C_APP;        /* APP检查完成 */
    unsigned char C_DEP;        /* 依赖性检查 */
}uds_reprogramm_st;

enum {
    EFLASH_REQ_FLASHDRIVER = 0,
    EFLASH_REQ_APP,
    EFLASH_REQ_TRANSFER,
    EFLASH_ERASEMEMORY,
    EFLASH_C_ERASERMEMORY,
    EFLASH_C_CHECKPRO,
    EFLASH_C_APPDOWNLOAD,
    EFLASH_C_FLASHDOWNLOAD,
    EFLASH_C_FINGERPRINT,
    EFLASH_C_PROGRAM,
    EFLASH_C_APP,
    EFLASH_C_DEP,
};
int uds_eflash_init(void);
unsigned char uds_eflash_get_opt_st(int opt);
unsigned char uds_eflash_set_opt_st(int opt, unsigned char val);
#endif