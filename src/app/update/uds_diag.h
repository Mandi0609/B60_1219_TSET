#ifndef __UDSDIAG_H__
#define __UDSDIAG_H__

#include "uds_diag_item_def.h"

/*DTC*/
#define DTC_TTMOUDLE              "9DE000"  //卫星模组不可用
#define DTC_BTMOUDLE              "9DE001"
#define DTC_FLASH                 "9DE002"
#define DTC_GPSANT                "9DE003"  //GNSS天线故障
#define DTC_GPSMOUDLE             "9DE004"
#define DTC_TTANT                 "9DE005"
#define DTC_SIM                   "9DE006"  //SIM卡故障
// #define DTC_NETREG                "9BA701"
// #define DTC_BTCONNECT             "9BA801"
// #define DTC_MSDSEND               "9BA901"
#define DTC_POWHIGH               "9DE00A"  //供电电压过高故障
#define DTC_POWLOW                "9DE00B"  //供电电压过低故障
#define DTC_BAT                   "9DE00C"  //内置电池故障
#define DTC_ETH_PORT              "9DE00D"  //以太网端口连接异常（需新增）
#define DTC_CGWLOST               "F8C000"
// #define DTC_ACULOST               "C15187"
#define DTC_ICCLOST               "F8C001"
#define DTC_TBOXLOST              "F8C002"
#define DTC_BUSOFF                "F8C010"


/*CUSTOM DID*/
#define DID_ICCID                  0x27E0   //SIM卡的Iccid
#define DID_POW_VOLTAGE            0x27E1
#define DID_BAT_VOLTAGE            0x27E2
#define DID_CLOCK                  0x27E3
#define DID_GPS_ANT                0x27E4
#define DID_TT_ANT                 0x27E5
#define DID_GNSS_STATUS            0x27E6  //GNSS模组工作状态
#define DID_BT_STATUS              0x27E7
#define DID_TT_STATUS              0x27E8  //卫星模组工作状态
#define DID_MESSAGE_CNT            0x27E9   //短信阈值
#define DID_MSD_CNT                0x27EA   //MSD阈值
#define DID_TSP_STATUS             0x27EB   //Tsp激活状态
#define DID_SIM_STATUS             0x27EC   //Sim激活状态
#define DID_BT_MAC                 0x27ED
#define DID_TT_SW                  0x27EE   //天通（供应商）软件版本
#define DID_TT_HW                  0x27EF   //天通（供应商）硬件版本
#define DID_BT_SW                  0x27F0   //蓝牙（供应商）固件版本
#define DID_IMSI                   0x27F1  //SIM卡的Imsi
#define DID_IMEI                   0x27F2   //SIM卡的Imei
#define DID_ICC_CONST              0x27F3   //与车机连接状态
#define DID_CALL_CEN               0x27F4  //呼叫中心号码
#define DID_SMS_FORWARD            0x27F5  //短信转发平台号码
#define DID_BT_CONST               0x27F6  //蓝牙连接状态
#define DID_EMMC_ST                0x27F7  //外部FLASH状态
#define DID_SBOX_HW                0x27F8  //SBOX（供应商）硬件版本号
#define DID_SBOX_SW                0x27F9  //SBOX（供应商）软件版本号


/*SYSTEM DID*/
#define DID_BOOT_SOFT              0xF183   //BootLoader软件版本号
#define DID_APP_SOFT_FINGER        0xF184   //应用软件指纹信息
#define DID_PART_SN                0xF187   //整车厂定义零件号
#define DID_ECU_SOFT_VER           0xF195   //整车厂ECU软件版本号
#define DID_ECU_HARD_VER           0xF191   //整车厂ECU硬件版本号
// #define DID_SOFT_PART_SN           0xF013   //整车厂定义软件零件号
// #define DID_BACK_SOFT_VER          0xF090   //备份软件版本号
#define DID_SUPPLY_CODE            0xF18A   //供应商代码
#define DID_ECU_SN                 0xF18C   //ECU 序列号（批次号/流水号）
#define DID_VIN                    0xF190   //车辆识别号
#define DID_ECU_NAME               0xF197   //ECU名称
// #define DID_CURRENT_PART           0xF0F0   //当前运行分区信息
// #define DID_UPDATE_TRIED_CNT       0xF0F1   //刷写尝试计数器
// #define DID_DEPENDECY_CHECK_CNT    0xF0F3   //编程依赖检查成功计数器
// #define DID_PUBLIC_KEY_STATUS      0xF160   //签名公钥状态
// #define DID_APP_HASH256            0xF162   //当前应用软件版本hash值
#define DID_VEHI_CONFIG            0xF1A1   //车辆配置


#define DID_INVALID                0xFFFF




typedef int (*diag_get_did_value)(unsigned char *did, unsigned int len);
typedef int (*diag_set_did_value)(unsigned char *did, unsigned int len);

typedef int (*diag_fun)(void);

#define DIAG_MAX_DID_CNT           (10)
#define DIAG_MAX_ITEM_LEN          (128)
#define DIAG_DID_NAME_LEN          (32)
#define DIAG_ITEM_BUF_LEN          (1024)

typedef enum DIAG_DATA_TYPE
{
    DIAG_DATA_UINT = 0,
    DIAG_DATA_USHORT,
    DIAG_DATA_UCHAR,
    DIAG_DATA_STRING,
    DIAG_DATA_DOUBLE,
    DIAG_DATA_TIME,
    DIAG_DATA_INVALID = 0xff,
} DIAG_DATA_TYPE;

typedef struct DIAG_ITEM_DID
{
    char name[DIAG_DID_NAME_LEN];
    unsigned short      id;
    DIAG_DATA_TYPE      type;
    unsigned int        len;
    diag_get_did_value  get;
    diag_set_did_value  set;
} DIAG_ITEM_DID;

typedef struct DIAG_ITEM_INFO
{
    unsigned short itemid;
    char           dtc[7];   /* include '\0' */
    char           *name;
    diag_fun       fun;
    unsigned int   thsd;     /* threshold */
    unsigned int   len;
    unsigned int   offset;
    unsigned int   counter;
    unsigned int   *confirmed;    /* freeze frame is valid when the confirmed flag is true, */
    unsigned short freeze[DIAG_MAX_DID_CNT]; /* the did index which is contained in the freeze frame*/
} DIAG_ITEM_INFO;

//#pragma pack(1)
typedef struct
{
    unsigned char  sec;    /* Second value - [0,59] */
    unsigned char  min;    /* Minute value - [0,59] */
    unsigned char  hour;   /* Hour value - [0,23] */
    unsigned char  mday;   /* Day of the month value - [1,31] */
    unsigned char  mon;    /* Month value - [1,12] */
    unsigned char  year;   /* Year value - [0,4095] */
} DIAG_RTCTIME;
//#pragma pack(0)

#define DIAG_TABLE_BEGIN()              DIAG_ITEM_INFO diag_table[] = {
#define DIAG_TABLE_END()                };

#define DIAG_ITEM_BEGIN()               {
#define DIAG_ITEM_END()                 },
#define DIAG_ITEM_ID(id)                (id),
#define DIAG_ITEM_DTC(dtc)              (dtc),
#define DIAG_ITEM_NAME(name)            (name),
#define DIAG_ITEM_FUN(fun)              (fun),
#define DIAG_ITEM_THSD(thsd)            (thsd),0,0,0,NULL,

#define DIAG_FREEZE_BEGIN()             {
#define DIAG_FREEZE_END()               DID_INVALID },
#define DIAG_DID(id)                    (id),

#define DIAG_DID_TABLE_BEGIN()          DIAG_ITEM_DID diag_did_table[] = {
#define DIAG_DID_TABLE_END()            };
#define DIAG_DID_ATTR(name, id, type, len, get, set)  {(name), (id), (type), (len), (get), (set)},


/*==========================================================*/
int uds_diag_init(void);
void uds_diag_all_devices(void);
void uds_diag_vin(void);



unsigned int uds_diag_get_dtc_num(void);
unsigned int uds_diag_get_cfm_dtc_num(void);
unsigned int uds_diag_get_uncfm_dtc_num(void);
unsigned int uds_diag_is_cfm_dtc_valid(DIAG_DEF_ITEM_ID id);
unsigned int uds_diag_is_uncfm_dtc_valid(DIAG_DEF_ITEM_ID id);
unsigned char *uds_diag_get_dtc(DIAG_DEF_ITEM_ID id);
unsigned char *uds_diag_get_dtc_name(DIAG_DEF_ITEM_ID id);
int uds_diag_get_did_value(unsigned short did, unsigned char *value, unsigned int *len);
int uds_diag_set_did_value(unsigned short did, unsigned char *value, unsigned int len);
int uds_diag_get_freeze(DIAG_DEF_ITEM_ID id, unsigned char *freeze, unsigned int *len,
                        unsigned int *did_num);
void uds_diag_dtc_clear(void);
void udsSet_Seesion_Default(void);
unsigned int UDS_GetDTCSetting(void);

int uds_diag_dev_ttmoudle(void);
int uds_diag_dev_btmoudle(void);
int uds_diag_dev_flash(void);
int uds_diag_dev_gpsant(void);
int uds_diag_dev_gpsmoudle(void);
int uds_diag_dev_ttant(void);
int uds_diag_dev_sim(void);
int uds_diag_dev_netreg(void);
int uds_diag_dev_btconnect(void);
int uds_diag_dev_msdsend(void);
int uds_diag_dev_powhigh(void);
int uds_diag_dev_powlow(void);
int uds_diag_dev_bat(void);
int uds_diag_dev_cgw(void);
// int uds_diag_dev_acunode(void);
int uds_diag_dev_iccnode(void);
int uds_diag_dev_tboxnode(void);
int uds_diag_dev_busoff(void);
int uds_diag_dev_eth_port(void);
void update_uds_info(void);

#endif
