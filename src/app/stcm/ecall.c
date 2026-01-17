#include "FreeRTOS.h"
#include "at.h"
#include "queue.h"
#include "global.h"
#include <time.h>
#include "task.h"
#include "pdu_decode.h"
#include "ecall.h"
#include "../midware/flash/flash.h"
#include "../midware/rtc/rtc.h"
#include "timers.h"
#include "semphr.h"
#include "../midware/tt/scm.h"
#include "../midware/exflash/exflash.h"
#include "../app/stcm/mux.h"
#include "../midware/cfg/cfg_api.h"
#include "../midware/cfg/cfg_para.h"
#include "../../include/candbc_set.h"

extern int lwip_tcp_link(void);
extern bool atdflag;
extern SemaphoreHandle_t dataMutex;
ECALL_INFO_T ecall_info;
char defalut_phone_number[15]="15586196038";
char sca_number[]="8613010811500";
extern bool get_gps_state();
extern DBC_DATA  dbcdata;
extern char defalut_sms_phone_number[20];
extern char defalut_call_phone_number[20];
extern TimerHandle_t  at_poll_timer;
extern int SCM_START_FLAGE;
extern bool isSos;
extern AT_INFO_T at_info;
extern void get_GPS_date(uint32_t* longitude,uint32_t* latitude ,uint16_t * altitude);
extern SMS_Submit_t* sms_submit_create_english_object(const char *da_number, const char *user_data);
extern void sms_submit_create(SMS_Submit_t sms,unsigned char* date);
uint8_t  ECALL_STATUS=0;
void sms_enqueue(char* data,int len);
extern  MsdEvent_Warning msdevent_waning[7];
extern xQueueHandle que_ecall_to_dbc;
extern xQueueHandle que_dbc_to_ecall,que_to_ECALL;
extern Param_Info PamBuffer;
int can_flage=1;   //0  ==error
int vcam_flage=1; 
int gps_flage=0; 
void  register_net();
void creat_short_msg(uint8_t* msd_string,uint32_t msd_len ,uint8_t* shortmsg,uint8_t type);
extern void at_send_sms(uint8_t* enable,uint32_t len);
uint32_t longitude_N1;
uint32_t latitude_N1;
uint16_t altitude_N1;
uint8_t optional_N1;

uint32_t longitude_N2;
uint32_t latitude_N2;
uint16_t altitude_N2;
uint8_t optional_N2;
extern xQueueHandle messageQueue;
extern int gSmsSendTime;
//N1,N2存flash
//短信存flash

/******北汽-九五-MSD格式*****/
uint8_t MSD_version = 0x01;
uint8_t car_type = 0x01;
uint8_t GPS_type = 0x01;
uint8_t vin_msd[35] = "";
uint8_t auto_ecall_test_ver = 0;

static int autoEcallPrintfCnt = 0;

void create_vin_msd()
{
	uint8_t vin[20] = {0};
	unsigned int len = 17;
	cfg_get_para(CFG_ITEM_VIN, vin, &len);

    for (uint8_t i = 0; i < 17; i++)
    {
        sprintf(vin_msd + i * 2, "%02X", vin[i]);
    }

    m_printf("vin_msd[%d]:%s\r\n",strlen(vin_msd),vin_msd);
}
/****************************/

unsigned long now_sms_cnt=0;
//初始化的时候将flash存储的数据放到队列
static uint8_t msd[MSD_BUFFER_LEN]={0};
static uint8_t shortmsg[S_MSG_BUFFER_LEN]={0};
static uint8_t pdu[SMS_BUFFER_LEN] ={0};
/*****************************************************************************
 *Function   :       init_msd_N1_N2
 *Description:       从flash中获得历史定位数据
    
 *****************************************************************************/
static void init_msd_N1_N2()
{
  latitude_N1=PamBuffer.msd_n1.latitude;
  longitude_N1=PamBuffer.msd_n1.longitude;
  altitude_N1=PamBuffer.msd_n1.altitude;
  optional_N1=PamBuffer.msd_n1.optional;
  
  latitude_N2=PamBuffer.msd_n2.latitude;
  longitude_N2=PamBuffer.msd_n2.longitude;
  altitude_N2=PamBuffer.msd_n2.altitude;
  optional_N2=PamBuffer.msd_n2.optional;  
  
}
/*****************************************************************************
 *Function   :       init_sms_queue
 *Description:       从flash中获得未发送的短信信息并发送到短信消息队列
    
 *****************************************************************************/
static void  init_sms_queue()
{
  
  
  unsigned long i=0;  //PamBuffer.sms_state.sms_cnt
   if(PamBuffer.sms_state.sms_cnt>3) return;
  for(;i<PamBuffer.sms_state.sms_cnt;i++)
  {
    if(strlen(PamBuffer.sms_state.sms_date[i])) //会将空值进行传递
    {
      sms_enqueue(PamBuffer.sms_state.sms_date[i],350);
     // Debug_Printf(PRINT_LEVEL_LOG,"\n sms_cnt :%d  \n  sms_init:%s\n",PamBuffer.sms_state.sms_cnt,PamBuffer.sms_state.sms_cnt.sms_date[i]);
      memset(PamBuffer.sms_state.sms_date[i],0,350);
      
    }
    
  }
}
/*****************************************************************************
 *Function   :       ecall_init
 *Description:       上电时调用该函数，实现从flash中取所需的数据
    
 *****************************************************************************/
void ecall_init()
{
init_sms_queue();
init_msd_N1_N2();
}

/*****************************************************************************
 *Function   :       save_msd_n1n2_in_flash
 *Description:       休眠时调用，用于存储历史定位信息N1 N2到flash   
 *****************************************************************************/
void  save_msd_n1n2_in_flash()
{
 PamBuffer.msd_n1.latitude =latitude_N1;
  PamBuffer.msd_n1.longitude=longitude_N1;
  PamBuffer.msd_n1.altitude=altitude_N1;
  PamBuffer.msd_n1.optional=optional_N1;
  
  PamBuffer.msd_n2.latitude=latitude_N2;
  PamBuffer.msd_n2.longitude=longitude_N2;
  PamBuffer.msd_n2.altitude=altitude_N2;
  PamBuffer.msd_n2.optional=optional_N2;   
}



/*****************************************************************************
 *Function   :       save_sms_in_flash
 *Description:       进入休眠之前保存短信消息队列中的所有数据存储在内   
 *****************************************************************************/
void   save_sms_in_flash()
{
  unsigned long i=0;
  PamBuffer.sms_state.sms_cnt=uxQueueMessagesWaiting(messageQueue);  
  for(;i<PamBuffer.sms_state.sms_cnt;i++)
  {
    uint8_t date[SMS_BUFFER_LEN]={0};
    if(sms_dequeue(date))
    {
      memset(PamBuffer.sms_state.sms_date[i],0,SMS_BUFFER_LEN);
      memcpy(PamBuffer.sms_state.sms_date[i],date,SMS_BUFFER_LEN);
      
    }
    
  }
 //  WriteIntWorkFlash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
}

/*****************************************************************************
 *Function   :       sms_enqueue
 *Description:      将短信信息存储到sms消息队列中   
 *****************************************************************************/
void sms_enqueue(char* data,int len) {
  uint8_t receivedMessag[SMS_BUFFER_LEN]={0};
  if(strlen(data)){
     memcpy(receivedMessag,data,len);
  xQueueSend(messageQueue, &receivedMessag,0);
 // Debug_Printf(PRINT_LEVEL_LOG,"sms_enqueue:%s\n",receivedMessag);
  return;
    
  }
 
  
   Debug_Printf(PRINT_LEVEL_LOG,"sms_enqueue_date_NULL \n");
    return;
  
}
/*****************************************************************************
 *Function   :       sms_dequeue
 *Description:      将到sms消息队列中的短信信息提取出来
 *****************************************************************************/

int sms_dequeue(uint8_t date[SMS_BUFFER_LEN])
{
  
  uint8_t receivedMessag[SMS_BUFFER_LEN]={0};
  if (xQueueReceive(messageQueue, &receivedMessag,0))
  {    
    if(strlen(receivedMessag))
    {
      //memset(date,0,sizeof(date));
      memcpy(date,receivedMessag,SMS_BUFFER_LEN);
      //Debug_Printf(PRINT_LEVEL_LOG,"\n sms_dequeue:%s \n",date);
      return  1;
    }
    else
    {
      Debug_Printf(PRINT_LEVEL_LOG,"sms_dequeue date is empty \n");
      return 0;
    }
    
  }
  else{
   // Debug_Printf(PRINT_LEVEL_LOG,"sms_queue is empty \n");
    return 0;
  }
  
}



/*****************************************************************************
 *Function   :       sms_handle_fun
 *Description:    定期调用，将sms消息队列中的数据提取出来并发送短信
 *****************************************************************************/
void  sms_handle_fun()
{  
 
  if(1)
  {
    
    
    uint8_t date[256]={0};
    
    if(sms_dequeue(date))
    {
     // uint8_t PDU_DATE[256]={0};
      if(PamBuffer.config_param.val_message<=3 )  
      {
        Debug_Printf(PRINT_LEVEL_LOG,"sms_cnt  is empty,need pay phone bill   \n");

      }

      
      if(1) 
      {
        xTimerStop(at_poll_timer, 0);
        Debug_Printf(PRINT_LEVEL_LOG,"*********sms_cnt : %d ************ \n",PamBuffer.config_param.val_message);
        PamBuffer.config_param.val_message--;
        xSemaphoreTake(dataMutex, portMAX_DELAY);
        uint32_t temp=(strlen(date)/2)-1;
        snprintf(pdu, 256, "AT+CMGS=%d\r\n%s", temp,date);
        
        // SCM_UART_SEND(at->str,strlen((const uint8_t *)at->str));
        uint8_t end_code[2]={0x1A,'\0'};
        strcat(pdu,end_code);
        Debug_Printf(PRINT_LEVEL_LOG,"at-send:%s",pdu);
        SCM_UART_SEND(pdu,strlen(pdu));

        
        vTaskDelay(30000 / portTICK_PERIOD_MS); 
        xSemaphoreGive(dataMutex);
         xTimerStart(at_poll_timer, 0);
       // ecall_st.status=0;
      }
      
    }
  }
}

/*****************************************************************************
 *Function   :       printf_sms_messge
 *Description:    打印当前未发送的短信内容
 *****************************************************************************/
void printf_sms_messge()
{
  
  unsigned long i=0;
  UBaseType_t messageCount = uxQueueMessagesWaiting(messageQueue);
  Debug_Printf(PRINT_LEVEL_LOG,"---->sms_cnt:%u \n",messageCount);
  for(;i<messageCount;i++)
  {
    uint8_t date[SMS_BUFFER_LEN]={0};
    if(sms_dequeue(date)==1)
    {
      
      Debug_Printf(PRINT_LEVEL_LOG,"---->sms_messge[%d]:%s \n",i,date);
      sms_enqueue(date,SMS_BUFFER_LEN);
    }  
  }
  
  
}






/*****************************************************************************
 *Function   :       set_defalut_phone_number
 *Description:        设置发送的短信的手机号码
 *****************************************************************************/

void  set_defalut_phone_number(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  if(strlen(argv[0])>strlen(defalut_phone_number))
  {
    Debug_Printf(PRINT_LEVEL_LOG,"set number too long \n");
    return;
  }
  else
  {
    memset(defalut_phone_number,0,strlen(defalut_phone_number));
    memcpy(defalut_phone_number,argv[0],strlen(argv[0]));
  }
  
}

/*****************************************************************************
 *Function   :       arrayToHexString
 *Description:        将ascii码字符串转换为16进制字符串
 ***************************************************************************/
static void arrayToHexString(uint8_t *a,  uint8_t *b,int len) {
  int i;
  for (i = 0; i < len; ++i) {
    sprintf(&b[i * 2], "%02X", a[i]); // 将每个字节转换为2位的16进制数
  }
}
/*****************************************************************************
 *Function   :       get_vin
 *Description:        获得当前的vin码
 ***************************************************************************/
static void get_vin(char *a) {
  memcpy(a,PamBuffer.config_param.vin,17); 
}


/*****************************************************************************
 *Function   :       creat_sms_pdu
 *Description:       将短信信息进行pdu编码
 *Notes      :
 * @param[in] pdu   存储编码后的pdu编码数据
 * @param[in] sms_msg    发送短信的信息
 * @param[in] phone_number    发送短信的手机号
 * @return      
 *****************************************************************************/
void  creat_sms_pdu(uint8_t* pdu,uint8_t* sms_msg, char *phone_number)
{
  
  uint8_t temp[350] = {0};
  SMS_Submit_t* sms_pdu=NULL;
  Debug_Printf(PRINT_LEVEL_LOG,"----->send_sms_to%s   \n",phone_number);
  m_log("----->send_sms_to%s   \n",phone_number);
  sms_pdu=sms_submit_create_english_object(phone_number, sms_msg);
  m_printf("aotu ecall debug - 6\r\n");

  sms_submit_create(*sms_pdu,temp);
  m_printf("aotu ecall debug - 7\r\n");
  memcpy(pdu,temp,strlen(temp));
  m_printf("aotu ecall debug - 8\r\n");
  sms_submit_free(sms_pdu);
  m_printf("aotu ecall debug - 9\r\n");
  Debug_Printf(PRINT_LEVEL_LOG,"----->PDU[%d]=%s\n",strlen(pdu),pdu);
  m_log("----->PDU[%d]=%s\n",strlen(pdu),pdu);
}

/*****************************************************************************
 *Function   :       get_ecall_status
 *Description:       校验报警信息并计数
 *Notes      :
 * @param[in] type   报警信息

 * @return      int   1-正确的报警信息 0-错误的报警信息
 *****************************************************************************/
static int get_ecall_status(uint8_t* type)
{
  int ret=0;
  ret=strcmp(type,"Co2WarnForTelm");
  if(ret==0)  
  {
    ecall_info.Co2WarnForTelm_CNT++;
    return 1;
  }
  ret=strcmp(type,"HvBattLimnIndcn");
  if(ret==0) 
  {
    ecall_info.HvBattLimnIndcn_CNT++;
    return 2;
  }
  ret=strcmp(type,"Trailing");
  if(ret==0) 
  {
    ecall_info.Trailing_CNT++;
    return 3;
  }
  ret=strcmp(type,"Stolen");
  if(ret==0) 
  {
    ecall_info.Stolen_CNT++;
    return 4;
  }
  ret=strcmp(type,"AUTOCALL");
  if(ret==0) 
  {
    ecall_info.AUTOCALL_CNT++;
    return 5;
  }
  ret=strcmp(type,"MANUAL");
  if(ret==0) 
  {
    ecall_info.MANUAL_CNT++;
    return 6;
  }
  
  
  
  return 0;
  
}

/*****************************************************************************
 *Function   :       convertToTimestamp
 *Description:     将年月日的时间转换为时间戳
 *****************************************************************************/

time_t convertToTimestamp(int year, int month, int day, int hour, int minutes, int seconds) {
  struct tm timeinfo = {0};

  timeinfo.tm_year = year - 1900;   // 年份的偏移量为1900
  timeinfo.tm_mon = month - 1;      // 月份的偏移量为0
  timeinfo.tm_mday = day;
  timeinfo.tm_hour = hour;
  timeinfo.tm_min = minutes;
  timeinfo.tm_sec = seconds;

  return mktime(&timeinfo);
}

/*****************************************************************************
 *Function   :       encode_msd
 *Description:       在有tcam数据的情况下进行组包
 *Notes      :
 * @param[in] str   存储组包后的msd数据
 * @param[in] date    tcam提供的msd数据
 * @param[in] alarm_type    报警类型
 * @return      
 *****************************************************************************/
void encode_msd(uint8_t* str, DBC_DATA date, unsigned char alarm_type)
{
	create_vin_msd();//根据九五要求生成MSD格式
//  MSD msd_temp = {
//    .alarm_type = 0x02,
//    .vehicle_attribute = 0x0,
//    .vehicle_identification = {0}, //17
//    .longitude = 0xff000000,//0x32000000,
//    .latitude =  0xff000000,    //weidu
//    .altitude = 0x0000,
//    .optional = 0x06,
//    .vehicle_direction = 0x0,
//    .vehicle_speed = 0x0,
//    .speed_factor = 0x00000000,
//    .passenger_count = 0x0,
//    .vehicle_history = {0}
//  };

//	msd_temp.altitude=(short)(date.msd.altitude & 0xFFFF);
//	msd_temp.optional+=date.msd.marsCoordinates;
//	msd_temp.optional+=2*date.msd.carLocatorStatUploadEn;
//	msd_temp.optional+=4*date.msd.posCanBeTrusted;

	if(auto_ecall_test_ver == 1)
	{
		auto_ecall_test_ver = 0;
		date.TboxEcall.TBOX_MSD_EcallType = 0;
		date.TboxEcall.TBOX_MSD_Battery = 100;
		date.TboxEcall.TBOX_MSD_GpsValidFlag = 1;
		date.TboxEcall.TBOX_MSD_AirbagStatus = 1;
		date.TboxEcall.TBOX_MSD_AccidentTriggerTime = 1744020563;
		//	m_printf("TBOX_MSD_AccidentTriggerTime=%016X(%X)\r\n",date.TboxEcall.TBOX_MSD_AccidentTriggerTime,date.TboxEcall.TBOX_MSD_AccidentTriggerTime);
		date.TboxEcall.TBOX_MSD_GpsTime = 1744020563;
		//	m_printf("TBOX_MSD_GpsTime=%08X\r\n",date.TboxEcall.TBOX_MSD_GpsTime);
		date.TboxEcall.TBOX_MSD_AccidentLongitude = 418874987;
		//	m_printf("TBOX_MSD_AccidentLongitude=%08X\r\n",date.TboxEcall.TBOX_MSD_AccidentLongitude);
		date.TboxEcall.TBOX_MSD_AccidentLatitude = 123874312;
		//	m_printf("TBOX_MSD_AccidentLatitude=%08X\r\n",date.TboxEcall.TBOX_MSD_AccidentLatitude);
		date.TboxEcall.TBOX_MSD_VehicleSpeed = 83;
		date.TboxEcall.TBOX_MSD_AccidentAltitude = 1700;
	}

	if(alarm_type == 6)
	{
		Debug_Printf(PRINT_LEVEL_LOG,"----->MANUAL MSD DBC: \r\n");
		Debug_Printf(PRINT_LEVEL_LOG,"MsdVersion          : %x\n", MSD_version);
//		Debug_Printf(PRINT_LEVEL_LOG,"MessageID           : %x\n", msd_temp.MessageId);
		Debug_Printf(PRINT_LEVEL_LOG,"AutomaticActivation : %x\n", date.TboxEcall.TBOX_MSD_EcallType);
//		Debug_Printf(PRINT_LEVEL_LOG,"TestCall            : %x\n", msd_temp.TestCall);
		Debug_Printf(PRINT_LEVEL_LOG,"GpsValidFlag        : %x\n", date.TboxEcall.TBOX_MSD_GpsValidFlag);
		Debug_Printf(PRINT_LEVEL_LOG,"TBOX_MSD_TriggerTime: %x\n", (uint32_t)date.TboxEcall.TBOX_MSD_AccidentTriggerTime );
		Debug_Printf(PRINT_LEVEL_LOG,"TBOX_MSD_GpsTime    : %x\n", (uint32_t)date.TboxEcall.TBOX_MSD_GpsTime );

		Debug_Printf(PRINT_LEVEL_LOG,"PositionLatitude    : %x\n", date.TboxEcall.TBOX_MSD_AccidentLatitude);
		Debug_Printf(PRINT_LEVEL_LOG,"PositionLongitude   : %x\n", date.TboxEcall.TBOX_MSD_AccidentLongitude);
		Debug_Printf(PRINT_LEVEL_LOG,"AccidentAltitude    : %x\n", date.TboxEcall.TBOX_MSD_AccidentAltitude);//高度
//		Debug_Printf(PRINT_LEVEL_LOG,"VehicleDirection    : %x\n", msd_temp.VehicleDirection);
//		Debug_Printf(PRINT_LEVEL_LOG,"ImpactPosition      : %x\n", msd_temp.Impactposition);
//		Debug_Printf(PRINT_LEVEL_LOG,"GpsValid            : %x\n", msd_temp.GpsState);
		Debug_Printf(PRINT_LEVEL_LOG,"VehicleSpeed        : %x\n", date.TboxEcall.TBOX_MSD_VehicleSpeed);
		Debug_Printf(PRINT_LEVEL_LOG,"VehicleCrashed      : %x\n", date.TboxEcall.TBOX_MSD_AirbagStatus);
//		snprintf(str, 123,"%02X %02x %02X %02X %02X %08X %08X %08X %02X %02X %02X %04X %02X",     //%02X %08X %08X %04X %02X",
//				date.MsdVersion, date.MessageID, date.AutomaticActivation, date.TestCall, date.PositionCanBeTrustd,
//				date.TimeStamp, date.PositionLatitude, date.PositionLongitude, date.VehicleDirection, date.ImpactPosition,
//				date.GpsValid, date.VehicleSpeed, date.VehicleCrashed);
#if 0
		snprintf(str, 123,"%02X %02x %02X %02X %08X %04X %08X %04X %02X %02X",     //%02X %08X %08X %04X %02X",
				date.TboxEcall.TBOX_MSD_EcallType, date.TboxEcall.TBOX_MSD_AirbagStatus, date.TboxEcall.TBOX_MSD_GpsValidFlag,
				date.TboxEcall.TBOX_MSD_Battery, date.TboxEcall.TBOX_MSD_AccidentTriggerTime, date.TboxEcall.TBOX_MSD_AccidentLongitude,
				date.TboxEcall.TBOX_MSD_GpsTime, date.TboxEcall.TBOX_MSD_AccidentLatitude, date.TboxEcall.TBOX_MSD_VehicleSpeed,
				date.TboxEcall.TBOX_MSD_AccidentAltitude);
#else
		uint32_t Longitude = date.TboxEcall.TBOX_MSD_AccidentLongitude; //经度 116377444
		uint32_t Latitude  = date.TboxEcall.TBOX_MSD_AccidentLatitude; //维度 40058470
		double realLongitude = (Longitude / 1000000) + ((Longitude % 1000000) / 10000.0 / 60);
		double realLatitude  = (Latitude  / 1000000) + ((Latitude  % 1000000) / 10000.0 / 60);
		Debug_Printf(PRINT_LEVEL_LOG, "realLongitude = %.6f(%x), realLatitude = %.6f(%x)\n",
				realLongitude, (uint32_t)(realLongitude * 1000000 * 3.6 + 0.5),
				realLatitude, (uint32_t)(realLatitude * 1000000 * 3.6 + 0.5));

		if(date.TboxEcall.TBOX_MSD_EcallType == 1)
		{
			date.TboxEcall.TBOX_MSD_EcallType = 0;
		}
		if(date.TboxEcall.TBOX_MSD_EcallType == 0)
		{
			date.TboxEcall.TBOX_MSD_EcallType = 1;
		}
		snprintf(str, 123,"%02X%02X%02X%02X%02X%02X00000000%08X%02X00000000%08X%08X%08X%04X%04X%s",
					MSD_version,
					car_type,
					date.TboxEcall.TBOX_MSD_EcallType,
					date.TboxEcall.TBOX_MSD_Battery,
					date.TboxEcall.TBOX_MSD_GpsValidFlag,
					date.TboxEcall.TBOX_MSD_AirbagStatus,
					(uint32_t)date.TboxEcall.TBOX_MSD_AccidentTriggerTime,
					GPS_type,
					(uint32_t)date.TboxEcall.TBOX_MSD_GpsTime,

//					(uint32_t)(realLongitude * 1000000 * 3.6 + 0.5),
//					(uint32_t)(realLatitude * 1000000 * 3.6 + 0.5),
					(uint32_t)(date.TboxEcall.TBOX_MSD_AccidentLongitude*3.6+0.5),
					(uint32_t)(date.TboxEcall.TBOX_MSD_AccidentLatitude*3.6+0.5),
					date.TboxEcall.TBOX_MSD_VehicleSpeed,
					date.TboxEcall.TBOX_MSD_AccidentAltitude,
					vin_msd
					);
#endif

		Debug_Printf(PRINT_LEVEL_LOG,"----->AUTO MSD[%d]:%s\n", strlen(str),str);
		m_log("----->AUTO MSD[%d]:%s\n", strlen(str),str);
	}
	else if(alarm_type == 5)
	{
		MSD_BEIQi msd_temp = {
				  .EcallType = 0,   //0手动
				  .AirbagStatus = date.TboxGps.TBOX_GPS_AirbagStatus,
				  .GpsValidFlag = date.TboxGps.TBOX_GPS_Valid_Flag,
				  .Battery = date.TboxGps.TBOX_GPS_Battery,
				  .AccidentTriggerTime = 0,
				  .AccidentLongitude = date.TboxGps.TBOX_GPS_Longitude,
				  .GpsTime = 0,
				  .AccidentLatitude = date.TboxGps.TBOX_GPS_Latitude,
				  .VehicleSpeed = date.WcbsEsp.WCBS_ESP5_N_VehicleSpeed,
				  .AccidentAltitude = date.TboxGps.TBOX_GPS_Altitude,
		};

		time_t  timestack;
		struct app_rtc_time tm;
		uint8_t ret = rtc_time_get(&tm);
		if (ret < 0) {
			Debug_Printf(PRINT_LEVEL_LOG, "%s ret get time fialed\r\n", __func__);
		}
		else
		{
			timestack = convertToTimestamp(tm.tm_year,tm.tm_mon,tm.tm_mday,tm.tm_hour,tm.tm_min, tm.tm_sec);
			timestack -= 8*60*60;//8小时对应的秒
			Debug_Printf(PRINT_LEVEL_LOG, "\r\n%d-%d-%d %d:%d:%d\r\n", tm.tm_year,tm.tm_mon,tm.tm_mday,tm.tm_hour,tm.tm_min, tm.tm_sec);
			msd_temp.AccidentTriggerTime = timestack ;
			msd_temp.GpsTime = timestack ;
			Debug_Printf(PRINT_LEVEL_LOG, "\r\n--->sos_timestap  %d\r\n", (uint32_t)timestack);
		}

//		snprintf(str, 123,"%02X %02x %02X %02X %02X %08X %08X %08X %02X %02X %02X %04X %02X",     //%02X %08X %08X %04X %02X",
//				msd_temp.MsdVersion, msd_temp.MessageId, msd_temp.TriggerType, msd_temp.TestCall, msd_temp.PositionCanBeTrustd,
//				msd_temp.TimeStamp, msd_temp.latitude, msd_temp.longitude, msd_temp.VehicleDirection, msd_temp.Impactposition,
//				msd_temp.GpsState, msd_temp.Speed, msd_temp.VehicleCrashed);

		//北汽MSD：
//		snprintf(str, 123,"%02X %02x %02X %02X %08X %04X %08X %04X %02X %02X",     //%02X %08X %08X %04X %02X",
//				msd_temp.EcallType, msd_temp.AirbagStatus, msd_temp.GpsValidFlag,
//				msd_temp.Battery, msd_temp.AccidentTriggerTime, msd_temp.AccidentLongitude,
//				msd_temp.GpsTime, msd_temp.AccidentLatitude, msd_temp.VehicleSpeed,

#if 0 //测试数据
		msd_temp.EcallType =0;
		msd_temp.Battery=100;
		msd_temp.GpsValidFlag=1;
		msd_temp.AirbagStatus=1;
//		msd_temp.AccidentTriggerTime=1744020563;
//		msd_temp.GpsTime=1744020563;
		msd_temp.AccidentLongitude=418874987;
		msd_temp.AccidentLatitude=123874312;
		msd_temp.VehicleSpeed=83;
		msd_temp.AccidentAltitude=1700;
#endif

		Debug_Printf(PRINT_LEVEL_LOG,"----->MANUAL MSD DBC: \r\n");
		Debug_Printf(PRINT_LEVEL_LOG,"MsdVersion          : %x\n", MSD_version);
//		Debug_Printf(PRINT_LEVEL_LOG,"MessageID           : %x\n", msd_temp.MessageId);
		Debug_Printf(PRINT_LEVEL_LOG,"AutomaticActivation : %x\n", msd_temp.EcallType);
//		Debug_Printf(PRINT_LEVEL_LOG,"TestCall            : %x\n", msd_temp.TestCall);
		Debug_Printf(PRINT_LEVEL_LOG,"GpsValidFlag        : %x\n", msd_temp.GpsValidFlag);
		Debug_Printf(PRINT_LEVEL_LOG,"TimeStamp           : %x\n", (uint32_t)msd_temp.AccidentTriggerTime);
		Debug_Printf(PRINT_LEVEL_LOG,"PositionLatitude    : %x\n", msd_temp.AccidentLatitude);
		Debug_Printf(PRINT_LEVEL_LOG,"PositionLongitude   : %x\n", msd_temp.AccidentLongitude);
		Debug_Printf(PRINT_LEVEL_LOG,"AccidentAltitude    : %x\n", msd_temp.AccidentAltitude);//高度
//		Debug_Printf(PRINT_LEVEL_LOG,"VehicleDirection    : %x\n", msd_temp.VehicleDirection);
//		Debug_Printf(PRINT_LEVEL_LOG,"ImpactPosition      : %x\n", msd_temp.Impactposition);
//		Debug_Printf(PRINT_LEVEL_LOG,"GpsValid            : %x\n", msd_temp.GpsState);
		Debug_Printf(PRINT_LEVEL_LOG,"VehicleSpeed        : %x\n", msd_temp.VehicleSpeed);
		Debug_Printf(PRINT_LEVEL_LOG,"VehicleCrashed      : %x\n", msd_temp.AirbagStatus);

		uint32_t Longitude = date.TboxGps.TBOX_GPS_Longitude; //经度 116377444
		uint32_t Latitude  = date.TboxGps.TBOX_GPS_Latitude; //维度 40058470
		double realLongitude = (Longitude / 1000000) + ((Longitude % 1000000) / 10000.0 / 60);
		double realLatitude  = (Latitude  / 1000000) + ((Latitude  % 1000000) / 10000.0 / 60);
		Debug_Printf(PRINT_LEVEL_LOG, "realLongitude = %.6f(%x), realLatitude = %.6f(%x)\n",
				realLongitude, (uint32_t)(realLongitude * 1000000 * 3.6 + 0.5),
				realLatitude, (uint32_t)(realLatitude * 1000000 * 3.6 + 0.5));

		snprintf(str, 123,"%02X%02X%02X%02X%02X%02X00000000%08X%02X00000000%08X%08X%08X%04X%04X%s",
				MSD_version,
				car_type,
				msd_temp.EcallType,
				msd_temp.Battery,
				msd_temp.GpsValidFlag,
				msd_temp.AirbagStatus,
				(uint32_t)msd_temp.AccidentTriggerTime,
				GPS_type,
				(uint32_t)msd_temp.GpsTime,

				(uint32_t)(realLongitude * 1000000 * 3.6 + 0.5),
				(uint32_t)(realLatitude * 1000000 * 3.6 + 0.5),
				msd_temp.VehicleSpeed,
				msd_temp.AccidentAltitude,
				vin_msd
				);

		Debug_Printf(PRINT_LEVEL_LOG,"----->MANUAL MSD[%d]:%s\n", strlen(str),str);
		m_log("----->MANUAL MSD[%d]:%s\n", strlen(str),str);
	}
  
//  get_vin(msd_temp.vehicle_identification);
//  memset(msd_temp.vehicle_history,0,sizeof(msd_temp.vehicle_history));
//  uint8_t vehicle_identification[35]={0};
//  uint8_t vehicle_history[45]={0};
  
//  arrayToHexString(msd_temp.vehicle_identification,vehicle_identification,17);
//  arrayToHexString(msd_temp.vehicle_history,vehicle_history,22);
  
//  if(date.msd.longitude==0  && date.msd.Rec_longitude!=0)
//  {
    
//    Debug_Printf(PRINT_LEVEL_LOG,"----->MSD_error__tcam_value_NULL_:%d\n", alarm_type);
    //    snprintf(str,123, "%02X%02X%s%08X%08X%04X%02X%04X%04X%08X%02X%s",
    //             alarm_type, msd.vehicle_attribute, vehicle_identification,
    //             msd.longitude, msd.latitude, msd.altitude,
    //             msd.optional, msd.vehicle_direction, msd.vehicle_speed, msd.speed_factor,
    //             msd.passenger_count, vehicle_history);
    //    Debug_Printf(PRINT_LEVEL_LOG,"----->OLD_MSD[%d]:%s\n", strlen(str),str);
    
//  }
//  else{
    
//	  msd_temp.altitude=(short)(date.msd.altitude & 0xFFFF);
//	  msd_temp.optional+=date.msd.marsCoordinates;
//	  msd_temp.optional+=2*date.msd.carLocatorStatUploadEn;
//	  msd_temp.optional+=4*date.msd.posCanBeTrusted;
//    snprintf(str, 123,"%02X %02X %s %08X %08X %04X %02X %04X %04X %08X %02X %08X %08X %04X",     //%02X %08X %08X %04X %02X",
//             alarm_type, date.msd.fuelType, vehicle_identification,
//             date.msd.longitude, date.msd.latitude, msd_temp.altitude,
//			 msd_temp.optional, (short)(msd.vehicle_direction& 0xFFFF), msd_temp.vehicle_speed, msd_temp.speed_factor,
//             (uint8_t)(msd_temp.passenger_count&0xFF), date.msd.Rec_longitude,date.msd.Rec_latitude,date.msd.Rec_altitude,msd_temp.optional,
//             longitude_N1,latitude_N1,altitude_N1);
//    Debug_Printf(PRINT_LEVEL_LOG,"----->MSD[%d]:%s\n", strlen(str),str);
    
//  }
  
  
}


/*****************************************************************************
 *Function   :       creat_msd
 *Description:       在有tcam数据的情况下进行组包
 *Notes      :
 * @param[in] str   存储组包后的msd数据
 * @param[in] type    报警类型
 * @return      
 *****************************************************************************/
extern DBC_DATA  dbcdata;
void creat_msd(uint8_t* str,uint8_t type)
{
	encode_msd(str, dbcdata, type);
}

/*****************************************************************************
 *Function   :       creat_simple_msd
 *Description:       在没有tcam数据的情况下进行组包
 *Notes      :
 * @param[in] msd_string   存储组包后的msd数据
 * @param[in] type    报警类型
 * @return      
 *****************************************************************************/

void creat_simple_msd(uint8_t* msd_string,uint8_t type)  
{
  return;
}

extern void MyDLCUihFrameSendApp(void);
extern void MyDLCUihFrameCreate(unsigned char *pBuffer, unsigned short usBufferLen, uint8_t dlc, uint8_t uart_id);
extern void HTDM1310_CFUN(uint8_t val);
extern AT_INFO_T at_info;
//typedef enum
//{
//	ECALL_ST_INIT = 0,     //初始态
////    ECALL_ST_BTCONNECT,   //蓝牙连接
//	ECALL_ST_ETHCONNECTING,//以太网连接中
//	ECALL_ST_ETHDISCONNECT,//以太网未连接
//	ECALL_ST_CFUN1,        //开始注网
//	ECALL_ST_REGISTER,     //已注网
//	ECALL_ST_REGISTERING,  //注网中
//	ECALL_ST_NOTREGISTER,  //未注网
//	ECALL_ST_REGISTERFAIL  //注网失败
//} AUTO_ECALL_STATE_t;
AUTO_ECALL_STATE_t ecallState = ECALL_ST_INIT;
AUTO_ECALL_STATE_t ecallLastState = ECALL_ST_INIT;
extern int  at_log;
extern uint8_t callstate;  //0未通话，1通话
char sreg_phonenum[12] = "10659401";
void reg_send(uint8_t *data,int len)
{
	sbox_cmgs_state = 1;
	m_printf("sreg len[%d];\r\n",len);
	for(int i=0;i<len;i++)
	{
		m_printf("%02x ",data[i]);
	}
	m_printf("\r\n\r\n");
	if(len > MSD_BUFFER_LEN)
	{
		sbox_cmgs_state = 0;
		Debug_Printf(PRINT_LEVEL_LOG,"regmsg too long\r\n");
		return ;
	}
	memcpy(msd, data, len);
	m_printf("sreg msd:[%s]\r\n",msd);
	creat_sms_pdu(pdu,msd, sreg_phonenum);
	/*
	 * 组包MSD
	 * 拨打ECALL
	 */

	uint8_t date[250]={0};//待发送AT缓存
		uint32_t temp=(strlen(pdu)/2)-1;
		snprintf(date, 250, "AT+CMGS=%d\r\n%s", temp,pdu);
		m_printf("aotu ecall debug - 10\r\n");
		// SCM_UART_SEND(at->str,strlen((const uint8_t *)at->str));
		uint8_t end_code[4]={0x1A,0x0D,0x0A,0};
		strcat(date,end_code);
	//				SCM_UART_SEND(pdu,strlen(pdu));
		MyDLCUihFrameCreate(date,strlen(date),3,0);//短信发送
//		sbox_cmgs_state = 1;
		m_printf("**reg SMS sended[%d]!\r\n",strlen(date));
		m_printf("%s\r\n",date);
//		gSmsSendTime = xTaskGetTickCount();
}

extern void at_chup();
void autoEcall()
{
	/* 当前正在通话
	 * 挂断当前通话
	 * 再触发ECALL
	 */
	if(callstate == 1)
	{
//		UihFrameCreate("AT+CHUP\r\n", sizeof("AT+CHUP\r\n"));
		Debug_Printf(PRINT_LEVEL_LOG, "Hang up the current call and then trigger ECALL.\n" );
		m_log("Hang up the current call and then trigger ECALL.\n");

		at_chup();
		vTaskDelay(20UL);
		for(uint8_t i = 0; i < 255; i++)
		{
			if(1 == callstate)//未结束则发
			{
				at_chup();
				vTaskDelay(20UL);
			}
			else//结束就不再发了
			{
				m_printf("i = %d\r\n",i);
				break;
			}
		}
		m_printf("\n**AT+CHUP down**\r\n");
		m_log("\n**bt AT+CHUP down**\r\n");
	}
//	at_log = 1;

	vTaskDelay(3000);
	callstate = 0;
	unsigned int len = 16;
	cfg_get_para(CFG_ITEM_SMS_FORWARD_NUM, defalut_sms_phone_number, &len);
	cfg_get_para(CFG_ITEM_CALL_CENTER_NUM, defalut_call_phone_number, &len);

	MyDLCUihFrameSendApp();
	Debug_Printf(PRINT_LEVEL_LOG, "---->AUTO ECALL:()\n");
	uint8_t defaultnum[20] = {0x00};
	memset(defaultnum, 0x20, 20);

	if(0 == memcmp(defalut_call_phone_number, defaultnum, 16))
	{
		Debug_Printf(PRINT_LEVEL_LOG, "---->AUTO ECALL INVALID, CALL NUMBER EMPTY!!!\n" );
		m_log("---->AUTO ECALL INVALID, CALL NUMBER EMPTY!!!\n");

		return;
	}
	if(0 == memcmp(defalut_sms_phone_number, defaultnum, 16))
	{
		Debug_Printf(PRINT_LEVEL_LOG, "---->AUTO ECALL INVALID, SMS NUMBER EMPTY!!!\n" );
		m_log("---->AUTO ECALL INVALID, SMS NUMBER EMPTY!!!\n");
	}
	else
	{
		uint8_t AUTOCALL = 6;
		creat_msd(msd, AUTOCALL);

	creat_sms_pdu(pdu,msd, defalut_sms_phone_number);

	/*
	 * 通知APP进入到通话界面
	 * 此处接口请放到can_mgr.c 的第490行
	 */

	/*
	 * 组包MSD
	 * 拨打ECALL
	 */
	uint8_t date[250]={0};//待发送AT缓存
	uint32_t temp=(strlen(pdu)/2)-1;
	snprintf(date, 250, "AT+CMGS=%d\r\n%s", temp,pdu);
	m_printf("aotu ecall debug - 10\r\n");
	// SCM_UART_SEND(at->str,strlen((const uint8_t *)at->str));
	uint8_t end_code[4]={0x1A,0x0D,0x0A,0};
	strcat(date,end_code);
//				SCM_UART_SEND(pdu,strlen(pdu));
	MyDLCUihFrameCreate(date,strlen(date),3,0);//短信发送
	m_printf("**AUTOECALL SMS sended[%d]!\r\n",strlen(date));
	gSmsSendTime = xTaskGetTickCount();
	}

	//短信、电话之间延时
	vTaskDelay(5000);
	//VOICE设置：
	static bool soscallflag = 1;//call前设置一次
	if(soscallflag)
	{
		soscallflag = 0;
		atdflag = 0;
		MyDLCUihFrameCreate("AT^VOICEMODE=1\r\n",strlen("AT^VOICEMODE=1\r\n"),1,0);
	}
	m_printf("**start AUTOECALL atd!\r\n");
	//执行SOS电话：
	char soscall[18] = "ATD";
	const char *suffix = ";\r\n";
	if (strlen("ATD") + strlen(defalut_call_phone_number) + strlen(suffix) >= 18) {
			Debug_Printf(PRINT_LEVEL_LOG, "Resulting string would exceed buffer size.\n");
		return;
	}
//	uint8_t phonenumber[12]={0};
//	for(int i=0;i<11;i++)
//	{
//		phonenumber[i] = dbcdata.MsdInfo.EcallPhone[i] + 0x30;
//	}
//	strncat(soscall, phonenumber,11);
	strncat(soscall, defalut_call_phone_number, 11);
	strcat(soscall, suffix);
//		char soscall[18] = "ATD15586196038;\r\n";
	Debug_Printf(PRINT_LEVEL_LOG, "\n**AUTOECALL CALL to:%s...\n",soscall);
	UihFrameCreate("AT^VOICEMODE=1\r\n", sizeof("AT^VOICEMODE=1\r\n"));vTaskDelay(500UL);
	m_log("\n**AUTOECALL CALL to:%s...\n",soscall);
	MyDLCUihFrameCreate(soscall,strlen(soscall),2,0);
}

void ecall_state_rigger()
{
	msg_heard ecall;
	ecall.type = AUTOECALL;
	ecall.len = 0;
	xQueueSend(que_to_ECALL, &ecall, 1);
	memset(&ecall, 0, sizeof(msg_heard));
}

extern TimerHandle_t req_eth_connect;
void req_ivi_eth_connect_start()
{
	if( req_eth_connect != NULL && xTimerIsTimerActive(req_eth_connect) == pdFALSE )
	{
		xTimerStart(req_eth_connect, 0);
	}
}

void req_ivi_eth_connect_stop()
{
	if( req_eth_connect != NULL && xTimerIsTimerActive(req_eth_connect) == pdTRUE )
	{
		xTimerStop(req_eth_connect, 0);
	}
}

uint8_t current_creg = 1;
uint8_t last_creg = 0;
uint8_t last_eth = 1;
uint8_t last_cfun = 0;

uint8_t ecall_trigger_tt_refresh()
{
    return (GetSboxStatus(SBOX_ST_TTNETWORK));
}

void printf_bt_tt_state(uint8_t current_eth)
{
	current_creg = ecall_trigger_tt_refresh();

	if((current_eth != last_eth) || (current_creg != last_creg) || (at_info.cfun != last_cfun) || (ecallState != ecallLastState))
	{
		Debug_Printf(PRINT_LEVEL_LOG,"eth %d, cfun %d, ttnetwork %d, csq %d, ecallState %d\r\n", current_eth, at_info.cfun, current_creg, at_info.sig_level, ecallState);
		m_log("eth %d, cfun %d, ttnetwork %d, csq %d, ecallState %d\r\n", current_eth, at_info.cfun, current_creg, at_info.sig_level, ecallState);
	}
	//Debug_Printf(PRINT_LEVEL_LOG,"ecallState %d\r\n", ecallState);

	last_cfun = at_info.cfun;
	last_eth = current_eth;
	last_creg = current_creg;
}

void restore_ecall()
{
	ecallState = ECALL_ST_INIT;

	/* 通知ECALL触发短信及紧急呼叫业务 */
	msg_heard ecall;
	ecall.type = AUTOECALL;
	ecall.len = 0;
	xQueueSend(que_to_ECALL, &ecall, 1);
	memset(&ecall, 0, sizeof(msg_heard));
}

uint8_t bt_disconnect_printf_flag = 1;
uint8_t tt_registering__printf_flag = 1;
extern void MyDLCUihFrameSendApp(void);
extern void MyDLCUihFrameCreate(unsigned char *pBuffer, unsigned short usBufferLen, uint8_t dlc, uint8_t uart_id);
extern void BT_UART_SEND(const char *buf, int len);
extern uint8_t gMsdEcallState;
/*****************************************************************************
 *Function   :       can_task_at
 *Description:       根据其他模块发送的消息队列信息，进行不同的处理
 *Notes      :
 * @param[in] msd_string   存储组包后的msd数据
 * @param[in] type    报警类型
 * @return      
 *****************************************************************************/
//extern callstate;  //0未通话，1通话
static void  ecall_statue_func()
{
  msg_heard  recvmsg;
  if(xQueueReceive(que_to_ECALL, &recvmsg,1))
  {
    switch (recvmsg.type)
    {    
      
      
    case  0:   //answer
      {
        Debug_Printf(PRINT_LEVEL_LOG,"------>CAN_ECALL:\r\n");
        creat_simple_msd(msd,recvmsg.type);    
        creat_short_msg(msd,sizeof(msd),shortmsg,0);
        creat_sms_pdu(pdu,shortmsg,defalut_phone_number);      
        sms_enqueue(pdu,strlen(pdu));
        //  at_send_sms(pdu,strlen(pdu));
        
        break;
      }	
    case  MANUALECACLL:
	{
//		 at_log = 1;
		vTaskDelay(2000);
		 callstate = 0;
		 Debug_Printf(PRINT_LEVEL_LOG, "---->MANUAL ECALL:\n" );

//		unsigned int len = 20;
//		cfg_get_para(CFG_ITEM_ECALL_PHONE, defalut_call_phone_number,&len);
//		cfg_get_para(CFG_ITEM_SMS_NUMBER, defalut_sms_phone_number,&len);
		 unsigned int len = 16;
		 cfg_get_para(CFG_ITEM_SMS_FORWARD_NUM, defalut_sms_phone_number, &len);
		 cfg_get_para(CFG_ITEM_CALL_CENTER_NUM, defalut_call_phone_number, &len);

	    uint8_t defaultnum[20] = {0x00};
		memset(defaultnum, 0x20, 20);
		if(0 == memcmp(defalut_call_phone_number, defaultnum, 16))
		{
			Debug_Printf(PRINT_LEVEL_LOG, "---->MANUAL ECALL INVALID, CALL NUMBER EMPTY!!!\n" );
			m_log("---->MANUAL ECALL INVALID, CALL NUMBER EMPTY!!!\n");

			return;
		}
		if(0 == memcmp(defalut_sms_phone_number, defaultnum, 16))
		{
			Debug_Printf(PRINT_LEVEL_LOG, "---->MANUAL ECALL INVALID, SMS NUMBER EMPTY!!!\n" );
			m_log("---->MANUAL ECALL INVALID, SMS NUMBER EMPTY!!!\n");
		}
		else
		{
			uint8_t MANUALCALL = 5;
			creat_msd(msd, MANUALCALL);
			creat_sms_pdu(pdu,msd, defalut_sms_phone_number);

			/*
			 * 组包MSD
			 * 拨打ECALL
			 */
			uint8_t date[250]={0};//待发送AT缓存
			uint32_t temp=(strlen(pdu)/2)-1;
			snprintf(date, 250, "AT+CMGS=%d\r\n%s", temp,pdu);
			// SCM_UART_SEND(at->str,strlen((const uint8_t *)at->str));
			uint8_t end_code[4]={0x1A,0x0D,0x0A,0};
			strcat(date,end_code);
	//				SCM_UART_SEND(pdu,strlen(pdu));
			m_printf("\n**MANUALECACLL - AT_len[%d]**\r\n",strlen(date));
			MyDLCUihFrameCreate(date,strlen(date),3,0);//短信发送

			gSmsSendTime = xTaskGetTickCount();
		}	
		//短信、电话之间延时
		vTaskDelay(5000);
		//VOICE设置：
		static bool soscallflag = 1;//call前设置一次
		if(soscallflag)
		{
			soscallflag = 0;
			atdflag = 0;
			MyDLCUihFrameCreate("AT^VOICEMODE=1\r\n",strlen("AT^VOICEMODE=1\r\n"),1,0);
			m_printf("\n**now sos,do AT^VOICEMODE=1!**\r\n");
		}
		//执行SOS电话：
		char soscall[18] = "ATD";
		const char *suffix = ";\r\n";
		if (strlen("ATD") + strlen(defalut_call_phone_number) + strlen(suffix) >= 18) {
				Debug_Printf(PRINT_LEVEL_LOG, "Resulting string would exceed buffer size.\n");
			return;
		}
		strcat(soscall, defalut_call_phone_number);
		strcat(soscall, suffix);
//		char soscall[18] = "ATD15586196038;\r\n";
		UihFrameCreate("AT^VOICEMODE=1\r\n", sizeof("AT^VOICEMODE=1\r\n"));vTaskDelay(500UL);
		MyDLCUihFrameCreate(soscall,strlen(soscall),2,0);
    	break;
	}
    case  AUTOECALL:
	{
		autoEcallPrintfCnt++;
		gMsdEcallState = 1;

		if(ecallState == ECALL_ST_INIT)
		{
			tt_registering__printf_flag = 1;
			bt_disconnect_printf_flag = 1;
		}
		/*
		 * 通知APP进入到通话界面
		 * 此处接口请放到can_mgr.c 的第490行
		 */
//		callstate = 1;
//		uint8_t btConnect = GetSboxStatus(SBOX_ST_BTCONNECT);
		uint8_t cfun1 = GetSboxStatus(SBOX_ST_TTNETWORK);
		uint8_t ethConnect = 0;
		
//		if(btConnect != 0)
//		{
//			BT_UART_SEND("AT#CD\r\n", strlen("AT#CD\r\n"));//断连
//			Debug_Printf(PRINT_LEVEL_LOG,"is not car, AT#CD!!!\r\n");
//			m_log("is not car, AT#CD!!!\r\n");
//		}
		extern uint8_t link_select;
		extern int lwip_connect_icc;
		link_select = 1;
		
		if(lwip_connect_icc < 0)
		{
			ethConnect = 0;
		}
		else
		{
			ethConnect = 1;
		}

//		if(autoEcallPrintfCnt % 20 == 0)
//		{
//			Debug_Printf(PRINT_LEVEL_LOG,"ethConnect %d  cfun1 = %d  network = %d  link_select = %d.\r\n", ethConnect ,at_info.cfun, cfun1, link_select);
//			m_log("ethConnect %d  cfun1 = %d  network = %d  link_select = %d.\r\n", ethConnect ,at_info.cfun, cfun1, link_select);
//		}
		printf_bt_tt_state(ethConnect);

		if(ethConnect == 0 && ecallState == ECALL_ST_BTCONNECTING)
		{
			ethConnect = 0xff; //连接中
		}

		if(at_info.cfun == 0)
		{
			UpdateSboxStatus(SBOX_ST_TTNETWORK, 1);
		    cfun1 = GetSboxStatus(SBOX_ST_TTNETWORK);
//			break;
		}

		switch(ethConnect)
		{
			case 1:
			{
				/* 以太网连接 */
				switch(cfun1)
				{
					case 2:
					{
						if(autoEcallPrintfCnt % 100 == 0)
						{
							Debug_Printf(PRINT_LEVEL_LOG,"ECALL_ST_REGISTERING.\r\n");
//							m_log("ECALL_ST_REGISTERING.\r\n");
						}
						ecallState = ECALL_ST_REGISTERING;
						break;
					}
					case 3:
					{
						Debug_Printf(PRINT_LEVEL_LOG,"ECALL_ST_REGISTERFAIL.\r\n");
//						m_log("ECALL_ST_REGISTERFAIL.\r\n");
						ecallState = ECALL_ST_REGISTERFAIL;
						break;
					}
					case 4:
					{
						Debug_Printf(PRINT_LEVEL_LOG,"ECALL_ST_REGISTER.\r\n");
//						m_log("ECALL_ST_REGISTER.\r\n");
						ecallState = ECALL_ST_REGISTER;
						break;
					}
					case 1:
					{
						if(autoEcallPrintfCnt % 100 == 0)
						{
							Debug_Printf(PRINT_LEVEL_LOG,"ECALL_ST_NOTREGISTER.\r\n");
//							m_log("ECALL_ST_NOTREGISTER.\r\n");
						}
						if(ecallState < ECALL_ST_CFUN1)
						{
							ecallState = ECALL_ST_NOTREGISTER;
						}
						break;
					}
					default:break;
				}
				break;
			}
			case 0:
			{
				/* spp蓝牙未连接 */
				if(autoEcallPrintfCnt % 100 == 0)
				{
					Debug_Printf(PRINT_LEVEL_LOG,"ECALL_ST_ETHDISCONNECT.\r\n");
//					m_log("ECALL_ST_ETHDISCONNECT.\r\n");
				}
				ecallState = ECALL_ST_BTDISCONNECT;
				break;
			}
			default:break;
		}

		switch(ecallState)
		{
			case ECALL_ST_INIT:
			{

				break;
			}
//			case ECALL_ST_BTCONNECT:
//			{
//
//				break;
//			}
			case ECALL_ST_BTCONNECTING:
			{
//				if(autoEcallPrintfCnt % 100 == 0)
//				{
//					Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> eth connecting.\r\n");
//					m_log("auto ecall trigger--> eth connecting.\r\n");
//				}

				if(bt_disconnect_printf_flag == 1)
				{
					Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> eth connecting.\r\n");
					m_log("auto ecall trigger--> eth connecting.\r\n");
					bt_disconnect_printf_flag = 0;
				}

//				req_ivi_bt_connect();
//				req_ivi_eth_connect_start();

				ecall_state_rigger();
				break;
			}
			case ECALL_ST_BTDISCONNECT:
			{
				Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> eth disconnect.\r\n");
				m_log("auto ecall trigger--> eth disconnect.\r\n");
				bt_disconnect_printf_flag = 1;
				ecallState = ECALL_ST_BTCONNECTING;

//				req_ivi_bt_connect();
//				req_ivi_eth_connect_start();

				ecall_state_rigger();
				break;
			}
			case ECALL_ST_CFUN1:
			{
				Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> eth connect but not cfun1,try do :CFUN=1.\r\n");
				m_log("auto ecall trigger--> eth connect but not cfun1,try do :CFUN=1.\r\n");
				tt_registering__printf_flag = 1;
				ecallState = ECALL_ST_REGISTERING;

				if(at_info.cfun == 0)
				{
					Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> do :CFUN=1.\r\n");
					m_log("auto ecall trigger--> do :CFUN=1.\r\n");
					HTDM1310_CFUN(1);
				}
				else
				{
					Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> now CFUN=1.\r\n");
					m_log("auto ecall trigger--> now CFUN=1.\r\n");
				}

				ecall_state_rigger();
				break;
			}
			case ECALL_ST_REGISTER:
			{
				Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> ecalling...\r\n");
				m_log("auto ecall trigger--> ecalling...\r\n");
				ecallState = ECALL_ST_END;
				autoEcall();
				break;
			}
			case ECALL_ST_REGISTERING:
			{
//				if(autoEcallPrintfCnt % 100 == 0)
//				{
//					Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> registering.\r\n");
//					m_log("auto ecall trigger--> registering.\r\n");
//				}
				if(tt_registering__printf_flag == 1)
				{
					Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> registering.\r\n");
					m_log("auto ecall trigger--> registering.\r\n");
					tt_registering__printf_flag = 0;
				}

				if((at_info.cfun == 0) && (autoEcallPrintfCnt % 120 == 0) && (1 == SCM_START_FLAGE))
				{
					Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> registering. -->notregister.\r\n");
					m_log("auto ecall trigger--> registering. -->notregister.\r\n");

					ecallState = ECALL_ST_NOTREGISTER;
				}

				ecall_state_rigger();
				break;
			}
			case ECALL_ST_NOTREGISTER:
			{
				Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> notregister, go to cfun1.\r\n");
				m_log("auto ecall trigger--> notregister, go to cfun1.\r\n");
				ecallState = ECALL_ST_CFUN1;

				ecall_state_rigger();
				break;
			}
			case ECALL_ST_REGISTERFAIL:
			{
				Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> register fail.\r\n");
				m_log("auto ecall trigger--> register fail.\r\n");
				ecallState = ECALL_ST_FAILD;

				break;
			}
			case ECALL_ST_FAILD:
			{
				PamBuffer.bat_param_mon = 0xA6;
				write_param();
				break;
			}
			case ECALL_ST_END:
			{
				/*
				 * 触发ecall后，认为本轮ecall结束
				 */
				Debug_Printf(PRINT_LEVEL_LOG,"auto ecall trigger--> register end.\r\n");
				m_log("auto ecall trigger--> register end.\r\n");
				break;
			}
			default:break;
		}

		ecallLastState = ecallState;
		break;
	}
    default:
      //from can
      break;
    }
    //    Debug_Printf(PRINT_LEVEL_LOG,"at send queue test end\n");
  }
  
}

/*****************************************************************************
 *Function   :       save_old_msd_handle
 *Description:       定时调用，保存最新的定位信息数据据
 *****************************************************************************/
void save_old_msd_handle()
{
  longitude_N2=longitude_N1;
  latitude_N2=latitude_N1;
  altitude_N2=altitude_N1;
  optional_N2= optional_N1;
  get_GPS_date(&longitude_N1,&latitude_N1,&altitude_N1);
}

/*****************************************************************************
 *Function   :       ecall_run
 *Description:     给需要循环调用的函数提供的接口
 *****************************************************************************/
void ecall_run()
{
  
  ecall_statue_func();
  //register_net();
}
/*
struct rtc_time tm;

ret = sdrv_rtc_get_time(&g_rtc_config, &tm);

if (ret < 0) {
Debug_Printf(PRINT_LEVEL_LOG, "%s ret get time fialed\r\n", __func__);
    }

Debug_Printf(PRINT_LEVEL_LOG, "time info %d-%d-%d %d:%d:%d\r\n",
tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min,
tm.tm_sec);


短消息必须获得时间戳
*/




/*****************************************************************************
 *Function   :       creat_short_msg
 *Description:       日志写入
 *Notes      :
 * @param[in] msd_string   需要进行短消息编码的msd数据
 * @param[in] msd_len    msd数据长度
 * @param[in] shortmsg    存储编码后的短消息信息
 * @param[in] type    载荷类型
 * @return      
 *****************************************************************************/
void creat_short_msg(uint8_t* msd_string,uint32_t msd_len ,uint8_t* shortmsg,uint8_t type)
{
  short_msg  msg;
  int ret=0;
  msg.package_type=0x36;
  msg.remaining_length=msd_len+13;//0x4a
  msg.time=0x04D99FA0; //需改改变的地方
  msg.longitude=0;
  msg.latitude=0;  //weidu  
  msg.payload_type=type;//负载格式也需要更改  0-MSD 1-短信 2-注册
  time_t  timestack;
  struct app_rtc_time tm;
  
  ret = rtc_time_get(&tm);
  
  if (ret < 0) {
    Debug_Printf(PRINT_LEVEL_LOG, "%s ret get time fialed\r\n", __func__);
  }
  else
  {
    timestack=convertToTimestamp(tm.tm_year+1900,tm.tm_mon+1,tm.tm_mday,tm.tm_hour,tm.tm_min, tm.tm_sec);
    //Debug_Printf(PRINT_LEVEL_LOG, "--->short_msg_timestap  %d\r\n", timestack);
    
  }
  if(msd_string==NULL)
  {
    Debug_Printf(PRINT_LEVEL_LOG,"----->MSD is empty");
  }
  memcpy(msg.payload_content,msd_string,msd_len);
  snprintf(shortmsg,31+msd_len,"%02X%02X%08X%08X%08X%02X%s",msg.package_type
           ,msg.remaining_length,(uint32_t)(timestack &0xFFFFFFFF),msg.longitude,msg.latitude,msg.payload_type,msd_string
             );
  
  //Debug_Printf(PRINT_LEVEL_LOG,"----->shortmsg[%d]:%s\n", strlen(shortmsg),shortmsg);
  
  //strcpy(msg.payload_content,msd);
  
  return ;   
}
/*
注册上网：
未注册上网才需要注册上网
每次唤醒->正常运行仅注册一次
vin-17+sbox state-1+sbo regiser-1   只sboxtype是变动的，regiser是不变的
364A0000000000000000000000000230313233343536373839616263646567663030


----->shortmsg[68]:364A0000000000000000000000000230313233343536373839616263646567663030
----->send_at:AT+CMGS=188  
0031000B915170425336F30000C444331B2D0883C16030180C0683C16030180C0683C16030180C0693CD60B3D84C369BCD68B3DACC36BBCD70B39C2D6693D966369AAD66BBD96C33D80C0630313233343536373839616263646567663030 
*/
int sbox_register_status=0;//1未已经注册
int sbox_type=1;//1为天通模块
/*****************************************************************************
 *Function   :       register_net
 *Description:       卫星模块注册网络函数
 *Notes      : 
 *****************************************************************************/
void  register_net()
{
  char temp[20]={0};
  char shor_msg[60]={0};
  char   pdu[120]={0};
  //creat_short_msg
  if(sbox_register_status==0 && SCM_START_FLAGE==1 && at_info.op_mode==1)
  {
//    RtcInit();
    get_vin(temp);
    uint8_t vehicle_identification[40]={0}; //17x2+1=35
    arrayToHexString(temp,vehicle_identification,17);
    if(sbox_type==0)
    {
      strcat(vehicle_identification,"0000");
    }
    else
    {
      strcat(vehicle_identification,"0100");
    }
    PamBuffer.module_param.PlatformRegist = 1;
    creat_short_msg(vehicle_identification,40,shor_msg,2);
    creat_sms_pdu(pdu,shor_msg,defalut_phone_number);
    sms_enqueue(pdu,strlen(pdu));
    // at_send_sms(pdu,strlen(pdu));
    sbox_register_status=1;
  }
  else
  {
    return ;
  }
  
}



/*--------------------------------shell function-----------------------------------------------------------*/
//extern  MsdEvent_Warning msdevent_waning[7]
//void shell_creat_dbc_msd()
//{
//  int i=0;
//  for(;i<5;i++)
//  {
//    msdevent_waning[i].msd.latitude=0x12345678;
//    msdevent_waning[i].msd.altitude=0x9abcdef1;
//    
//  }
//  
//  
//}
////PamBuffer
//void shell_creat_vin()
//{
//  strcpy(PamBuffer.config_param.vin,"0123456789abcdegf");
//  WriteIntWorkFlash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
//  Debug_Printf(PRINT_LEVEL_DEBUG,"PamBuffer.config_param.vin:%s\r\n", PamBuffer.config_param.vin);
//  
//}
//
//void  printf_ecall_info()
//{
//  Debug_Printf(PRINT_LEVEL_DEBUG,"ECALL:HvBattLimnIndcn_CNT:%d\r\n", ecall_info.HvBattLimnIndcn_CNT);
//  Debug_Printf(PRINT_LEVEL_DEBUG,"ECALL:Co2WarnForTelm_CNT:%d\r\n", ecall_info.Co2WarnForTelm_CNT);
//  Debug_Printf(PRINT_LEVEL_DEBUG,"ECALL:Stolen_CNT:%d\r\n", ecall_info.Stolen_CNT);
//  Debug_Printf(PRINT_LEVEL_DEBUG,"ECALL:Trailing_CNT:%s\r\n", ecall_info.Trailing_CNT);
//  Debug_Printf(PRINT_LEVEL_DEBUG,"ECALL:MANUAL_CNT:%d\r\n", ecall_info.MANUAL_CNT);
//  Debug_Printf(PRINT_LEVEL_DEBUG,"ECALL:AUTOCALL_CNT:%s\r\n", ecall_info.AUTOCALL_CNT);
//  
//}
