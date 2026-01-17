#ifndef FLASH_MW_H_
#define FLASH_MW_H_

#include <stdlib.h>
#include "global.h"
#include "../rtc/rtc.h"

#define WHITELISTNUM 5 //白名单数量
#define BLACKLISTNUM 2 //黑名单数量
#define IMAGE_CODE 0x00500000

#define SPIFLASH_SECTOR_SIZE 4096
#define SPIFLASH_SECTOR_NUM  8192
//***********************************fat区设置 8M**************************************************************//
#define FAT_FLASH_BASE        (0*SPIFLASH_SECTOR_SIZE)
#define FAT_FLASH_LEN         (2048*SPIFLASH_SECTOR_SIZE)
//***********************************reserve区 4k**************************************************************//
#define RESERVE_FLASH_BASE        (2048*SPIFLASH_SECTOR_SIZE)
#define RESERVE_FLASH_LEN         (1*SPIFLASH_SECTOR_SIZE)
//***********************************参数区设置 4K**************************************************************//
#define PARAM_FLASH_BASE        0x10010000//0x1001E000        //(2049*SPIFLASH_SECTOR_SIZE) 改为内部flash区域
#define PARAM_FLASH_LEN         2048              //(1*SPIFLASH_SECTOR_SIZE)
//***********************************codedata区设置 1M**************************************************************//
#define CODE_FLASH_BASE        (2050*SPIFLASH_SECTOR_SIZE)
#define CODE_FLASH_LEN         (256*SPIFLASH_SECTOR_SIZE)
//***********************************BTdata区设置 3M**************************************************************//
#define BT_FLASH_BASE        (2306*SPIFLASH_SECTOR_SIZE)
#define BT_FLASH_LEN         (766*SPIFLASH_SECTOR_SIZE)
//***********************************SCMdata区设置  20M**************************************************************//

/*暂时用给 UDS*/

/*add by kcy,20240628 uds dtc and uds did r/w*/
#define UDS_DTC_FLASH_BASE          (3600*SPIFLASH_SECTOR_SIZE)    //0x1001C000    //(3072*SPIFLASH_SECTOR_SIZE) 改为内部flash区域
#define UDS_DTC_FLASH_LEN           (1*SPIFLASH_SECTOR_SIZE)          //(1024)

#define UDS_DTC_FLASH_BACKUP_BASE          (3072*SPIFLASH_SECTOR_SIZE)
#define UDS_DTC_FLASH_BACKUP_LEN           (1*SPIFLASH_SECTOR_SIZE)

#define UDS_CFG_FLASH_BASE		(0x1000A000)
#define UDS_CFG_FLASH_LEN		(2048)
#define UDS_CFG_FLASH_BACKUP_BASE    	(0x10012000)
#define UDS_CFG_FLASH_BACKUP_LEN		(2048)
#define UDS_CFG_FLASH_EX_BASE          (3073*SPIFLASH_SECTOR_SIZE)//0x10014000    //0x1001A000    //(3073*SPIFLASH_SECTOR_SIZE) 改为内部flash区域
#define UDS_CFG_FLASH_EX_LEN           (1*SPIFLASH_SECTOR_SIZE)//1024          //(1024)

#define BOOT_FLASH_BASE        (3076*SPIFLASH_SECTOR_SIZE) //外部存储
#define BOOT_FLASH_LEN         (256*SPIFLASH_SECTOR_SIZE)

#define BACKUP_FLASH_BASE        (3332*SPIFLASH_SECTOR_SIZE)
#define BACKUP_FLASH_LEN         (256*SPIFLASH_SECTOR_SIZE)

//#define SCM_FLASH_BASE        (3072*SPIFLASH_SECTOR_SIZE)
//#define SCM_FLASH_LEN         (5120*SPIFLASH_SECTOR_SIZE)

#define FAT_BACKUP_BASE    (3588*SPIFLASH_SECTOR_SIZE)
#define FAT_BACKUP_LEN     (3*SPIFLASH_SECTOR_SIZE)
#define STAY_IN_BOOT0_BASE		0x10000000//(3591*SPIFLASH_SECTOR_SIZE)
#define STAY_IN_BOOT0_LEN		2048//(1*SPIFLASH_SECTOR_SIZE)
#define STAY_IN_BOOT1_BASE		(3592*SPIFLASH_SECTOR_SIZE)
#define STAY_IN_BOOT1_LEN		(1*SPIFLASH_SECTOR_SIZE)
#define STAY_IN_BOOT2_BASE		(3593*SPIFLASH_SECTOR_SIZE)
#define STAY_IN_BOOT2_LEN		(1*SPIFLASH_SECTOR_SIZE)
#define DOWNLOAD_BASE			0x10002000//(3594*SPIFLASH_SECTOR_SIZE)
#define DOWNLOAD_LEN			2048//(1*SPIFLASH_SECTOR_SIZE)
#define AUTO_PART_BASE			0x10006000//(3595*SPIFLASH_SECTOR_SIZE)
#define AUTO_PART_LEN			2048//(1*SPIFLASH_SECTOR_SIZE)
#define BackUp_BASE			0x10008000//(3597*SPIFLASH_SECTOR_SIZE)
#define BackUp_LEN			2048//(1*SPIFLASH_SECTOR_SIZE)
#define FIRST_BASE			0x10004000//(3598*SPIFLASH_SECTOR_SIZE)
#define FIRST_LEN			2048//(1*SPIFLASH_SECTOR_SIZE)

#define PARAM_FLASH_BACKUP_BASE        0x10014000
#define PARAM_FLASH_BACKUP_LEN         2048

#define PARAM_FLASH_BACKUP_EX_BASE        (3599*SPIFLASH_SECTOR_SIZE)
#define PARAM_FLASH_BACKUP_EX_LEN         (1*SPIFLASH_SECTOR_SIZE)
#define SCM_FLASH_BASE        (3602*SPIFLASH_SECTOR_SIZE)
#define SCM_FLASH_LEN         (3072*SPIFLASH_SECTOR_SIZE) //12M
//#define CHECKOUT_FLASH_BASE        (3600*SPIFLASH_SECTOR_SIZE)
//#define CHECKOUT_FLASH_LEN         (1*SPIFLASH_SECTOR_SIZE)

#define BOOT_VERSION_BASE   (0x402000)
#define BOOT_VERSION_S_VER_BASE   (3076*SPIFLASH_SECTOR_SIZE+0x2000+16)
#define BOOT_VERSION_EX_BASE  (3076*SPIFLASH_SECTOR_SIZE+0x2000)

typedef struct {
    uint32_t info;
    uint32_t CRC;
} STAY_IN_BOOT0_Info;
typedef struct {
    uint32_t info;
    uint32_t CRC;
} DOWNLOAD_Info;
typedef struct {
    uint32_t info;
    uint32_t cnt;
    uint32_t timeout;
    uint32_t CRC;
} AUTO_PART_Info;
typedef struct {
    uint32_t info;
    uint32_t CRC;
} BackUp_Info;
typedef struct {
    uint32_t info;
    uint32_t CRC;
} FIRST_Info;
#include "../app/update/uds_diag.h"
typedef struct {
	uint8_t buf[DIAG_ITEM_BUF_LEN];
    uint32_t CRC;
} UDS_DTC_Info;
#include "../midware/cfg/cfg_para.h"
typedef struct {
	uint8_t buf[CFG_PARA_BUF_LEN];
    uint32_t CRC;
} CFG_PARA_Info;
//uint32_t BootMode = PamBuffer[0] :0xAA55AA XX  升级标识   XX： 00不升级；01升级


typedef struct {
    uint32_t bootparam;
    uint32_t rebootcount; 
    uint32_t systick_s;
    uint32_t uds_update_add;
    uint32_t uds_update_size;
    uint16_t uds_update_crc;
    uint8_t  g_TxFlag;
    uint32_t ble_update_size;
} Sys_Info;

typedef struct {
    char vin[17];
    uint32_t num_message; 
    uint32_t val_message; 
} Con_Info;

typedef struct
{
    uint32_t latitude;
    uint32_t longitude;
    uint32_t altitude;
    uint32_t ldtTYear;
    uint32_t ldtTMonth;
    uint32_t ldtTDay;
    uint32_t ldtTHour;
    uint32_t ldtTMinute;
    uint32_t ldtTSencond;
    bool     posCanBeTrusted;
    bool     carLocatorStatUploadEn;
    bool     marsCoordinates;
}Postion_Info;

typedef struct
{
    uint8_t  CarModSts1;
    uint8_t  CarModSubtypWdCarModSubtyp;
    uint8_t  EgyLvlElecMai;
    uint8_t  EgyLvlElecSubtyp;
    uint8_t  FltEgyCnsWdSts;
    uint8_t  PwrLvlElecMai;
    uint8_t  PwrLvlElecSubtyp;
    uint8_t  UsgModSts;
    uint8_t  DoorDrvrSts;
    bool     KeyScanActv;
}VehMod_State;

typedef struct
{
    uint8_t  PlatformRegist;//
    uint8_t  BTBinding;
    uint8_t  BleBinding;
}Module_State;

typedef struct
{
    uint32_t year;
    uint32_t mon;
    uint32_t day;//上次检测电池健康度的时间
    uint8_t ri[10];
    uint8_t cnt;
}BAT_HEALTH_RI;
typedef struct
{
  uint8_t sms_date[3][350];
  unsigned long sms_cnt;
}SMS_State;

typedef struct
{
    uint32_t  MsgTotal;                 //当前短信总条数
    uint32_t  MSDTotal;                 //MSD短信阈值
    uint32_t  CallTimeThreshold;        //通话总时长阈值
    uint32_t  TodayCallTimeThreshold;   //当日通话时长阈值
    uint32_t  CurretnCallTime;          //当前通话总时长
    uint32_t  CurretnMsgThreshold;      //当前短信总条数
    uint32_t  MsgTotalThreshold;        //短信总条数阈值
    uint32_t  MsdThreshold;             //MSD短信阈值
    uint32_t  CurrenMsdCnt;             //当前MSD短条数
    uint32_t  CustomMsgThreshold;       //客户短信阈值
    uint32_t  CurrentCustomMsgCnt;      //当前客户短信条数
}MSG_STATE;

typedef struct
{
  uint32_t longitude;
  uint32_t latitude;
  uint16_t altitude;
  uint8_t optional;
}MSD_CODE;
typedef struct
{
  struct app_rtc_time tm;//事件时间
  uint8_t fail_code;
}UPG_FAIL_INFO;
typedef struct {
  uint32_t reflash; /*workflash check*/
  Sys_Info sys_param;
  Con_Info config_param; 
  Postion_Info postion_param;
  VehMod_State vehmod_param;
  Module_State module_param;
 // BAT_HEALTH_RI bat_param;
   int ScmFileSize;
    uint32_t bat_param_mon;
    uint32_t bat_param_day;//上次检测电池健康度的时间
    uint8_t bat_param_ri[10];
    uint8_t ScmValid;  //bat_param_cnt;
  SMS_State    sms_state;
  MSD_CODE     msd_n1;
  MSD_CODE     msd_n2;
  MSG_STATE    msg_state;
  uint8_t SinReg;
  uint8_t TspReg;
  uint8_t BootValid;
  uint8_t Appvalid;
  uint8_t Btvalid;
  uint8_t BackUpValid;
  int MsdCnt;
  int MessageCnt;
  int BootFileSize;
  int AppFileSize;
  int BtFileSize;
  uint8_t BootLastHash256[32];
  uint8_t BootHash256[32];
  uint8_t AppLastHash256[32];
  uint8_t AppHash256[32];
  uint8_t BtLastHash256[32];
  uint8_t BtHash256[32];
  UPG_FAIL_INFO upgrade_event;//升级失败事件日志
  uint8_t Carappaddr[12]; //车机地址，1个
  uint8_t Whitelist[WHITELISTNUM][13]; //手机APP设备白名单，暂定5个
  uint8_t Blacklist[BLACKLISTNUM][13]; //手机APP设备黑名单，暂定2个
  uint8_t BackUpAppHash256[32];
  uint32_t endflash; /*workflash check*/
  uint32_t CRC;
} Param_Info;

typedef struct {
	uint8_t major_ver[16];
	uint8_t s_ver[16];
	uint8_t h_ver[16];
	uint8_t ecu_sver[16];
	uint8_t ecu_hver[16];
	uint8_t boot_ver[16];
	uint8_t minor_ver[32];
}BOOT_VERSION;

extern void InitParamBuf(void);
extern int isFlashBlockStartAddr(unsigned int SectorAddr);
extern int Flash_WriteBufferDirect(unsigned char *pBuffer, unsigned int WriteAddr, unsigned int WriteNum);
extern int Flash_SE(unsigned int SectorAddr);
extern int Flash_Write(unsigned char *pBuffer, unsigned int WriteAddr, unsigned int WriteNum);
int FLASH_READ(unsigned int addr, unsigned int len, unsigned char* rx_buf);
extern Param_Info PamBuffer;
int write_updateflash(uint8_t *pBuffer, unsigned int addr, unsigned int size);
int read_updateflash(uint8_t* pBuffer, unsigned int addr, unsigned int size);
void write_param();
void read_param();
void StayInBoot_read(STAY_IN_BOOT0_Info *data);
void StayInBoot_write(STAY_IN_BOOT0_Info *data);
void Download_read(DOWNLOAD_Info *data);
void Download_write(DOWNLOAD_Info *data);
void AutoPart_read(AUTO_PART_Info *data);
void AutoPart_write(AUTO_PART_Info *data);
void BackUp_read(BackUp_Info *data);
void BackUp_write(BackUp_Info *data);
void FIRST_read(FIRST_Info *data);
void FIRST_write(FIRST_Info *data);
int DTC_flash_read(uint8_t *data, uint32_t len);
int DTC_flash_write(uint8_t *data, uint32_t len);
int CFG_flash_read(uint8_t *data, uint32_t len);
int CFG_flash_write(CFG_PARA_Info *data, uint32_t len);

#endif /* FLASH_MW_H_ */
