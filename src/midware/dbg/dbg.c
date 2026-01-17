#include "./dbg.h"
#include <FreeRTOS.h>
#include "sbox_driver.h"
#include "stdarg.h"
//#include <task.h>
//#include <queue.h>
#include "global.h"
#include "ringbuffer_ex.h"
#include "../flash/flash.h"
#include "../exflash/exflash.h"
//#include "../gps/gps.h"
//#include "../midware/can/SBOX_0828_6.h"
#include "../pm/power.h"
//#include "semphr.h"
#include "../midware/fatfs/ff.h"
#include "../interface/uart/uart_interface.h"
#include "../adc/adc.h"
#include "../rtc/rtc.h"
#include "../include/at.h"
#include "../cfg/cfg_api.h"
#include "../cfg/cfg_para.h"
#include "../app/log/log.h"
#include "candbc_set.h"
#include "../app/tboxcan/CANFD_V1.2.1_20240831.h"
#include "../app/battery/battery.h"
#include "../interface/gpio/gpio_interface.h"
#include "../app/stcm/scmup.h"
#include "../midware/funcfg/funcfg.h"

#define MAJOR_VER S_VER    //"JIETU V0.00"
//#define MINOR_VER "V20250414_1"
//#define DBC_VER   "BJEV_B60VS_TCANFD_SBOX_CANFD_V3.5_20250123"

unsigned int mask;
#define TASK_SYS_EVENT_READ   (1<<17)
#define SHELL_EVENT_READ kernelSetTaskEvent(&mask,TASK_SYS_EVENT_READ)

volatile unsigned char g_xModemCommEnable;
uint8_t recvBuff[2048];
__attribute__ ((section(".my_data1")))uint8_t recvPipe[2048];
__attribute__ ((section(".my_data1")))uint16_t recvPtr = 0;
__attribute__ ((section(".my_data1")))ringbuffer_t dbg_rx_ring;

__attribute__ ((section(".my_data1")))uint8_t dbg_uart_user_buffer[DBG_UART_LEN];
extern void  spp_protocol_send(uint8_t *data, uint8_t len);
uint8_t gFlashFaild = 0;
extern uint8_t gReturnEcallToApp;
extern uint8_t g_BT_rebootcount;
extern int cfg_set_by_id(CFG_PARA_ITEM_ID id, void *data, unsigned int len, unsigned char silent);
extern char sreg_phonenum[12];
void ShellPrintf(uint8_t cmdSource,uint32_t instance,const char *buf, int len)
{
	if(gEnginnerModeFlag == 1)
	{
		ble_printf(buf);
	}
	else
	{
		uint32_t cnt = 0;
		while (uart_txfifo_empty_interface(DEBUG_UART) != true)
		{
			cnt++;
			if(cnt > 0xffff)
			{
				break;
			}
		}
		uart_transmit_interface(DEBUG_UART, buf, len, 1000000);
	}
}

void reset( uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	sys_reset();
}

//__attribute__ ((section(".my_data")))uint8_t uart_out_data[350];
void dbg_uart_printf(void *fmt, ...)
{
    if(g_xModemCommEnable)
    {
      return;
    }

    va_list arg;
    uint8_t *uart_out_data = NULL;
    uart_out_data = pvPortMalloc(sizeof(uint8_t) * 500);
    if(uart_out_data == NULL)
	{
		const uint8_t cmd[] = "malloc failed\n";
		while (uart_txfifo_empty_interface(DEBUG_UART) != true)
		{
			vTaskDelay(1);
		}
		uart_transmit_interface(DEBUG_UART, (uint8_t *)cmd,strlen((char *)cmd),1000000);
		va_end(arg);
		return;
	}
    memset((void*)uart_out_data,0,500);
    /* UART Print */
    va_start(arg, fmt);
    vsprintf((char*)&uart_out_data[0], (char*)fmt, arg);
    if(uart_out_data[499] != 0)
    {
//        dubg_cnt ++;
//        Debug_Printf(PRINT_LEVEL_LOG, "dubg_cnt = %d\r\n", dubg_cnt);
        return;
    }
//    while (uart_txfifo_empty_interface(DEBUG_UART) != true) {};

    	while (uart_txfifo_empty_interface(DEBUG_UART) != true)
    	{

    		vTaskDelay(1);
    	}
    uart_transmit_interface(DEBUG_UART, (uint8_t *)uart_out_data,strlen((char *)uart_out_data),1000000);
    va_end(arg);
    vPortFree(uart_out_data);
}

void ble_uart_printf(void *fmt, ...)
{
    va_list arg;
    uint8_t *uart_out_data = NULL;
    uart_out_data = pvPortMalloc(sizeof(uint8_t) * 350);
    memset((void*)uart_out_data,0,350);
    /* UART Print */
    va_start(arg, fmt);
    vsprintf((char*)&uart_out_data[0], (char*)fmt, arg);
    if(uart_out_data[349] != 0)
    {
//        dubg_cnt ++;
//        Debug_Printf(PRINT_LEVEL_LOG, "dubg_cnt = %d\r\n", dubg_cnt);
        return;
    }
//    while (uart_txfifo_empty_interface(DEBUG_UART) != true) {};
//    uint32_t cnt = 0;
//    	while (uart_txfifo_empty_interface(DEBUG_UART) != true)
//    	{
//    		cnt++;
//    		if(cnt > 0xffff)
//    		{
//    			break;
//    		}
//    	}

    	spp_protocol_send(uart_out_data, 160);
//    	spp_protocol_send(&uart_out_data[160], 160);
//    uart_transmit_interface(DEBUG_UART, (uint8_t *)uart_out_data,strlen((char *)uart_out_data),1000000);
    va_end(arg);
    vPortFree(uart_out_data);
}


/* command list */
typedef struct
{
    const char cmdName[100];
    const void * cmdHandler;
    char cmdHelp[20];
} commandStruct;

/* shell cmd */
typedef struct
{
    unsigned char used;
    unsigned char name[16];
    unsigned int  cmdNum;
    commandStruct *cmdList;
} ShellStruct;

/* shell list */
ShellStruct shellList[1];
unsigned int addShellList( ShellStruct *pShell )
{
    unsigned int i;

    for ( i = 0; i < sizeof( shellList ) / sizeof( shellList[0]); i++ )
    {
        if ( shellList[i].used == 0 )
        {
            shellList[i].used    = 1;
            shellList[i].cmdList = pShell->cmdList;
            shellList[i].cmdNum  = pShell->cmdNum;

            memcpy( shellList[i].name, pShell->name, sizeof( pShell->name ) - 1 );

            return 0;
        }
    }

    return 1;
}

void sys_sleep_ms(uint32_t ms)
{
    vTaskDelay(ms);
}


/* show version */
extern void shcmd_autosarinfo();
extern void showVersion( uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
    Debug_Printf(PRINT_LEVEL_LOG,"mcu_version:%s %s\r\n",funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].mcu_major_ver,
    		funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].mcu_minor_ver);
    Debug_Printf(PRINT_LEVEL_LOG,"dbc_version:%s\r\n",DBC_VER);
//    shcmd_autosarinfo();
    return;
}
//static void reset( uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
//{
//	log_close();
//	sys_reset();
//    return;
//}

static void getrtctime(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
    int32_t ret = -1;
    struct app_rtc_time tm;

    ret = rtc_time_get(&tm);

    if (ret < 0) {
        Debug_Printf(PRINT_LEVEL_LOG, "%s ret get time fialed\r\n", __func__);
    }

    Debug_Printf(PRINT_LEVEL_LOG, "time info %d-%d-%d %d:%d:%d\r\n",
                tm.tm_year, tm.tm_mon, tm.tm_mday, tm.tm_hour, tm.tm_min,
                tm.tm_sec);
    return;
}

extern void rtc_init(void);
static void setrtctime(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
    rtc_init();
    return;
}

static void checkadc(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	Get_ADC_VOL();
    Debug_Printf(PRINT_LEVEL_LOG, "BAT_VOL:  %dmv\r\n", Get_BAT_VOL());
    Debug_Printf(PRINT_LEVEL_LOG, "VIN_VOL:  %dmv\r\n", Get_VIN_VOL());
    Debug_Printf(PRINT_LEVEL_LOG, "BAT_Temperature:  %d\r\n", getBATTemperature());

    if(Get_BAT_status() == BAK_NORMAL)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "BAK_NORMAL\r\n");
    }
    else if(Get_BAT_status() == BAK_OPEN)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "BAK_OPEN\r\n");
    }
    else
    {
        Debug_Printf(PRINT_LEVEL_LOG, "BAK_SHORT\r\n");
    }

    if(check_vin_status() == VIN_STATUS_OK)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "VIN_OK\r\n");
    }
    else
    {
        Debug_Printf(PRINT_LEVEL_LOG, "VIN_ERROR\r\n");
    }

    if(check_gps_ant() == GNSS_ANT_STATUS_OK)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "GNSS_ANT_OK\r\n");
    }
    else if(check_gps_ant() == GNSS_ANT_STATUS_SHORT)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "GNSS_ANT_STATUS_SHORT\r\n");
    }
    else if(check_gps_ant() == GNSS_ANT_STATUS_OPEN)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "GNSS_ANT_STATUS_OPEN\r\n");
    }
    else
    {
        Debug_Printf(PRINT_LEVEL_LOG, "GNSS_ANT_STATUS_UNKNOW\r\n");
    }

    if(check_TT_ant() == TT_ANT_STATUS_OK)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "TT_ANT_OK\r\n");
    }
    else if(check_TT_ant() == TT_ANT_STATUS_SHORT)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "TT_ANT_STATUS_SHORT\r\n");
    }
    else if(check_TT_ant() == TT_ANT_STATUS_OPEN)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "TT_ANT_STATUS_OPEN\r\n");
    }
    else
    {
        Debug_Printf(PRINT_LEVEL_LOG, "TT_ANT_STATUS_UNKNOW\r\n");
    }



//    if(BAT_get_health() == true)
//    {
//        Debug_Printf(PRINT_LEVEL_LOG, "BAT_health : true\r\n");
//    }
//    else
//    {
//        Debug_Printf(PRINT_LEVEL_LOG, "BAT_health : false\r\n");
//    }
    return;
}

static void setio(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	int device;
	int state;

	sscanf((char const*)argv[0], "%u", &device );
	sscanf((char const*)argv[1], "%u", &state );

	PowerCtrlX(device,state);
	return;
}
/* Exported constants : Xmodem~{P-Ri5DO`9X?XVFWV7{6(Re~} ---------------------------*/
#define XMODEM_SOH                  0x01    /* ~{4+Jd~}128~{WV=ZFt6/1jV>~}  */
#define XMODEM_STX                  0x02    /* ~{4+Jd~}1024~{WV=ZFt6/1jV>~} */
#define XMODEM_EOT                  0x04    /* ~{4+Jd=aJx~} */
#define XMODEM_ACK                  0x06    /* ~{S&4p~}     */
#define XMODEM_NAK                  0x15    /* ~{7GS&4p~}   */
#define XMODEM_CAN                  0x18    /* ~{H!O{4+Jd~} */
#define XMODEM_CTRLZ                0x1A    /* ~{J}>]Ln3d~} */
#define XMODEM_C   (0x43)

/* Exported constants --------------------------------------------------------*/
#define XMODEM_TX_STATE_WAIT_SOH    0
#define XMODEM_TX_STATE_SEND_DAT    1
#define XMODEM_TX_STATE_WAIT_ACK    2
#define XMODEM_TX_STATE_WAIT_EOT    3

#define xmodeTimeout 100
void dbg_uart_init()
{
    clear_ringBuffer(&dbg_rx_ring);
}
uint32_t dbg_uart_send(const uint8_t *buffer, uint32_t size)
{
    while (uart_txfifo_empty_interface(DEBUG_UART) != true) {};
    uart_transmit_interface(DEBUG_UART, (uint8_t *)buffer,1, 1000000);
    return 0;
}
uint32_t dbg_uart_recv(uint8_t *buffer, uint32_t size)
{
    uint32_t len;
    len = read_ringBuffer(buffer, size, &dbg_rx_ring);
    return len;
}
/* update from bin : xmodem  */

unsigned short calCRC16(const unsigned char *data, signed int len)
{
    unsigned int i;
    unsigned short crc = 0;
    while (--len >= 0)
    {
        i = 8;
        crc = crc ^ (((unsigned short) * data++) << 8);

        do
        {
            if (crc & 0x8000)
            {
                crc = (crc << 1) ^ 0x1021;
            }
            else
            {
                crc = crc << 1;
            }
        }
        while (--i);
    }
    return crc;
}
uint32_t driverGetUptime( void )
{
    return xTaskGetTickCount() / 10;
}
static int xbin_boot(uint8_t cmdSource,uint32_t instance ,unsigned int argc, unsigned char **argv)
{
	uint8_t *buf = NULL;
	buf = pvPortMalloc(sizeof(uint8_t) * 2048);
	if(buf == NULL)
	{
		Debug_Printf(PRINT_LEVEL_LOG, "malloc failed\r\n");
		return;
	}
    unsigned char expectedSeq = 1;
    unsigned int handshake = 1;
    uint32_t recvTOup = 0;
    unsigned int num;
    unsigned int endSession = 0;
    unsigned int offset = 1;
    unsigned int lastLen = 0;
    unsigned int flash_app_addr = 0x00400000;//刷boot

    unsigned int busoffcnt=0;
    unsigned short crc16data=0;

    /* show help */
    if (argc == 2 && argv[0][0] == '!')
    {
        Debug_Printf(PRINT_LEVEL_LOG,"%10s - xbin.\r\n", argv[1]);
        vPortFree(buf);
        return 0;
    }
    Debug_Printf(PRINT_LEVEL_LOG,"xbin flash ADDR: 0x%x!\r\n", flash_app_addr);

    g_xModemCommEnable = 1;

    dbg_uart_init();
    buf[0] = XMODEM_C;
    dbg_uart_send(buf, 1);
    handshake = 1;
    recvTOup = driverGetUptime();
    while (1)
    {

        if (dbg_uart_recv(&buf[0], 1))
        {
//        	usb_p("1  dbg_uart_recv :%x\r\n",buf[0]);
            switch (buf[0])
            {
                //busoffcnt=0;
                case XMODEM_SOH:
                    {
                        if (handshake)
                        {
                            handshake = 0;
                        }
                        offset = 1;
                        recvTOup = driverGetUptime();
                        while (1)
                        {
                            // continue recv data
                            num = dbg_uart_recv(buf + offset, 1);

                            if (num)
                            {
                                offset++;
                                // reset timeout
                                recvTOup = driverGetUptime();
                            }

                            if (offset == 133)
                            {
                                crc16data = calCRC16(&buf[3], 128);
                                if( (expectedSeq == (buf[1] + 1) % 0x100)&&
                                    (crc16data==(buf[131]*256+buf[132])) )
                                {
                                    busoffcnt=0;
                                    buf[0] = XMODEM_ACK;
                                    dbg_uart_send(buf, 1);
                                    recvTOup = driverGetUptime();
                                    break;
                                }
                                else if( (expectedSeq == buf[1])&&(0xFF-buf[1] == buf[2]) &&
                                    (crc16data==(buf[131]*256+buf[132])) )
                                {
                                    busoffcnt=0;
                                    expectedSeq++;
                                    lastLen = 128;
                                    if(isFlashBlockStartAddr(flash_app_addr) == 1)
                                    {
                                    	if(Flash_SE(flash_app_addr) == 1)
                                    	{

                                    	}
                                    	else
                                    	{
                                    		endSession = 3;
                                    		break;
                                    	}
                                    }

                                    if (Flash_WriteBufferDirect(&buf[3], flash_app_addr, lastLen) == 1)
                                    {
                                    	flash_app_addr += lastLen;
                                    	buf[0] = XMODEM_ACK;
                                    	dbg_uart_send(buf, 1);
                                    	recvTOup = driverGetUptime();
                                    	break;
                                    }
                                    else
                                    {
                                    	if(Flash_WriteBufferDirect(&buf[3], flash_app_addr, lastLen) == 1)
                                    	{
                                    		flash_app_addr += lastLen;
                                    		buf[0] = XMODEM_ACK;
                                    		dbg_uart_send(buf, 1);
                                    		recvTOup = driverGetUptime();
                                    		break;
                                    	}
                                    	else
                                    	{
                                    		endSession = 3;
                                    		break;
                                    	}
                                    }
                                }
                                else  //~{P#Qi2;M(9}~}
                                {
                                    endSession = 1;
                                    break;
                                }

                            }
                            if (driverGetUptime() > recvTOup + xmodeTimeout)  //~{3,J1~}
                            {
                                endSession = 1;
                                break;
                            }
                        }
                    }
                    break;

                case XMODEM_STX:
                    {
                        if (handshake)
                        {
                            handshake = 0;
                        }
                        offset = 1;
                        recvTOup = driverGetUptime();
                        while (1)
                        {
                            // continue recv data
                            num = dbg_uart_recv(buf + offset, 1);

                            if (num)
                            {
                                offset++;
                                // reset timeout
                                recvTOup = driverGetUptime();
                            }
                            if (offset == 1029)
                            {
                                crc16data = calCRC16(&buf[3], 1024);
                                if( (expectedSeq == (buf[1] + 1) % 0x100) &&
                                    (crc16data==(buf[1027]*256+buf[1028])))
                                {
                                    busoffcnt=0;
                                    buf[0] = XMODEM_ACK;
                                    dbg_uart_send(buf, 1);
                                    recvTOup = driverGetUptime();
                                    break;
                                }
                                else if( (expectedSeq == buf[1])&&(0xFF-buf[1] == buf[2]) &&
                                    (crc16data==(buf[1027]*256+buf[1028])) )
                                {
                                    busoffcnt=0;
                                    expectedSeq++;
                                    lastLen = 1024;
                                    if(isFlashBlockStartAddr(flash_app_addr) == 1)
                                    {
                                    	if(Flash_SE(flash_app_addr) == 1)
                                    	{

                                    	}
                                    	else
                                    	{
                                    		endSession = 3;
                                    		break;
                                    	}
                                    }

                                    if (Flash_WriteBufferDirect(&buf[3], flash_app_addr, lastLen) == 1)
                                    {
                                    	flash_app_addr += lastLen;
                                    	buf[0] = XMODEM_ACK;
                                    	dbg_uart_send(buf, 1);
                                    	recvTOup = driverGetUptime();
                                    	break;
                                    }
                                    else
                                    {
                                    	if(Flash_WriteBufferDirect(&buf[3], flash_app_addr, lastLen) == 1)
                                    	{
                                    		flash_app_addr += lastLen;
                                    		buf[0] = XMODEM_ACK;
                                    		dbg_uart_send(buf, 1);
                                    		recvTOup = driverGetUptime();
                                    		break;
                                    	}
                                    	else
                                    	{
                                    		endSession = 3;
                                    		break;
                                    	}
                                    }
                                }
                                else
                                {
                                    endSession = 1;
                                    break;
                                }
                            }
                            if (driverGetUptime() > recvTOup + xmodeTimeout)
                            {
                                endSession = 1;
                                break;
                            }
                        }
                    }
                    break;
                case XMODEM_EOT:
                    {
                        // send ACK
                        buf[0] = XMODEM_ACK;
                        dbg_uart_send(buf, 1);
                        endSession = 2;
                    }
                    break;
                default:
                    {
                        endSession = 1;
                    }
                    break;
            }
            if ( (endSession==3) ||(endSession==2) )
            {
                break;
            }
        }
        else
        {
            if (handshake)
            {
                if (driverGetUptime() > recvTOup + xmodeTimeout)
                {
                    handshake++ ;

                    if (handshake > 60)
                    {
                        endSession = 3;
                        break;
                    }
                    else
                    {

                        buf[0] = XMODEM_C;
                        dbg_uart_send(buf, 1);
                        recvTOup = driverGetUptime();

                    }
                }
            }
            else
            {
                if (driverGetUptime() > recvTOup + xmodeTimeout)
                {
                    endSession = 1;
                }
            }
        }
        if(endSession==1) //~{VX4+~}
        {
            while(driverGetUptime() < recvTOup + xmodeTimeout);
            endSession=0;

            busoffcnt++;
            if(busoffcnt>30)
            {
                endSession = 3;
                break;
            }
            else
            {
            	dbg_uart_init();
                buf[0] = XMODEM_NAK;
                dbg_uart_send(buf, 1);
                recvTOup = driverGetUptime();
            }
        }
    }

    if(endSession==3)
    {
        buf[0] = XMODEM_CAN;
        dbg_uart_send(buf, 1);
    }
    /* clear */
    g_xModemCommEnable = 0;
    if (endSession == 2)
    {
        //boot_clear();
        Debug_Printf(PRINT_LEVEL_LOG,"recv file OK!\r\n");
        vPortFree(buf);
        sys_sleep_ms(3000);
        //boot_f();
        return 1;
    }
    else
    {
        Debug_Printf(PRINT_LEVEL_LOG,"recv file ERROR!\r\n");
    }
    g_xModemCommEnable = 0;
    vPortFree(buf);
    return 1;
}
extern void UihFrameCreate(char *pBuffer, unsigned short usBufferLen);
extern void MyDLCUihFrameCreate(unsigned char *pBuffer, unsigned short usBufferLen, uint8_t dlc, uint8_t uart_id);
static void send_at(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
#if 0
  char at_cmd[250]={0};
  snprintf(at_cmd,250,"%s\r\n\0",argv[0]);
//  if(muxorcar_select)
//  {
//    UihFrameCreate(at_cmd, strlen(at_cmd));
//  }
 // else
	  SCM_UART_SEND(at_cmd,strlen(at_cmd));
	  Debug_Printf(PRINT_LEVEL_LOG,"send_at:%s\r\n",at_cmd);
#else
	char at_cmd[250]={0};
	snprintf(at_cmd,250,"%s\r\n\0",argv[0]);
	MyDLCUihFrameCreate(at_cmd,strlen(at_cmd),1,0);
	Debug_Printf(PRINT_LEVEL_LOG,"send_at:%s\r\n",at_cmd);
#endif
  return;
}
static void send_mux_at(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  char at_cmd[250]={0};
  snprintf(at_cmd,250,"%s\r\n\0",argv[0]);
  MyDLCUihFrameCreate(at_cmd,strlen(at_cmd),1,0);
	  Debug_Printf(PRINT_LEVEL_LOG,"send_at:%s\r\n",at_cmd);
  return;
}
static void send_bt(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  char bt_cmd[250]={0};
  snprintf(bt_cmd,250,"%s\r\n",argv[0]);
  BT_UART_SEND (bt_cmd, strlen(bt_cmd));
  Debug_Printf(PRINT_LEVEL_LOG,"send_bt:%s\r\n",bt_cmd);
}

//static void send_gt(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
//{
//  char gt_cmd[250]={0};
//  snprintf(gt_cmd,250,"%s\r\n",argv[0]);
//  GPS_UART_SEND (gt_cmd, strlen(gt_cmd));
//  Debug_Printf(PRINT_LEVEL_LOG,"send_bt:%s\r\n",gt_cmd);
//}

extern int SET_GPS_PRINTF;
extern int SET_VINVOL_PRINTF;
extern int eth_print_flage;
extern int log_print_flage;
static void setdbg(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  //gnss-1     at-2    bt-3  app-4
  int data=0;
  int val=0;
    sscanf((char const*)argv[0], "%u", &data );
    sscanf((char const*)argv[1], "%u", &val );

    if((data > 7 ) || (val > 10) || (argc != 2))
    {
      Debug_Printf(PRINT_LEVEL_LOG,"Re: error   value    --EXMPLE  set_mode_printf  type  value    type:1-gnss 2-at  3-bt  4-vin 5-app 6-eth 7-log value: 0-close 1-open  \r\n");
     return;
    }

    int printf_flage = val;
    if(printf_flage == 1)
    {
    	Debug_Printf(PRINT_LEVEL_LOG,"open ");
    }
    else
    {
    	Debug_Printf(PRINT_LEVEL_LOG,"close ");
    }

    switch (data)
    {


      case  1:  //gnss
      {
    	  SET_GPS_PRINTF = printf_flage;
    	  Debug_Printf(PRINT_LEVEL_LOG,"gnss printf \r\n");
      break;
      }
      case  2: //at
      {
        at_log=printf_flage;
        Debug_Printf(PRINT_LEVEL_LOG,"at printf (1:task print;  2:muxdump;)\r\n");
      break;
      }

      case  3: //bt
      {
        ble_print_flage=printf_flage;
        Debug_Printf(PRINT_LEVEL_LOG,"bt printf \r\n");
      break;
      }
      case  4: //vin
      {
	    SET_VINVOL_PRINTF = printf_flage;
	    Debug_Printf(PRINT_LEVEL_LOG,"vin printf \r\n");
	    break;
      }
      case  5: //app
      {
    	  extern bool AppOpenDebugPrintf;
    	  AppOpenDebugPrintf = printf_flage;
	    Debug_Printf(PRINT_LEVEL_LOG,"app printf \r\n");
	    break;
      }
      case 6: //eth
      {
    	  eth_print_flage = printf_flage;
    	  Debug_Printf(PRINT_LEVEL_LOG,"eth printf(1:ascll;  2:hex;) \r\n");
    	  break;
      }
      case 7: //log
      {
    	  log_print_flage = printf_flage;
    	  Debug_Printf(PRINT_LEVEL_LOG,"log printf \r\n");
    	  break;
      }
      }

//      deafult:
//      Debug_Printf(PRINT_LEVEL_LOG,"TYPE error %d type:1-gnss 2-at  3-bt 4-app value: 0-close 1-open  \r\n",data);
     return;
}
static void dumpst(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	printf_at_info();
//  int data=0;
//  int val=0;
//    sscanf((char const*)argv[0], "%u", &data );
//    sscanf((char const*)argv[1], "%u", &val );
//    switch (data)
//    {
//
//
//      case  1:
//      {
//    	  bt_reset_1();
//      break;
//      }
//      case  2:
//      {
//    	  bt_reset_2();
//      break;
//      }
//
//      case  3:
//      {
//    	  bt_reset_3();
//      break;
//      }
//      case  4:
//    	  bt_reset_4();
//          break;
//      }
     return;

}
static void lsfile(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
    fatfs_scan_filelist(1);
    return;
}
extern uint8_t fatfs_reinit();
static void fatinit(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
    fatfs_reinit();
    log_init();
    return;
}

extern void POWER_sleep_mode();
static void sleep(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	PowerDown();
	POWER_sleep_mode();
}

void CPU_info(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	uint8_t CPU_info[500] = {0};
	vTaskList(CPU_info);
	Debug_Printf(PRINT_LEVEL_LOG, "name		status	PRIORITY stack	number \r\n");
	Debug_Printf(PRINT_LEVEL_LOG, "%s \r\n",CPU_info);

	Debug_Printf(PRINT_LEVEL_LOG, "name		runtime		use\r\n");
	vTaskGetRunTimeStats(CPU_info);
	Debug_Printf(PRINT_LEVEL_LOG, "%s \r\n",CPU_info);
	
	uint32_t ulTotalTime;
	TaskStatus_t * pxTaskStatusArray;
	UBaseType_t uxArraySize = uxTaskGetNumberOfTasks();

//	TaskStatus_t pxTaskStatusArray[uxArraySize];

	pxTaskStatusArray = pvPortMalloc( uxTaskGetNumberOfTasks() * sizeof( TaskStatus_t ) );
	if(pxTaskStatusArray == NULL)
	{
		Debug_Printf(PRINT_LEVEL_LOG,"CPU_info malloc failed\n");
		return;
	}
	uxTaskGetSystemState( pxTaskStatusArray, uxArraySize, &ulTotalTime );
	vPortFree( pxTaskStatusArray );
	Debug_Printf(PRINT_LEVEL_LOG, "RTOSMinimumEverFreeHeapSize %d\r\n",xPortGetMinimumEverFreeHeapSize());
	uint64_t os_time = xTaskGetTickCount()*100;
	Debug_Printf(PRINT_LEVEL_LOG, "task runtime:%d\nsys  runtime:%d\nos use %u%%\r\n",ulTotalTime, xTaskGetTickCount(),(uint32_t)(os_time/ulTotalTime));
	uint64_t memory = (RTOS_TOTAL_HEAP - xPortGetFreeHeapSize()) * 100;
	Debug_Printf(PRINT_LEVEL_LOG, "os memory use %u%%\r\n", (uint32_t)(memory / RTOS_TOTAL_HEAP));

}

extern uint8_t wakeup_source_mask;
extern int cfg_dump_para();
extern uint8_t StayInBattery;
extern AT_INFO_T at_info;
extern uint8_t callstate;
extern uint8_t bt_reset_cnt;
extern uint8_t gps_reset_cnt;
extern uint8_t tt_reset_cnt;
extern int uds_7D0_timeout;
extern AUTO_ECALL_STATE_t ecallState;
//#define BOOT_MAJOR_VER "BOOT V0.00"
//#define BOOT_MINOR_VER "V20250308_0"
static void dumpcfg(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	unsigned int len = 20,tmp_len = 16;
	uint8_t bt_version[20] = {0x00};
	uint8_t tt_sw_version[30] = {0x00};
	uint8_t tt_hw_version[30] = {0x00};
    uint8_t sms_forward_num[16] = {0};
    uint8_t call_center[16] = {0};
    char flow_code[80] = "10#B00046928$11#A010E01111$12#";  //10#703002735AA$11#1000GN$12#2025021400001$
    char tmp_sn[10] = "B00046928";
    uint8_t tmp_flow_code[20] = {0x00};

    cfg_get_para(CFG_ITEM_SMS_FORWARD_NUM, sms_forward_num, &tmp_len);
    cfg_get_para(CFG_ITEM_CALL_CENTER_NUM, call_center, &tmp_len);
	cfg_get_para(CFG_ITEM_BT_VERSION, bt_version, &len);
	cfg_get_para(CFG_ITEM_FLOW_CODE, tmp_flow_code, &len);

	len = 30;
	cfg_get_para(CFG_ITEM_TT_SW_VERSION, tt_sw_version, &len);
	cfg_get_para(CFG_ITEM_TT_HW_VERSION, tt_hw_version, &len);

	len = 16;
	uint8_t tmp_imei[20] = {0x00};
	cfg_get_para(CFG_ITEM_IMEI_TT, tmp_imei, &tmp_len);

	char char_flow_code[20] = {0};
    for (uint8_t i = 0; i < 20; i++) {
    	char_flow_code[i] = (char)tmp_flow_code[i];  // 转换每个 uint8_t 为 char
    }
    char_flow_code[19] = '\0';

	strcat(flow_code, char_flow_code);

	char end_1[2] = "$";

	strcat(flow_code, end_1);

    memcpy(tmp_sn, funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_part_sn, 10);

	Debug_Printf(PRINT_LEVEL_LOG, "------------------------------------------\r\n");
    BOOT_VERSION version = {0};
    ReadIntWorkFlash(&version,BOOT_VERSION_BASE,sizeof(BOOT_VERSION));
	Debug_Printf(PRINT_LEVEL_LOG,"mcu_version:%s %s\r\n",funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].mcu_major_ver
			,funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].mcu_minor_ver);
    Debug_Printf(PRINT_LEVEL_LOG,"btl_version:%s %s\r\n",version.major_ver,version.minor_ver);
	Debug_Printf(PRINT_LEVEL_LOG,"bt_version:%s\r\n",bt_version);
	Debug_Printf(PRINT_LEVEL_LOG,"tt_sw_version:%s\r\n",tt_sw_version);
	Debug_Printf(PRINT_LEVEL_LOG,"tt_hw_version:%s\r\n",tt_hw_version);
	Debug_Printf(PRINT_LEVEL_LOG,"dbc_version:%s\r\n",DBC_VER);
    Debug_Printf(PRINT_LEVEL_LOG,"call_center_num:%s\r\n",call_center);
    Debug_Printf(PRINT_LEVEL_LOG,"sms_forward_num:%s\r\n",sms_forward_num);
    Debug_Printf(PRINT_LEVEL_LOG,"register phonenum:%s\r\n",sreg_phonenum);
    Debug_Printf(PRINT_LEVEL_LOG,"part_sn:%s\r\n",tmp_sn);
    Debug_Printf(PRINT_LEVEL_LOG,"flow_code:%s\r\n",flow_code);
    Debug_Printf(PRINT_LEVEL_LOG,"tt_imei:%s\r\n",tmp_imei);
    Debug_Printf(PRINT_LEVEL_LOG, "------------------------------------------\r\n");
    Debug_Printf(PRINT_LEVEL_LOG,"hw_version:add0:%d add1 :%d add2:%d\r\n",read_gpio(HW_ADD0_PORT, HW_ADD0_PIN),read_gpio(HW_ADD1_PORT, HW_ADD1_PIN),read_gpio(HW_ADD2_PORT, HW_ADD2_PIN));

	len = 20;
	uint8_t mcu_sw_version[30] = {0x00};
	uint8_t mcu_hw_version[30] = {0x00};
	cfg_get_para(CFG_ITEM_MCU_SW_VERSION, mcu_sw_version, &len);
	cfg_get_para(CFG_ITEM_MCU_HW_VERSION, mcu_hw_version, &len);

	if(memcmp(mcu_sw_version, funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_soft_ver,
			strlen(funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_soft_ver)))
	{
		Debug_Printf(PRINT_LEVEL_LOG,"mcu sw version diff.\r\n");
		cfg_set_by_id(CFG_ITEM_MCU_SW_VERSION, funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_soft_ver, 20, 0);
	}
	if(memcmp(mcu_hw_version, funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_hard_ver,
			strlen(funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_hard_ver)))
	{
		Debug_Printf(PRINT_LEVEL_LOG,"mcu hw version diff.\r\n");
		cfg_set_by_id(CFG_ITEM_MCU_HW_VERSION, funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_hard_ver, 20, 0);
	}

    cfg_dump_para();
	Debug_Printf(PRINT_LEVEL_LOG, "wake source ON:%d    CAN:%d\r\n------------------------------------------\r\n",
				(wakeup_source_mask & ON_WAKEUP_EVENT)  ? 1 : 0,
				(wakeup_source_mask & CAN_WAKEUP_EVENT) ? 1 : 0);
//				(wakeup_source_mask & ACC_WAKEUP_EVENT) ? 1 : 0,
//			    (wakeup_source_mask & BT_WAKEUP_EVENT)  ? 1 : 0);
#ifdef CANCNTTEST
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_GPSANT    :%d   (0:ok 1:short 2:open)\r\n", GetSboxStatus(SBOX_ST_GPSANT));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_SIM       :%d   (0:ok 1:nok)\r\n", GetSboxStatus(SBOX_ST_SIM));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_BTMODULE  :%d   (0:ok 1:nok)\r\n", GetSboxStatus(SBOX_ST_BTMODULE));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_TTMODULE  :%d   (0:ok 1:nok)\r\n", GetSboxStatus(SBOX_ST_TTMODULE));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_GPSMODULE :%d   (0:ok 1:nok)\r\n", GetSboxStatus(SBOX_ST_GPSMODULE));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_TTANT     :%d   (0:ok 1:short 2:open)\r\n", GetSboxStatus(SBOX_ST_TTANT));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_BAT       :%d   (0:ok 1:short 2:open)\r\n", GetSboxStatus(SBOX_ST_BAT));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_VIN       :%d   (0:ok 1:over 2:under)\r\n", GetSboxStatus(SBOX_ST_VIN));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_SIMACTION :%d   (0:unactivate 1:activate)\r\n", PamBuffer.SinReg   );
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_TSPACTION :%d   (0:unactivate 1:activate)\r\n", PamBuffer.TspReg   );
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_TTNETWORK :%d   (1:init 2:register 3:fail 4:success)\r\n", GetSboxStatus(SBOX_ST_TTNETWORK));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_TTSIGNAL  :%d   (0~99 99:invaild)\r\n", GetSboxStatus(SBOX_ST_TTSIGNAL));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_BATTEMP   :%d   (C)\r\n", GetSboxStatus(SBOX_ST_BATTEMP));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_BTCONNECT :%d   (0:null 1:spp 2:ble)\r\n", GetSboxStatus(SBOX_ST_BTCONNECT));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_TTREGTIME :%d   (s)\r\n", GetSboxStatus(SBOX_ST_TTREGTIME));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_RUNTIME   :%d   (min)\r\n", GetSboxStatus(SBOX_ST_RUNTIME));
	Debug_Printf(PRINT_LEVEL_LOG, "SBOX_ST_WORK      :%d   (0:init 1:nok 2:ok)\r\n", GetSboxStatus(SBOX_ST_WORK));
	Debug_Printf(PRINT_LEVEL_LOG, "ota size          :%d   (100k)\r\n",PamBuffer.Blacklist[0][0]);
	Debug_Printf(PRINT_LEVEL_LOG, "ecall state      :%d\r\n(1:ECALL_CRASH 2:KEY)\r\n", gReturnEcallToApp);
	Debug_Printf(PRINT_LEVEL_LOG, "call state       :%d\r\n", callstate);
	Debug_Printf(PRINT_LEVEL_LOG, "BT_rebootcount   :%d\r\n", g_BT_rebootcount);
	Debug_Printf(PRINT_LEVEL_LOG, "StayInBattery    :%d\r\n", StayInBattery);
	Debug_Printf(PRINT_LEVEL_LOG, "at_info.cfun     :%d\r\n", at_info.cfun);
	Debug_Printf(PRINT_LEVEL_LOG, "ecallState       :%d\r\n", ecallState);
	Debug_Printf(PRINT_LEVEL_LOG, "cycle_bt_reset   :%d\r\n", bt_reset_cnt);
	Debug_Printf(PRINT_LEVEL_LOG, "cycle_gps_reset  :%d\r\n", gps_reset_cnt);
	Debug_Printf(PRINT_LEVEL_LOG, "cycle_tt_reset   :%d\r\n",  tt_reset_cnt);
	Debug_Printf(PRINT_LEVEL_LOG, "uds_7D0_timeout  :%d\r\n", uds_7D0_timeout);

	extern int cannum, can62f, can061, can311, can433, can445, can5c5, can628, uds_750_cnt, uds_7D0_cnt;
	Debug_Printf(PRINT_LEVEL_LOG, "cancnt = %10d\r\n"
			"can62f = %10d, can061 = %10d, can311 = %10d\r\n"
			"can433 = %10d, can445 = %10d, can5c5 = %10d\r\n"
			"can628 = %10d, can750 = %10d, can7D0 = %10d\r\n"
			"---------------------end-------------------\r\n",
			cannum, can62f, can061, can311, can433, can445, can5c5, can628, uds_750_cnt, uds_7D0_cnt);
#endif
}


// 前8位固定的IMEI前缀
const char *fixed_prefix = "86994008";
char full_imei[16];

// 返回IMEI第15位校验位
uint8_t GetIMEICheckDigit(uint8_t *pp_Imei)
{
	uint8_t i;
	uint8_t vl_Sum1 = 0, vl_Sum2 = 0, vl_Total = 0;
	uint8_t vl_Temp = 0;

    for (i = 0; i < 14; i++)
    {
        /*(1)将奇数位数字相加(从1开始计数)*/
        if ((i % 2) == 0)
        {
            vl_Sum1 = vl_Sum1 + pp_Imei[i];
        }
        else
        {
            /*(2)将偶数位数字分别乘以2,分别计算个位数和十位数之和(从1开始计数)*/
            vl_Temp = (pp_Imei[i]) * 2;
            if (vl_Temp < 10)
            {
                vl_Sum2 = vl_Sum2 + vl_Temp;
            }
            else
            {
                vl_Sum2 = vl_Sum2 + 1 + vl_Temp - 10;
            }
        }
    }

    /*(1)+(2)*/
    vl_Total = vl_Sum1 + vl_Sum2;

    /*如果得出的数个位是0则校验位为0,否则为10减去个位数 */
    if ((vl_Total % 10) == 0)
    {
        return 0;
    }
    else
    {
        return (10 - (vl_Total % 10));
    }
}

void IMER_Create(char *snr)
{
    // 假设中间6位SNR为123456
    // const char *snr = "123456";
    if (strlen(snr) != 6)
    {
    	Debug_Printf(PRINT_LEVEL_LOG, "Error: SNR must be 6 digits.\n");//验证未通过处理
        return 1;
    }
    // 组合前8位和SNR
    char imei_14[15]; // 14位IMEI（不含校验位）
    snprintf(imei_14, sizeof(imei_14), "%s%s", fixed_prefix, snr);

    // 打印 imei_14 的内容
    Debug_Printf(PRINT_LEVEL_LOG, "Combined IMEI_14 (14 digits): %s\n", imei_14);

    // 计算校验位
    uint8_t imei_uint8_r[14]; // 将 imei_14 转换为整数数组
    for (uint8_t i = 0; i < 14; i++)
    {
        imei_uint8_r[i] = imei_14[i] - '0';
    }
    uint8_t cd = GetIMEICheckDigit(imei_uint8_r);

    // 生成完整IMEI
//    char full_imei[16];
    snprintf(full_imei, sizeof(full_imei), "%s%d", imei_14, cd);

//    return full_imei;
}

uint8_t sn_set_flag = 0;
extern uint8_t imeiValid;
static int dev_shell_setsn(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
    int ret;
    char sn[15] = {0};

    if (argc != 1)
    {
        Debug_Printf(PRINT_LEVEL_LOG," usage: setsn <sn>\r\n");
        return -1;
    }

    snprintf(sn, 15, "%s", (char const*)argv[0]);
    if(strlen(sn) > 8 )
    {
        Debug_Printf(PRINT_LEVEL_LOG,"error len, (0,8)\r\n");
        return 1;
    }

    ret = cfg_set_para(CFG_ITEM_SN, sn, 8);

    if (0 != ret)
    {
        Debug_Printf(PRINT_LEVEL_LOG," set sn number failed\r\n");
        return 2;
    }

    Debug_Printf(PRINT_LEVEL_LOG," set sn ok!\r\n");
    m_log("set sn %s\r\n",(char const*)argv[0]);
    return 0;
}

static int dev_shell_setflowcode(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
    int ret;
    char flowcode[20] = {0};

    if (argc != 1)
    {
        Debug_Printf(PRINT_LEVEL_LOG," usage: setflowcode <flowcode>\r\n");
        return -1;
    }

    snprintf(flowcode, 20, "%s", (char const*)argv[0]);
    if(strlen(flowcode) > 20 )
    {
        Debug_Printf(PRINT_LEVEL_LOG,"error len, (0,20)\r\n");
        return 1;
    }

    ret = cfg_set_para(CFG_ITEM_FLOW_CODE, flowcode, 20);

    if (0 != ret)
    {
        Debug_Printf(PRINT_LEVEL_LOG," set flowcode number failed\r\n");
        return 2;
    }

    Debug_Printf(PRINT_LEVEL_LOG," set flowcode ok!\r\n");
    return 0;
}

static int dev_shell_setvin(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
    int ret;
    char vin[20] = {0};

    if (argc != 1)
    {
        Debug_Printf(PRINT_LEVEL_LOG," usage: setvin <vin>\r\n");
        return -1;
    }

    snprintf(vin, 20, "%s", (char const*)argv[0]);
    if(strlen(vin) != 17 )
    {
        Debug_Printf(PRINT_LEVEL_LOG,"error len, must 17\r\n");
        return 1;
    }

    ret = cfg_set_para(CFG_ITEM_VIN, vin, 17);
    m_log("setvin:%s\r\n",vin);
    uint8_t temp[50] = "";
    uint8_t tmp_vin[10] = "";
    memcpy(tmp_vin, &vin[9], 8);
    sprintf(temp,"AT#MMBJ60-%s\r\n", tmp_vin);//取后8字符
    BT_UART_SEND(temp, strlen(temp));

    if (0 != ret)
    {
        Debug_Printf(PRINT_LEVEL_LOG," set vin failed\r\n");
        return 2;
    }

    Debug_Printf(PRINT_LEVEL_LOG," set vin ok!\r\n");
    return 0;
}
extern FIL         fp;
static int receive_log(uint8_t* filepath)
{

    unsigned char buf[1];
    /* Private variables ---------------------------------------------------------*/
    uint8_t  Xmodem_Buffer[128];       /* Xmodem~{J}>]0|5DSPP'J}>];:4f~} */
    uint16_t Xmodem_Length = 128;         /* Xmodem~{J}>]0|5DSPP'J}>]3$6H~} */
    uint8_t  Xmodem_State  = 0;         /* Xmodem~{=SJU:M7"KMJ}>]5DW4L,~} */
    uint16_t Xmodem_Index  = 0;         /* ~{SPP'J}>]5DOB1j;rWw@[<FJ}V5SC~} */
    uint8_t  Xmodem_Number[2];          /* Xmodem~{J}>]0|PrAP:E~} */
    uint8_t  Xmodem_CheckType =0;       /* Xmodem~{P#Qi@`PM~}: 0:CRC, 1:SUM */
    /* Private variables ---------------------------------------------------------*/
    uint8_t  Xmodem_FileBuffer[128];   /* Xmodem~{7"KM2bJTJ}>]~} */
    uint16_t Xmodem_SentLength = 0;     /* Xmodem~{RQ>-7"KM5DSPP'J}>]3$6H~} */
    uint32_t Xmodem_FileLength = 2000;  /* Xmodem~{U{8v7"KM5DSPP'J}>]3$6H~} */


    /*~{ND<~=O4s#,TrN^PhR;4N6AMjU{8vND<~!#~}
    ~{?ISE;/5t~}Xmodem_FileBuffer~{#,4SND<~VPC?4N6AH!~}128~{WV=Z:sV1=S7"KM#,~}
    ~{4KJ1?IRT=ZT<~}2k~{5DU;?U<d~}
    */
//    if(fileread(filepath,(char*)Xmodem_FileBuffer,&Xmodem_FileLength))
//    {
//        return 0;
//    }

    FRESULT res;
//    FIL         fp;
    UINT        br;

    log_close();

    res = f_open(&fp, filepath, FA_READ|FA_OPEN_EXISTING);
    if(res)
    {
        m_printf("f_open    res = %d\r\n", res);
        m_printf("false file path\r\n", res);
        return -1;
    }
    Xmodem_FileLength = f_size(&fp);


    m_printf("rx transfile!\r\nfile path is %s\r\n",filepath);

    m_printf("please use [Receive Xmodem] button\r\n");

    g_xModemCommEnable = 1;
    dbg_uart_init();

    /* Xmodem~{=SJUW4L,3uJ<;/N*5H4}=SJU?*J<4+JdGkGs9X<|WV~} */
    Xmodem_State = XMODEM_TX_STATE_WAIT_SOH;
    /* ~{Ge?URQ>-7"KM5DJ}>]3$6H<FJ}~} */
    Xmodem_SentLength = 0;

    while(1)
    {
        switch(Xmodem_State)
        {
            case XMODEM_TX_STATE_WAIT_SOH:

                /* ~{EP6O51G0O{O"=SJUAP1m2;N*?U~} */
                if(dbg_uart_recv(&buf[0], 1))
                {
                    /* ~{4SO{O"6SAPVP6AH!R;8vWV=Z5DJ}>]~} */
                    uint8_t data = buf[0];

                    m_printf("SOH: 0x%02x\r\n", data);

                    /* ~{8y>]=SJU7=7"KM9}@45D?*J<4+JdGkGs9X<|WVH76(?*J<4+Jd~} */
                    if((data == 'C') || (data == XMODEM_NAK))
                    {
                        /* ~{8y>]?*J<4+JdGkGs9X<|WVEP1pJ}>]P#Qi@`PM~} */
                        Xmodem_CheckType = (data == 'C') ? 0 : 1;

                        /* ~{J}>]0|K3Pr:E9iAc~} */
                        Xmodem_Number[0] = 0x00;
                        Xmodem_Number[1] = (Xmodem_Number[0] ^ 0xFF) & 0xFF;

                        /* ~{GP;;5=7"KMJ}>]W4L,~} */
                        Xmodem_State = XMODEM_TX_STATE_SEND_DAT;
                    }
                    /* ~{Hg9{=SJU7=H!O{=SJU~}, ~{Tr7"KM7=V1=S75;X~}, ~{2;PhR*WvHN:N4&@m~} */
                    else if(data == XMODEM_CAN)
                    {
                        g_xModemCommEnable = 0;
                        return 0;
                    }
                    else
                    {
                        /* do nothing */
                    }
                }
                break;

            case XMODEM_TX_STATE_SEND_DAT:
                /* ~{Ge?UJ}>]0|~} */
                memset(Xmodem_Buffer, 0, sizeof(Xmodem_Buffer));

                /* ~{6T~}UART1~{4.?Z=SJUO{O"6SAP=xPP3uJ<;/~} */
                dbg_uart_init();

                /* ~{1>4N7"KM5DJ}>]OB1j~}/~{<FJ}GeAc~} */
                Xmodem_Index = 0;

                /* ~{99=(J}>]0|PrAP:E~} */
                Xmodem_Number[0]++;
                Xmodem_Number[1] = (Xmodem_Number[0] ^ 0xFF) & 0xFF;

                res = f_read(&fp, Xmodem_FileBuffer, 128, &br);
                        if(res)
                        {
                            m_printf("f_read    res = %d\r\n", res);
                        }

                /* ~{Hg9{RQ>-7"KM5DP!SZU{8vPhR*7"KM5DJ}>]3$6H~} */
                while(Xmodem_SentLength < Xmodem_FileLength)
                {
                    if(Xmodem_Index < Xmodem_Length)
                    {
                        /* ~{=+PhR*7"KM5DJ}>]?=145=7"KMJ}>];:4f~} */
                        Xmodem_Buffer[Xmodem_Index++] = Xmodem_FileBuffer[(Xmodem_SentLength++)%128];

                    }
                    else
                    {
                        break;
                    }
                }

                /* ~{Hg9{SPP'J}>]3$6H2;BzR;8v5%N;3$6H~}, ~{TrSC~}CTRLZ~{9X<|WV29Fk~} */
                while(Xmodem_Index < Xmodem_Length)
                {
                    Xmodem_Buffer[Xmodem_Index++] = XMODEM_CTRLZ;
                }

                /* ~{8y>]SPP'J}>]3$6H~}, ~{7"KMJ}>]0|FpJ<WV=Z~} */
                if(Xmodem_Length == 128)
                {
                    buf[0] = XMODEM_SOH;
                    dbg_uart_send(buf, 1);
                }
                else
                {
                    buf[0] = XMODEM_STX;
                    dbg_uart_send(buf, 1);
                }

                /* ~{7"KMJ}>]0|PrAP:E~} */
                buf[0] = Xmodem_Number[0];
                dbg_uart_send(buf, 1);
                buf[0] = Xmodem_Number[1];
                dbg_uart_send(buf, 1);

                /* ~{7"KMJ}>]0|SPP'J}>]~} */
                for(uint16_t i = 0; i < Xmodem_Length; i++)
                {
                    buf[0] = Xmodem_Buffer[i];
                    dbg_uart_send(buf, 1);
                }

                /* ~{7"KM<lQiJ}>]~} */
                if(Xmodem_CheckType)
                {
                    /* ~{@[<S:MP#Qi7=J=~} */
                    //buf[0] = Xmodem_CalcCheckSum(Xmodem_Buffer, Xmodem_Length);
                    //dbg_uart_send(buf, 1);
                }
                else
                {
                    /* CRC~{P#Qi7=J=~} */
                    uint16_t Result = calCRC16(Xmodem_Buffer, Xmodem_Length);

                    buf[0] = (Result >> 0x08) & 0xFF;
                    dbg_uart_send(buf, 1);
                    buf[0] = (Result >> 0x00) & 0xFF;
                    dbg_uart_send(buf, 1);
                }

                /* ~{W4L,GP;;5=5H4};X845DW4L,~} */
                Xmodem_State = XMODEM_TX_STATE_WAIT_ACK;
                break;

            case XMODEM_TX_STATE_WAIT_ACK:

                /* ~{EP6O51G0O{O"=SJUAP1m2;N*?U~} */
                if(dbg_uart_recv(&buf[0], 1))
                {
                    /* ~{4SO{O"6SAPVP6AH!R;8vWV=Z5DJ}>]~} */
                    uint8_t data = buf[0];

                    m_printf("ACK: 0x%02x\r\n", data);

                    /* ~{JU5=~}ACK~{S&4p:s~}, ~{6T51G07"KMJ}>]5DGi?v=xPPEP6O~} */
                    if(data == XMODEM_ACK)
                    {
                        /* ~{RQ>-7"KM5DJ}>]3$6H:MW\5DPhR*7"KM5DJ}>]3$6HO`5H~} */
                        if(Xmodem_SentLength == Xmodem_FileLength)
                        {
                            /* ~{6T~}UART1~{4.?Z=SJUO{O"6SAP=xPP3uJ<;/~} */
                            dbg_uart_init();

                            /* ~{7"KM=aJx9X<|WV~}, ~{GP;;5==aJx5H4}~}ACK~{H7HO5DW4L,~} */
                            buf[0] = XMODEM_EOT;
                            dbg_uart_send(buf, 1);

                            Xmodem_State = XMODEM_TX_STATE_WAIT_EOT;
                        }
                        else
                        {
                            Xmodem_State = XMODEM_TX_STATE_SEND_DAT;
                        }
                    }
                    /* ~{Hg9{JU5=5DJG~}NAK~{9X<|WV~}, ~{TrPhR*6TV.G05DJ}>]=xPPVX7"~} */
                    else if(data == XMODEM_NAK)
                    {
                        /* ~{J}>]0|5DPrAP:E<uR;~}, ~{RQ>-7"KM5DJ}>]0|3$6H;XMKR;8v5%N;3$6H~} */
                        Xmodem_Number[0]  -= 1;
                        Xmodem_SentLength -= Xmodem_Length;

                        /* ~{GP;;5=J}>]7"KMW4L,~} */
                        Xmodem_State = XMODEM_TX_STATE_SEND_DAT;
                    }
                }
                break;

            case XMODEM_TX_STATE_WAIT_EOT:
                /* ~{EP6O51G0O{O"=SJUAP1m2;N*?U~} */
                if(dbg_uart_recv(&buf[0], 1))
                {
                    /* ~{4SO{O"6SAPVP6AH!R;8vWV=Z5DJ}>]~} */
                    uint8_t data = buf[0];

                    m_printf("EOT: 0x%02x\r\n", data);

                    /* ~{U}H7JU5==aJx5D;X84~}, ~{Mj3I4+Jd2"75;X~} */
                    if(data == XMODEM_ACK)
                    {
                        g_xModemCommEnable = 0;
                        sys_sleep_ms(100);
                        m_printf("Xmodem rx transfile Finish\r\n");
                        return 0;
                    }
                    else if(data == XMODEM_NAK)
                    {
                        /* ~{7"KM=aJx9X<|WV#,GP;;5==aJx5H4}~}ACK~{H7HO5DW4L,~} */
                        buf[0] = XMODEM_EOT;
                        dbg_uart_send(buf, 1);
                    }
                }
                break;

            default:
                break;
        }
    }

    g_xModemCommEnable = 0;


    return 0;
}

static int rxbin(uint8_t cmdSource,uint32_t instance ,unsigned int argc, unsigned char **argv)
{
    char filepath[20];
     FRESULT res;
    //sscanf((char const*)argv[0], "%s", filepath );
    snprintf(filepath,20,"%s",(char const*)argv[0]);
    if(argc != 1)
    {
        m_printf("please enter file path\r\n");
        return 0;
    }

    res = f_sync(&fp);
    if(res)
    {
        m_printf("f_sync    res = %d\r\n", res);
    }
//    gFlashFaild = 255;
    receive_log(filepath);

    res = f_close(&fp);
	if(res)
	{
		m_printf("f_close    res = %d\r\n", res);
	}
    log_init();
//    gFlashFaild = 0;
}

#include "../midware/hse/HseTest.h"
static int hsedemo(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	if(HseUsecase_Crypto_Mac() == HSE_SRV_RSP_OK)
		Debug_Printf(PRINT_LEVEL_LOG,"AES128-CMAC TEST OK!!!\r\n");

	if(HseUsecase_Crypto_HashStreamExample() == HSE_SRV_RSP_OK)
		Debug_Printf(PRINT_LEVEL_LOG,"HASH256 TEST OK!!!\r\n");

	if(HseUsecase_Crypto_Sign() == HSE_SRV_RSP_OK)
		Debug_Printf(PRINT_LEVEL_LOG,"RSA2048 TEST OK!!!\r\n");

	HseRand();
}


static int dumpcv(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
     uint8_t num = SIGID_MIN;
	 can_signal_struct data;
	 ShellPrintf(0, DEBUG_UART, " NO  : signame                                  factor           offset           min              max              raw_value        value\r\n", 150);
	 ShellPrintf(0, DEBUG_UART, " ----- ---------------------------------------- ---------------- ---------------- ---------------- ---------------- ---------------- --------\r\n", 150);

	 for ( ; num <= SIGID_MAX; num++)
	 {
		 memset(&data, 0, sizeof(can_signal_struct));
		 get_can_signal(num, NULL, &data);
		 char tmp[256] = "";
		 snprintf(tmp,256, " %-4d: %-40s", num, data.signame);
		 ShellPrintf(0, DEBUG_UART, tmp, strlen(tmp));

		 uint8_t len = snprintf(tmp,255, " %-16g %-16g %-16g %-16g 0x%-14lX %-16g\r\n", data.factor, data.offset, data.min, data.max, data.raw_value, data.value);
		 ShellPrintf(0, DEBUG_UART, tmp, len);
	 }
}

#include "../app/update/uds_diag.h"
static uint32_t uds_dtc_hex2dec(uint8_t *dtcchar)
{
    uint8_t tempbuf[20];
    uint32_t result;

    memset(tempbuf, 0x00, sizeof(tempbuf));
    strcat((char *)tempbuf, "0x");
    strcat((char *)tempbuf, (const char *)dtcchar);
    //result = strtoul((const char *)tempbuf, 0, 16);

    return result;

}

static int dumpuds(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
   int i, j, ret;
   unsigned char pre_char[4] = { 'P', 'C', 'B', 'U' };
   unsigned int  did_num, len, dtc = 0;
   unsigned char dtc_high;
   unsigned char dtc_type;
   unsigned char freeze[256];

   for (i = 0; i < DIAG_ITEM_NUM; i++)
   {
       dtc      = uds_dtc_hex2dec(uds_diag_get_dtc(i)) & 0x3FFFFF;
       dtc_high = (uds_dtc_hex2dec(uds_diag_get_dtc(i)) & 0xC00000) >> 22;

       if (dtc_high >= 4)
       {
           dtc_type = '?';
       }
       else
       {
           dtc_type =  pre_char[dtc_high];
       }

       if (uds_diag_is_cfm_dtc_valid(i))
       {
    	   Debug_Printf(PRINT_LEVEL_LOG, " DTC %s(confirm): %c%06X\r\n", uds_diag_get_dtc_name(i), dtc_type, dtc);
       }

       if (uds_diag_is_uncfm_dtc_valid(i))
       {
    	   Debug_Printf(PRINT_LEVEL_LOG, " DTC %s(current): %c%06X\r\n", uds_diag_get_dtc_name(i), dtc_type, dtc);
       }
   }

   for (i = 0; i < DIAG_ITEM_NUM; i++)
   {
       did_num = 0;
       len = sizeof(freeze);
       memset(freeze, 0, sizeof(freeze));
       ret = uds_diag_get_freeze(i, freeze, &len, &did_num);

       if ((ret == 0) && (len != 0) && (did_num != 0))
       {
    	   Debug_Printf(PRINT_LEVEL_LOG, "DTC: %s, comfirm:%d, counter:%d, did_num:%d\r\n", uds_diag_get_dtc(i),
                       uds_diag_is_cfm_dtc_valid(i), uds_diag_is_uncfm_dtc_valid(i), did_num);

           for (j = 0; j < len; j++)
           {
        	   Debug_Printf(PRINT_LEVEL_LOG, "%02x ", freeze[j]);
           }

           Debug_Printf(PRINT_LEVEL_LOG, "\r\n");
       }
   }

   Debug_Printf(PRINT_LEVEL_LOG, "dump uds ok\r\n");
   return 0;
}

uint8_t uds_tmp_data[513] = {0};
void dumpuds_log()
{
   int i, j, ret;
   unsigned char pre_char[4] = { 'P', 'C', 'B', 'U' };
   unsigned int  did_num, len, dtc = 0;
   unsigned char dtc_high;
   unsigned char dtc_type;
   unsigned char freeze[256];

   for (i = 0; i < DIAG_ITEM_NUM; i++)
   {
	   dtc      = uds_dtc_hex2dec(uds_diag_get_dtc(i)) & 0x3FFFFF;
	   dtc_high = (uds_dtc_hex2dec(uds_diag_get_dtc(i)) & 0xC00000) >> 22;

	   if (dtc_high >= 4)
	   {
		   dtc_type = '?';
	   }
	   else
	   {
		   dtc_type =  pre_char[dtc_high];
	   }

	   if (uds_diag_is_cfm_dtc_valid(i))
	   {
		   Debug_Printf(PRINT_LEVEL_LOG, " DTC %s(confirm): %c%06X\r\n", uds_diag_get_dtc_name(i), dtc_type, dtc);
		   m_log(" DTC %s(confirm): %c%06X\r\n", uds_diag_get_dtc_name(i), dtc_type, dtc);
	   }

	   if (uds_diag_is_uncfm_dtc_valid(i))
	   {
		   Debug_Printf(PRINT_LEVEL_LOG, " DTC %s(current): %c%06X\r\n", uds_diag_get_dtc_name(i), dtc_type, dtc);
		   m_log(" DTC %s(current): %c%06X\r\n", uds_diag_get_dtc_name(i), dtc_type, dtc);
	   }
   }

   for (i = 0; i < DIAG_ITEM_NUM; i++)
   {
	   did_num = 0;
	   len = sizeof(freeze);
	   memset(freeze, 0, sizeof(freeze));
	   ret = uds_diag_get_freeze(i, freeze, &len, &did_num);

	   if ((ret == 0) && (len != 0) && (did_num != 0))
	   {
		   Debug_Printf(PRINT_LEVEL_LOG, "DTC: %s, comfirm:%d, counter:%d, did_num:%d\r\n", uds_diag_get_dtc(i),
					   uds_diag_is_cfm_dtc_valid(i), uds_diag_is_uncfm_dtc_valid(i), did_num);
		   m_log("DTC: %s, comfirm:%d, counter:%d, did_num:%d\r\n", uds_diag_get_dtc(i),
				   uds_diag_is_cfm_dtc_valid(i), uds_diag_is_uncfm_dtc_valid(i), did_num);

		   for (j = 0; j < len; j++)
		   {
			   Debug_Printf(PRINT_LEVEL_LOG, "%02x ", freeze[j]);
			   sprintf(&uds_tmp_data[j * 2], "%02x", freeze[j]);
		   }

		   uds_tmp_data[512] = '\0';
		   m_log("%s\r\n", uds_tmp_data);

		   Debug_Printf(PRINT_LEVEL_LOG, "\r\n");
	   }
   }

   Debug_Printf(PRINT_LEVEL_LOG, "dump uds ok\r\n");
   m_log("dump uds ok\r\n");
}

static int cleardt(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
   uds_diag_dtc_clear();
   Debug_Printf(PRINT_LEVEL_LOG, "clear uds fault ok\r\n");
   return 0;
}
// __attribute__ ((section(".my_data1")))static  uint8_t tmpdata[1024] = {0};
// void BackupCopy()
// {
// 	/* ~{C?4NI}<6=+~} code ~{?=14VAMb2?~} BACKUP_FLASH_BASE */
// 	int ExflashAppAddrTmp = BOOT_FLASH_BASE;
// 	int AppAddrTmp = 0x00400000;

// 	for(short i = 0; i < 700; i++)  //	700*1024;
// 	{
// 		if(!FLASH_READ(AppAddrTmp, 1024, tmpdata))
// 		{
// 			AppAddrTmp += 1024;
// 		}
// 		else
// 		{
// 			i--;
// 			continue;
// 		}

// 		if(SpiFlash_bankcheck(ExflashAppAddrTmp) == 1)
// 		{
// 			if(clear_uds_workflash(ExflashAppAddrTmp) == 1)
// 			{
// 				Debug_Printf(PRINT_LEVEL_LOG, "clear flash error, address = %x\r\n", ExflashAppAddrTmp);
// 			}
// 		}

// 		if (write_updateflash(tmpdata, ExflashAppAddrTmp, 1024) == 1)
// 		{
// 			ExflashAppAddrTmp += 1024;
// 		}
// 	}
// }

/**
 * @brief RealSwitchPart() ~{7VGx?=14~}
 * @param null
 *
 * @return null
 *     -<em>false</em> fail
 *     -<em>true</em> succeed
 */
__attribute__ ((section(".my_data1")))static  uint8_t tmpdata[1024] = {0};
// int copytoboot(int update_retry)
// {
// 	int ExflashAppAddr = BOOT_FLASH_BASE;
// 	int AppAddr = 0x00400000;

//     int ext_flash_addr_use = 0x0;
//     int int_flash_addr_use = 0x0;

//     int bagnum = PamBuffer.BootFileSize/1024/8 + 1;//计算写入的块数
    
//     const int max_retry = 80;           // 最大重试次数
// 	int retry_count = 0;           // 重试次数

//     if (update_retry >= 2)
// 	{
// 		Debug_Printf(PRINT_LEVEL_LOG,"start boot update(emergency),bagnum:%d\r\n",bagnum);
// 		for(int i=0;i<bagnum;i++)
// 		{
// 			for(int j=0;j<8;j++)
// 			{
// 				read_updateflash(tmpdata, ExflashAppAddr, 1024);
// 				WriteIntWorkFlash((uint8_t*)&tmpdata, AppAddr , 1024);
// 				ExflashAppAddr +=1024;
// 				AppAddr +=1024;
// 			}
// 		}
// 		Debug_Printf(PRINT_LEVEL_LOG,"boot update(emergency) end\r\n");
// 		return 0;
// 	}

//     Debug_Printf(PRINT_LEVEL_LOG,"start boot update,bagnum:%d\r\n",bagnum);

// 	for(int i = 0; i < bagnum; i++)//500 = 512000字节 600 = 614400字节
// 	{
//         if (retry_count > max_retry)
//         {
//             Debug_Printf(PRINT_LEVEL_LOG,"boot update retry max\r\n");
//             return -1;
//         }

//         ext_flash_addr_use = ExflashAppAddr;
//         int_flash_addr_use = AppAddr;
//         for(int j = 0; j < 8; j++)
// 	    {
//             memset(tmpdata, 0x00, 1024);
//             // read_updateflash(tmpdata, ExflashAppAddr, 1024);
//             if (read_updateflash(tmpdata, ExflashAppAddr, 1024) != 0)//读
//             {
//                 //重刷
//                 Debug_Printf(PRINT_LEVEL_LOG,"boot update:read Block fail: 0x%x\r\n",ExflashAppAddr);
//                 i--;
//                 retry_count++;
//                 ExflashAppAddr = ext_flash_addr_use;//地址恢复
//                 AppAddr = int_flash_addr_use;
//                 break;
//             }
//             if (WriteIntWorkFlash((uint8_t*)&tmpdata, AppAddr , 1024) != 1)
//             {
//                 //重刷
//                 Debug_Printf(PRINT_LEVEL_LOG,"boot update:write Block fail: 0x%x\r\n",AppAddr);
//                 i--;
//                 retry_count++;
//                 ExflashAppAddr = ext_flash_addr_use;//地址恢复
//                 AppAddr = int_flash_addr_use;
//                 break;
//             }

//             uint8_t cpydata[1024] = {0};
//             int ret = 0;
//             while ((ret = ReadIntWorkFlash((uint8_t*)&cpydata, AppAddr, 1024)) != 0 && retry_count++ < max_retry)//读
//             {
//                 vTaskDelay(5UL);
//                 Debug_Printf(PRINT_LEVEL_LOG,"update:read 0x%x fail(ret:%d)\r\n", AppAddr, ret);
//             }

//             if (memcmp(cpydata,tmpdata,1024))
//             {
//                 //重刷
//                 Debug_Printf(PRINT_LEVEL_LOG,"boot update:check Block fail: 0x%x\r\n",AppAddr);
//                 i--;
//                 retry_count++;
//                 ExflashAppAddr = ext_flash_addr_use;//地址恢复
//                 AppAddr = int_flash_addr_use;
//                 break;
//             }

//             ExflashAppAddr +=1024;
//             AppAddr +=1024;

//             if((i*8+j) % 100 == 0)
//                 Debug_Printf(PRINT_LEVEL_LOG,"i = %d\r\n", i*8+j);
//         }
// 	}

// 	PamBuffer.BootValid = 0x03;   //APP升级后改为 03; 01是有效; 00是无效;02是升级中
// 	write_param();
//     return 0;
// }

int copytoboot(int update_retry)
{
    uint32_t ext_flash_base = BOOT_FLASH_BASE;
    uint32_t int_flash_base = 0x00400000;
    uint8_t cpydata[1024] = {0};
    if(PamBuffer.BootFileSize == 0)
    {
    	 Debug_Printf(PRINT_LEVEL_LOG,"boot update size error\r\n");
    	 return;
    }
    int bagnum = PamBuffer.BootFileSize / (8 * 1024) + 1; // 按8KB块计算总数
    const int max_retry = 150;
    int retry_count = 0;

    if (update_retry >= 3) //强刷
	{
        Debug_Printf(PRINT_LEVEL_LOG,"start boot update(emergency),bagnum:%d\r\n",bagnum);
        for(int i=0; i<bagnum; i++) 
		{
            uint32_t ext_block_addr = ext_flash_base + i*8*1024;
            uint32_t int_block_addr = int_flash_base + i*8*1024;
            
            // if(!Flash_SE(int_block_addr)) 
			// {
            //     Debug_Printf(PRINT_LEVEL_LOG,"Erase block 0x%08X failed\r\n", int_block_addr);
            //     // return -1;
            // }

            for(int j=0; j<8; j++) 
			{
                uint32_t ext_sub_addr = ext_block_addr + j*1024;
                uint32_t int_sub_addr = int_block_addr + j*1024;
                
                if(read_updateflash(tmpdata, ext_sub_addr, 1024) != 0 ||
                   WriteIntWorkFlash(tmpdata, int_sub_addr, 1024) == 0) 
                {
                    Debug_Printf(PRINT_LEVEL_LOG,"Emergency write failed @0x%08X\r\n", int_sub_addr);
					vTaskDelay(10UL);
                    // return -1;
                }
            }
        }
        Debug_Printf(PRINT_LEVEL_LOG,"boot update(emergency) end\r\n");
        return 0;
    }

    /* 正常模式，带校验写入 */
    Debug_Printf(PRINT_LEVEL_LOG,"start boot update,bagnum:%d\r\n",bagnum);

    for(int i=0; i< 2; i++) //刷写前先将code区前2块擦除
	{
        uint32_t ext_block_addr = ext_flash_base + i*8*1024;
        uint32_t int_block_addr = int_flash_base + i*8*1024;

        /* 阶段2：擦除块 */
		if(isFlashBlockStartAddr(int_block_addr))
		{
            if(Flash_SE(int_block_addr))
            {
                vTaskDelay(10UL);
            }
			else
			{
				Debug_Printf(PRINT_LEVEL_LOG,"Erase failed @0x%08X, retry\r\n", int_block_addr);
				vTaskDelay(5UL);
				retry_count++;
				i--;  // 重试当前块
				continue;
			}
		}
    }

    for(int i=2; i<bagnum; i++) //跳过前2块
	{
        if(retry_count > max_retry) {
            Debug_Printf(PRINT_LEVEL_LOG,"Max retry exceeded\r\n");
            return -1;
        }

        uint32_t ext_block_addr = ext_flash_base + i*8*1024;
        uint32_t int_block_addr = int_flash_base + i*8*1024;
        int need_update = 0;

        /* 检查块是否需要更新 */
        for(int j=0; j<8; j++) 
		{
            uint32_t ext_sub_addr = ext_block_addr + j*1024;
            uint32_t int_sub_addr = int_block_addr + j*1024;
            
            // 读取外部数据
            if(read_updateflash(tmpdata, ext_sub_addr, 1024) != 0) 
			{
                Debug_Printf(PRINT_LEVEL_LOG,"Ext read fail @0x%08X\r\n", ext_sub_addr);
                need_update = 1;
                break;
            }
            
            // 读取并比较内部数据
            if(ReadIntWorkFlash(cpydata, int_sub_addr, 1024) != 0 ||
               memcmp(tmpdata, cpydata, 1024) != 0) 
            {
                need_update = 1;
                break;
            }
        }

        /* 跳过无需更新的块 */
        if(!need_update) 
		{
            //Debug_Printf(PRINT_LEVEL_LOG,"Block 0x%08X unchanged, skip\r\n", int_block_addr);
            continue;
        }

        /* 阶段2：擦除块 */
		// if(isFlashBlockStartAddr(int_block_addr))
		// {
            // if(Flash_SE(int_block_addr))
            // {
            //     vTaskDelay(10UL);
            // }
		// 	else
		// 	{
		// 		Debug_Printf(PRINT_LEVEL_LOG,"Erase failed @0x%08X, retry\r\n", int_block_addr);
		// 		vTaskDelay(5UL);
		// 		retry_count++;
		// 		i--;  // 重试当前块
		// 		continue;
		// 	}
		// }

        // 写入并校验每个子块
        for(int j=0; j<8; j++) {
            uint32_t ext_sub_addr = ext_block_addr + j*1024;
            uint32_t int_sub_addr = int_block_addr + j*1024;

            // 读取外部数据
            if(read_updateflash(tmpdata, ext_sub_addr, 1024) != 0) {
                Debug_Printf(PRINT_LEVEL_LOG,"Ext read fail @0x%08X\r\n", ext_sub_addr);
				vTaskDelay(5UL);
                retry_count++;
                i--;
                continue;
            }

            // 写入内部
            if(WriteIntWorkFlash((uint8_t*)&tmpdata, int_sub_addr , 1024) == 0) {
                Debug_Printf(PRINT_LEVEL_LOG,"Write fail @0x%08X\r\n", int_sub_addr);
				vTaskDelay(5UL);
                retry_count++;
                i--;
                continue;
            }
            vTaskDelay(1UL);
            // 验证写入
            memset(cpydata, 0, 1024);
            if(ReadIntWorkFlash(cpydata, int_sub_addr, 1024) != 0 ||
               memcmp(tmpdata, cpydata, 1024) != 0) 
            {
                Debug_Printf(PRINT_LEVEL_LOG,"Verify fail @0x%08X\r\n", int_sub_addr);
				vTaskDelay(10UL);
                retry_count++;
                i--;
                continue;
            }
        }
    }

    for(int i=0; i<2; i++) //写入前2块
	{
        if(retry_count > max_retry) {
            Debug_Printf(PRINT_LEVEL_LOG,"Max retry exceeded\r\n");
            return -1;
        }

        uint32_t ext_block_addr = ext_flash_base + i*8*1024;
        uint32_t int_block_addr = int_flash_base + i*8*1024;

        // 写入并校验每个子块
        for(int j=0; j<8; j++) {
            uint32_t ext_sub_addr = ext_block_addr + j*1024;
            uint32_t int_sub_addr = int_block_addr + j*1024;

            // 读取外部数据
            if(read_updateflash(tmpdata, ext_sub_addr, 1024) != 0) {
                Debug_Printf(PRINT_LEVEL_LOG,"Ext read fail @0x%08X\r\n", ext_sub_addr);
				vTaskDelay(5UL);
                retry_count++;
                i--;
                continue;
            }

            // 写入内部
            if(WriteIntWorkFlash((uint8_t*)&tmpdata, int_sub_addr , 1024) == 0) {
                Debug_Printf(PRINT_LEVEL_LOG,"Write fail @0x%08X\r\n", int_sub_addr);
				vTaskDelay(5UL);
                retry_count++;
                i--;
                continue;
            }
            vTaskDelay(1UL);
            // 验证写入
            memset(cpydata, 0, 1024);
            if(ReadIntWorkFlash(cpydata, int_sub_addr, 1024) != 0 ||
               memcmp(tmpdata, cpydata, 1024) != 0) 
            {
                Debug_Printf(PRINT_LEVEL_LOG,"Verify fail @0x%08X\r\n", int_sub_addr);
				vTaskDelay(10UL);
                retry_count++;
                i--;
                continue;
            }
        }
    }

    Debug_Printf(PRINT_LEVEL_LOG,"boot update success\r\n");
    return 0;
}

int copytoexboot()
{
    uint32_t ext_flash_base = BOOT_FLASH_BASE;
    uint32_t int_flash_base = 0x00400000;
    uint8_t *cpydata = NULL;
    cpydata = pvPortMalloc(sizeof(uint8_t) * 1024);
//    uint8_t cpydata[1024] = {0};

    int bagnum = 128; // 按8KB块计算总数
    const int max_retry = 150;
    int retry_count = 0;

//    if (update_retry >= 3) //强刷
//	{
//        Debug_Printf(PRINT_LEVEL_LOG,"start boot update(emergency),bagnum:%d\r\n",bagnum);
//        for(int i=0; i<bagnum; i++)
//		{
//            uint32_t ext_block_addr = ext_flash_base + i*8*1024;
//            uint32_t int_block_addr = int_flash_base + i*8*1024;
//
//            // if(!Flash_SE(int_block_addr))
//			// {
//            //     Debug_Printf(PRINT_LEVEL_LOG,"Erase block 0x%08X failed\r\n", int_block_addr);
//            //     // return -1;
//            // }
//
//            for(int j=0; j<8; j++)
//			{
//                uint32_t ext_sub_addr = ext_block_addr + j*1024;
//                uint32_t int_sub_addr = int_block_addr + j*1024;
//
//                if(read_updateflash(tmpdata, ext_sub_addr, 1024) != 0 ||
//                   WriteIntWorkFlash(tmpdata, int_sub_addr, 1024) == 0)
//                {
//                    Debug_Printf(PRINT_LEVEL_LOG,"Emergency write failed @0x%08X\r\n", int_sub_addr);
//					vTaskDelay(10UL);
//                    // return -1;
//                }
//            }
//        }
//        Debug_Printf(PRINT_LEVEL_LOG,"boot update(emergency) end\r\n");
//        return 0;
//    }

    /* 正常模式，带校验写入 */
    Debug_Printf(PRINT_LEVEL_LOG,"start boot copy,bagnum:%d\r\n",bagnum);

    for(int i=0; i< 2; i++) //刷写前先将code区前2块擦除
	{
        uint32_t ext_block_addr = ext_flash_base + i*8*1024;
        uint32_t int_block_addr = int_flash_base + i*8*1024;

        /* 阶段2：擦除块 */
		if(SpiFlash_bankcheck(ext_block_addr))
		{

            if(clear_uds_workflash(ext_block_addr) == 0)
            {
                vTaskDelay(10UL);
            }
			else
			{
				Debug_Printf(PRINT_LEVEL_LOG,"Erase failed @0x%08X, retry\r\n", ext_block_addr);
				vTaskDelay(5UL);
				retry_count++;
				i--;  // 重试当前块
				continue;
			}
		}
    }

    for(int i=2; i<bagnum; i++) //跳过前2块
	{
        if(retry_count > max_retry) {
            Debug_Printf(PRINT_LEVEL_LOG,"Max retry exceeded\r\n");
            vPortFree(cpydata);
            return -1;
        }

        uint32_t ext_block_addr = ext_flash_base + i*8*1024;
        uint32_t int_block_addr = int_flash_base + i*8*1024;
        int need_update = 0;

        /* 检查块是否需要更新 */
        for(int j=0; j<8; j++)
		{
            uint32_t ext_sub_addr = ext_block_addr + j*1024;
            uint32_t int_sub_addr = int_block_addr + j*1024;

            // 读取外部数据
            if(read_updateflash(tmpdata, ext_sub_addr, 1024) != 0)
			{
                Debug_Printf(PRINT_LEVEL_LOG,"Ext read fail @0x%08X\r\n", ext_sub_addr);
                need_update = 1;
                break;
            }

            // 读取并比较内部数据
            if(ReadIntWorkFlash(cpydata, int_sub_addr, 1024) != 0 ||
               memcmp(tmpdata, cpydata, 1024) != 0)
            {
                need_update = 1;
                break;
            }
        }

        /* 跳过无需更新的块 */
        if(!need_update)
		{
            //Debug_Printf(PRINT_LEVEL_LOG,"Block 0x%08X unchanged, skip\r\n", int_block_addr);
            continue;
        }

        /* 阶段2：擦除块 */
		// if(isFlashBlockStartAddr(int_block_addr))
		// {
            // if(Flash_SE(int_block_addr))
            // {
            //     vTaskDelay(10UL);
            // }
		// 	else
		// 	{
		// 		Debug_Printf(PRINT_LEVEL_LOG,"Erase failed @0x%08X, retry\r\n", int_block_addr);
		// 		vTaskDelay(5UL);
		// 		retry_count++;
		// 		i--;  // 重试当前块
		// 		continue;
		// 	}
		// }

        // 写入并校验每个子块
        for(int j=0; j<8; j++) {
            uint32_t ext_sub_addr = ext_block_addr + j*1024;
            uint32_t int_sub_addr = int_block_addr + j*1024;

            // 读取内部数据
            if(ReadIntWorkFlash(tmpdata, int_sub_addr, 1024) != 0) {
                Debug_Printf(PRINT_LEVEL_LOG,"Ext read fail @0x%08X\r\n", int_sub_addr);
				vTaskDelay(5UL);
                retry_count++;
                i--;
                continue;
            }

            //判断擦除
    		if(SpiFlash_bankcheck(ext_sub_addr))
    		{

                if(clear_uds_workflash(ext_sub_addr) == 0)
                {
                    vTaskDelay(10UL);
                }
    			else
    			{
    				Debug_Printf(PRINT_LEVEL_LOG,"Erase failed @0x%08X, retry\r\n", ext_block_addr);
    				vTaskDelay(5UL);
    				retry_count++;
    				i--;  // 重试当前块
    				continue;
    			}
    		}
            // 写入外部
            if(write_uds_workflash((uint8_t*)&tmpdata, ext_sub_addr , 1024) == 1) {
                Debug_Printf(PRINT_LEVEL_LOG,"Write fail @0x%08X\r\n", ext_sub_addr);
				vTaskDelay(5UL);
                retry_count++;
                i--;
                continue;
            }
            vTaskDelay(1UL);
            // 验证写入
            memset(cpydata, 0, 1024);

            if(read_uds_workflash(cpydata, ext_sub_addr, 1024) != 0 ||
               memcmp(tmpdata, cpydata, 1024) != 0)
            {
                Debug_Printf(PRINT_LEVEL_LOG,"Verify fail @0x%08X\r\n", ext_sub_addr);
				vTaskDelay(10UL);
                retry_count++;
                i--;
                continue;
            }
        }
    }

    for(int i=0; i<2; i++) //写入前2块
	{
        if(retry_count > max_retry) {
            Debug_Printf(PRINT_LEVEL_LOG,"Max retry exceeded\r\n");
            return -1;
        }

        uint32_t ext_block_addr = ext_flash_base + i*8*1024;
        uint32_t int_block_addr = int_flash_base + i*8*1024;

        // 写入并校验每个子块
        for(int j=0; j<8; j++) {
            uint32_t ext_sub_addr = ext_block_addr + j*1024;
            uint32_t int_sub_addr = int_block_addr + j*1024;

            // 读取外部数据
            if(ReadIntWorkFlash(tmpdata, int_sub_addr, 1024) != 0) {
                Debug_Printf(PRINT_LEVEL_LOG,"Ext read fail @0x%08X\r\n", int_sub_addr);
				vTaskDelay(5UL);
                retry_count++;
                i--;
                continue;
            }

            //判断擦除
    		if(SpiFlash_bankcheck(ext_sub_addr))
    		{

                if(clear_uds_workflash(ext_sub_addr) == 0)
                {
                    vTaskDelay(10UL);
                }
    			else
    			{
    				Debug_Printf(PRINT_LEVEL_LOG,"Erase failed @0x%08X, retry\r\n", ext_block_addr);
    				vTaskDelay(5UL);
    				retry_count++;
    				i--;  // 重试当前块
    				continue;
    			}
    		}
            // 写入内部
            if(write_uds_workflash((uint8_t*)&tmpdata, ext_sub_addr , 1024) == 1) {
                Debug_Printf(PRINT_LEVEL_LOG,"Write fail @0x%08X\r\n", ext_sub_addr);
				vTaskDelay(5UL);
                retry_count++;
                i--;
                continue;
            }
            vTaskDelay(1UL);
            // 验证写入
            memset(cpydata, 0, 1024);
            if(read_uds_workflash(cpydata, ext_sub_addr, 1024) != 0 ||
               memcmp(tmpdata, cpydata, 1024) != 0)
            {
                Debug_Printf(PRINT_LEVEL_LOG,"Verify fail @0x%08X\r\n", ext_sub_addr);
				vTaskDelay(10UL);
                retry_count++;
                i--;
                continue;
            }
        }
    }

    Debug_Printf(PRINT_LEVEL_LOG,"boot copy success\r\n");
    vPortFree(cpydata);
    return 0;
}
//extern void copytoboot();
extern uint8_t imeiValid;
extern uint8_t sreg_send;//发送状态
static int update(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	uint8_t data = 0;
	sscanf((char const*)argv[0], "%u", &data );

	if(data == 1)
	{
        STAY_IN_BOOT0_Info data = {0xA5};
        StayInBoot_write(&data);

        AUTO_PART_Info AutoPart = {0};

        AutoPart.info = 0x5AA5;
		AutoPart_write(&AutoPart);
//	   Flash_SE(0x10000000);

//	   uint8_t data[256] = {0xA5};
//	   Flash_WriteBufferDirect(data, 0x10000000, 256);
//	   write_workflash(data, STAY_IN_BOOT0_BASE, 256);
   

	    vTaskDelay(1000UL);
	    log_close();
	    sys_reset();
	}
	else if(data == 2)
	{
		copytoboot(0);
	}
	else if(data == 3)
	{
		PamBuffer.Btvalid = 0x01;
//		PamBuffer.BtFileSize = 1614548;

		write_param();
		Debug_Printf(PRINT_LEVEL_LOG,"update bt.\r\n");
	}
	else if(data == 4)
	{
		PamBuffer.ScmValid = 0x01;
//		PamBuffer.ScmFileSize = 10353688;

		write_param();
		Debug_Printf(PRINT_LEVEL_LOG,"update scm.\r\n");
	}
	else if(data == 5)
	{
		PamBuffer.ScmValid = 0x00;
		PamBuffer.Btvalid = 0x00;

		write_param();
		Debug_Printf(PRINT_LEVEL_LOG,"clear scm bt update flag.\r\n");
	}
	else if(data == 6)
	{
		uint8_t tmp_imei[16] = {0};
	    cfg_set_by_id(CFG_ITEM_IMEI, tmp_imei, 16, 0);
	    cfg_set_by_id(CFG_ITEM_IMEI_TT, tmp_imei, 16, 0);

	    uint8_t tmp_at[30] = {0};
	    snprintf(tmp_at, sizeof(tmp_at) ,"AT^CGSN=\"123456789012345\"\r\n");

	    UihFrameCreate(tmp_at, 26);

	    imeiValid = 0;

		Debug_Printf(PRINT_LEVEL_LOG,"clear tt imei.\r\n");
	}
	else if(data == 7)
	{
	    char sn[15] = {20};

	    cfg_set_para(CFG_ITEM_SN, sn, 8);

	    Debug_Printf(PRINT_LEVEL_LOG,"clear sn.\r\n");
	}
	else if(data == 8)
	{
		PamBuffer.SinReg = 0;
		sreg_send = 0;//手动控制再发一次
		Debug_Printf(PRINT_LEVEL_LOG,"clear SinReg to 0.\r\n");
	}
	else
	{
		Debug_Printf(PRINT_LEVEL_LOG,"update 1 --> go to boot.\r\n");
		Debug_Printf(PRINT_LEVEL_LOG,"update 2 --> update bt.(invalid)\r\n");
		Debug_Printf(PRINT_LEVEL_LOG,"update 3 --> update bt.\r\n");
		Debug_Printf(PRINT_LEVEL_LOG,"update 4 --> update scm.\r\n");
		Debug_Printf(PRINT_LEVEL_LOG,"update 5 --> clear scm bt update flag.\r\n");
		Debug_Printf(PRINT_LEVEL_LOG,"update 6 --> clear tt imei.\r\n");
		Debug_Printf(PRINT_LEVEL_LOG,"update 7 --> clear sn.\r\n");
	}


//   Flash_SE(0x10000000);
//
//   uint8_t data[8] = {0xA5};
//   Flash_WriteBufferDirect(data, 0x10000000, 8);
//
//   vTaskDelay(1000UL);
//   log_close();
//   sys_reset();

//	PamBuffer.BootValid = 0x01;
//	if(PamBuffer.BootValid == 0x01)
//	{
//		Debug_Printf(PRINT_LEVEL_LOG,"update copy start. %d\r\n", xTaskGetTickCount());
//		if(memcpy(PamBuffer.BootHash256, PamBuffer.BootLastHash256, 32))
//		{
//			copytoboot();
//		}
//		else
//		{
//			PamBuffer.BootValid = 0x02;   //APP升级后改为 02; 01是有效; 00是无效
//			WriteIntWorkFlash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
//		}
//		Debug_Printf(PRINT_LEVEL_LOG,"update copy end. %d\r\n", xTaskGetTickCount());
//	}
//	else if(PamBuffer.BootValid == 0x00)
//	{
//		Debug_Printf(PRINT_LEVEL_LOG,"boot bag is invalid!!!\r\n");
//	}
//	else if(PamBuffer.BootValid == 0x02)
//	{
//		Debug_Printf(PRINT_LEVEL_LOG,"boot bag is use!!!\r\n");
//	}
//	else
//	{
//		Debug_Printf(PRINT_LEVEL_LOG,"unknown state!!!\r\n");
//	}
}

static uint32_t inflash_parse_calc_crc(uint32_t base, const uint8_t *data, int len)
{
    uint8_t i = 0;
    uint32_t crc = base;

    while(len != 0)
    {
        crc ^= *data;

        for(i = 0; i < 8; i++)
        {
            if(crc & 1)
            {
                crc >>= 1;
                crc ^= 0xEDB88320u;
            }
            else
            {
                crc >>= 1;
            }
        }

        data = &data[1];
        len--;
    }

    return crc;
}

//计算外部flash某区域的crc
uint32_t check_flash_crc(unsigned int addr, unsigned int ReadNum, int mode)
{
	uint32_t crc32_flash = 0xFFFFFFFF;
	uint32_t check_flash_len = 0;
	uint8_t * tmpdata = (uint8_t *)pvPortMalloc(1024);
	int bagnum = ReadNum/1024;//一次转1kb，共多少次
    int retry_count = 0; 

    if (!tmpdata) 
    {
        Debug_Printf(PRINT_LEVEL_LOG, "mem alloc failed for tmpdata\r\n");
        return;
    }

	for(int i=0;i<bagnum;i++)
	{
		if (mode == 0)
        {
            while (ReadIntWorkFlash(tmpdata, addr, 1024) != 0 && retry_count++ < 30)//读内部flash
            {
                vTaskDelay(8UL);
                Debug_Printf(PRINT_LEVEL_LOG,"crc32:read 0x%x fail\r\n", addr);
            }
        }
        else
        {
            while (read_updateflash(tmpdata, addr, 1024) != 0 && retry_count++ < 30)//读外部flash
            {
                vTaskDelay(8UL);
                Debug_Printf(PRINT_LEVEL_LOG,"crc32:read 0x%x fail\r\n", addr);
            }
        }
		crc32_flash = inflash_parse_calc_crc(crc32_flash, tmpdata, 1024);
		check_flash_len += 1024;
		addr += 1024;
	}

	if(ReadNum%1024 >0)
	{
		int len = ReadNum%1024;//最后一次长度
		memset(tmpdata,0,(1024));
        if (mode == 0)
        {
            while (ReadIntWorkFlash(tmpdata, addr, 1024) != 0 && retry_count++ < 30)//读
            {
                vTaskDelay(8UL);
                Debug_Printf(PRINT_LEVEL_LOG,"crc32:read 0x%x fail\r\n", addr);
            }
        }
        else
        {
            while (read_updateflash(tmpdata, addr, 1024) != 0 && retry_count++ < 30)//读
            {
                vTaskDelay(8UL);
                Debug_Printf(PRINT_LEVEL_LOG,"crc32:read 0x%x fail\r\n", addr);
            }
        }
		
		crc32_flash = inflash_parse_calc_crc(crc32_flash, tmpdata, len);
		check_flash_len += len;
	}
    vPortFree(tmpdata);
	Debug_Printf(PRINT_LEVEL_LOG,"crc32(%x) len(%d)\r\n", crc32_flash, check_flash_len);

	return crc32_flash;
}


void getcrc(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
    int data=0;
    sscanf((char const*)argv[0], "%d", &data );

    if (data == 0)
    {
    	Debug_Printf(PRINT_LEVEL_LOG, "\r\n\r\ncheck boot start. %d\r\n", xTaskGetTickCount());
        check_flash_crc(0x400000,PamBuffer.BootFileSize,0);
        Debug_Printf(PRINT_LEVEL_LOG, "\r\n\r\ncheck copy boot end. %d\r\n", xTaskGetTickCount());
    }
    else if(data == 1)
    {
    	Debug_Printf(PRINT_LEVEL_LOG, "\r\n\r\ncheck app start. %d\r\n", xTaskGetTickCount());
        check_flash_crc(0x500000,PamBuffer.AppFileSize,0);
        Debug_Printf(PRINT_LEVEL_LOG, "\r\n\r\ncheck copy app end. %d\r\n", xTaskGetTickCount());
    }
    else if(data == 2)
    {
    	Debug_Printf(PRINT_LEVEL_LOG, "\r\n\r\ncheck boot flash start. %d\r\n", xTaskGetTickCount());
        check_flash_crc(BOOT_FLASH_BASE,PamBuffer.BootFileSize,1);
        Debug_Printf(PRINT_LEVEL_LOG, "\r\n\r\ncheck boot flash end. %d\r\n", xTaskGetTickCount());
    }
    else if(data == 3)
    {
    	Debug_Printf(PRINT_LEVEL_LOG, "\r\n\r\ncheck app flash start. %d\r\n", xTaskGetTickCount());
        check_flash_crc(CODE_FLASH_BASE,PamBuffer.AppFileSize,1);
        Debug_Printf(PRINT_LEVEL_LOG, "\r\n\r\ncheck app flash end. %d\r\n", xTaskGetTickCount());
    }
    else if(data == 4)//app备份区
    {
    	Debug_Printf(PRINT_LEVEL_LOG, "\r\n\r\ncheck app flash start. %d\r\n", xTaskGetTickCount());
        check_flash_crc(BACKUP_FLASH_BASE,PamBuffer.AppFileSize,1);
        Debug_Printf(PRINT_LEVEL_LOG, "\r\n\r\ncheck app flash end. %d\r\n", xTaskGetTickCount());
    }
}

extern char defalut_sms_phone_number[20];
extern char defalut_call_phone_number[20];
void setecallphone(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	uint8_t data = 0;
	sscanf((char const*)argv[0], "%u", &data );

	if(data == 1)   //~{D,HO~}ECALL~{:EBk~}
	{
		if(strlen(argv[1]) > sizeof(defalut_call_phone_number))
		{
			Debug_Printf(PRINT_LEVEL_LOG,"set defalut call phone number too long .\n");
			return;
		}

		memset(defalut_call_phone_number, 0, strlen(defalut_call_phone_number));
		memcpy(defalut_call_phone_number, argv[1], strlen(argv[1]));
	    cfg_set_para(CFG_ITEM_CALL_CENTER_NUM, defalut_call_phone_number, 16);
		Debug_Printf(PRINT_LEVEL_LOG,"set defalut call phone number ok.\n");
	}
	else if(data == 2)  //~{D,HO6LPE:EBk~}
	{
		if(strlen(argv[1]) > sizeof(defalut_sms_phone_number))
		{
			Debug_Printf(PRINT_LEVEL_LOG,"set defalut sms phone number too long .\n");
			return;
		}

		memset(defalut_sms_phone_number, 0, strlen(defalut_sms_phone_number));
		memcpy(defalut_sms_phone_number, argv[1], strlen(argv[1]));
	    cfg_set_para(CFG_ITEM_SMS_FORWARD_NUM, defalut_sms_phone_number, 16);
		Debug_Printf(PRINT_LEVEL_LOG,"set defalut sms phone number ok.\n");
	}
	else if(data == 3)  //~{D,HO6LPE:EBk~}
	{
		if(strlen(argv[1]) > sizeof(sreg_phonenum))
		{
			Debug_Printf(PRINT_LEVEL_LOG,"set register phone number too long .\n");
			return;
		}

		memset(sreg_phonenum, 0, strlen(sreg_phonenum));
		memcpy(sreg_phonenum, argv[1], strlen(argv[1]));
		Debug_Printf(PRINT_LEVEL_LOG,"set register phone number ok.\n");
	}
	else
	{
		Debug_Printf(PRINT_LEVEL_LOG,"setecall 1 xxxxxx --> set default ecall phone.\r\n");
		Debug_Printf(PRINT_LEVEL_LOG,"setecall 2 xxxxxx --> set default sms number .\r\n");
		Debug_Printf(PRINT_LEVEL_LOG,"setecall 3 xxxxxx --> set default sms number .\r\n");
	}
}
extern void scm_rst();
//extern void scmuart_set_baudrate(uint32_t baud);
static void tt_rst(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	scm_rst();

	return;
}
static void set_ttbaud(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	uint32_t data=0;
	    sscanf((char const*)argv[0], "%u", &data );
//	scmuart_set_baudrate(data);
	return;
}
static void scm_up_start(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
    set_scmup_filesize(PamBuffer.ScmFileSize - 2048);
	scmup_start();
    // PamBuffer.Scmvalid = 0x01;
    // write_workflash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
    m_printf("scm update start\r\n");
	return;
}

void tt_ota_start()
{
	m_printf("scm update start\r\n");
	set_scmup_filesize(PamBuffer.ScmFileSize);
	scmup_start();
}

void showflash( uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.AppFileSize = %d\r\n", PamBuffer.AppFileSize);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.AppHash256 = ");
	for(uint8_t i = 0; i < 32; i++)
	{
		Debug_Printf(PRINT_LEVEL_LOG, "%02x ", PamBuffer.AppHash256[i]);
	}
	Debug_Printf(PRINT_LEVEL_LOG, "\r\n");

	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.AppLastHash256 = ");
	for(uint8_t i = 0; i < 32; i++)
	{
		Debug_Printf(PRINT_LEVEL_LOG, "%02x ", PamBuffer.AppLastHash256[i]);
	}
	Debug_Printf(PRINT_LEVEL_LOG, "\r\n");

	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.Appvalid = %d\r\n", PamBuffer.Appvalid);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.BootFileSize = %d\r\n", PamBuffer.BootFileSize);

	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.BootHash256 = ");
	for(uint8_t i = 0; i < 32; i++)
	{
		Debug_Printf(PRINT_LEVEL_LOG, "%02x ", PamBuffer.BootHash256[i]);
	}
	Debug_Printf(PRINT_LEVEL_LOG, "\r\n");

	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.BootLastHash256 = ");
	for(uint8_t i = 0; i < 32; i++)
	{
		Debug_Printf(PRINT_LEVEL_LOG, "%02x ", PamBuffer.BootLastHash256[i]);
	}
	Debug_Printf(PRINT_LEVEL_LOG, "\r\n");

	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.BackUpValid = %d\r\n", PamBuffer.BackUpValid);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.BootValid = %d\r\n", PamBuffer.BootValid);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.BtFileSize = %d\r\n", PamBuffer.BtFileSize);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.MessageCnt = %d\r\n", PamBuffer.MessageCnt);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.MsdCnt = %d\r\n", PamBuffer.MsdCnt);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.SinReg = %d\r\n", PamBuffer.SinReg);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.TspReg = %d\r\n", PamBuffer.TspReg);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.Btvalid = %d\r\n", PamBuffer.Btvalid);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.ScmValid = %d\r\n", PamBuffer.ScmValid);

	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.msg_state.MsgTotal = %d\r\n", PamBuffer.msg_state.MsgTotal);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.msg_state.MSDTotal = %d\r\n", PamBuffer.msg_state.MSDTotal);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.msg_state.CallTimeThreshold = %d\r\n", PamBuffer.msg_state.CallTimeThreshold);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.msg_state.TodayCallTimeThreshold = %d\r\n", PamBuffer.msg_state.TodayCallTimeThreshold);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.msg_state.CurretnCallTime = %d\r\n", PamBuffer.msg_state.CurretnCallTime);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.msg_state.CurretnMsgThreshold = %d\r\n", PamBuffer.msg_state.CurretnMsgThreshold);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.msg_state.MsgTotalThreshold = %d\r\n", PamBuffer.msg_state.MsgTotalThreshold);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.msg_state.MsdThreshold = %d\r\n", PamBuffer.msg_state.MsdThreshold);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.msg_state.CurrenMsdCnt = %d\r\n", PamBuffer.msg_state.CurrenMsdCnt);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.msg_state.CurrentCustomMsgCnt = %d\r\n", PamBuffer.TspReg);
	Debug_Printf(PRINT_LEVEL_LOG, "PamBuffer.msg_state.CustomMsgThreshold = %d\r\n", PamBuffer.msg_state.CustomMsgThreshold);
	Debug_Printf(PRINT_LEVEL_LOG, "sizeof(PamBuffer) = %d\r\n", sizeof(Param_Info));
	Debug_Printf(PRINT_LEVEL_LOG, "reflash/endflash(0x%x/0x%x)\n\r",PamBuffer.reflash,PamBuffer.endflash);

//    shcmd_autosarinfo();
    return;
}

void clearflash( uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
    extern void clearworkflash(void);
    clearworkflash();
    m_log("clearflash\r\n");
}
static void setuart_baud(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  int uart_id, baud;
  sscanf((char const*)argv[0], "%u", &uart_id );
  sscanf((char const*)argv[1], "%u", &baud );
  if((baud < 0) || (argc != 2))
  {
	  Debug_Printf(PRINT_LEVEL_LOG, "Invalid parameters \r\n");
	  Debug_Printf(PRINT_LEVEL_LOG, "example : setuart_baud  uart_id(DBG:%d  BT:%d  TT:%d GPS:%d)  baudrate\r\n", DEBUG_UART, BLUETOOTH_UART, SCM_UART, GPS_UART);
	  return;
  }
  uart_set_baudrate_interface(uart_id, baud);
  Debug_Printf(PRINT_LEVEL_LOG, "set baudrate\r\n");
  return;
}

extern uint8_t app_test_mode_switch;
static void appcall_testmode_switch(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  int val1, val2;
  sscanf((char const*)argv[0], "%u", &val1 );
  sscanf((char const*)argv[1], "%u", &val2 );
  app_test_mode_switch = val1;
  if(app_test_mode_switch == 2)
  {
//	  PamBuffer.SinReg = 1;
	  PamBuffer.TspReg = 1;
//        UpdateSboxStatus(SBOX_ST_SIMACTION, PamBuffer.SinReg);
        UpdateSboxStatus(SBOX_ST_TSPACTION, PamBuffer.TspReg);
  }
  Debug_Printf(PRINT_LEVEL_LOG, "appcall_testmode_switch -> %d (0:normal_mode; 1:bt connect limit remove;2:reg call limit remove;)\r\n",app_test_mode_switch);
  return;
}

uint8_t gMsdSendFaild = 0;
static void msdsendstatus(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  int status;
  sscanf((char const*)argv[0], "%u", &status );
  gMsdSendFaild = status;
  Debug_Printf(PRINT_LEVEL_LOG, "msdsendstatus is %d\r\n",gMsdSendFaild);
  return;
}


static void flashstatus(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  int status;
  sscanf((char const*)argv[0], "%u", &status );
  gFlashFaild = status;
  Debug_Printf(PRINT_LEVEL_LOG, "flashstatus is %d\r\n",gFlashFaild);
  return;
}
extern uint8_t checklink();
extern int lwip_tcp_link1(void);
extern int lwip_tcp_link2(void);
extern uint32_t tcp_rx_cunt;
extern uint32_t tcp_tx_cunt;
extern uint32_t scm_rx_cunt;
extern uint32_t scm_tx_cunt;
extern uint32_t scm_tx_cunt_dlc10;
extern int lwip_connect_tcp1 ;
extern int lwip_connect_tcp2 ;
extern int lwip_connect_icc ;
extern int lwip_connect_ios ;
#include "../midware/eth/phy.h"
static void link(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	Debug_Printf(PRINT_LEVEL_LOG, "\r\ntcp_rx:    [%d] \r\n",tcp_rx_cunt);
	Debug_Printf(PRINT_LEVEL_LOG, "tcp_tx:    [%d] \r\n",tcp_tx_cunt);
	Debug_Printf(PRINT_LEVEL_LOG, "scm_rx:    [%d] \r\n",scm_rx_cunt);
	Debug_Printf(PRINT_LEVEL_LOG, "scm_tx:    [%d](%d) \r\n",scm_tx_cunt,scm_tx_cunt_dlc10);
	Debug_Printf(PRINT_LEVEL_LOG, "\r\n----------------------link info---------------------\r\n");
	if(checklink())
	{
		Debug_Printf(PRINT_LEVEL_LOG, "link up\r\n");
	}
	else
	{
		Debug_Printf(PRINT_LEVEL_LOG, "link down\r\n");
	}

	if(lwip_tcp_link1() < 0){
		Debug_Printf(PRINT_LEVEL_LOG, "tcp link1 down\r\n");
	} else {
		Debug_Printf(PRINT_LEVEL_LOG, "tcp link1 up\r\n");
	}
	if(lwip_tcp_link2() < 0){
		Debug_Printf(PRINT_LEVEL_LOG, "tcp link2 down\r\n");
		} else {
			Debug_Printf(PRINT_LEVEL_LOG, "tcp link2 up\r\n");
		}
	if(lwip_connect_icc>0){
		if(lwip_connect_icc == lwip_connect_tcp1)
		{
			Debug_Printf(PRINT_LEVEL_LOG, "lwip_connect_icc:lwip_connect_tcp1;\r\n");
		}
		else if(lwip_connect_icc == lwip_connect_tcp2)
		{
			Debug_Printf(PRINT_LEVEL_LOG, "lwip_connect_icc:lwip_connect_tcp2;\r\n");
		}
		else
		{
			Debug_Printf(PRINT_LEVEL_LOG, "lwip_connect_icc: ERROR ;\r\n");
		}
	}
	else
	{
		Debug_Printf(PRINT_LEVEL_LOG, "lwip_connect_icc: NULL ;\r\n");
	}
	if(lwip_connect_ios>0){
		if(lwip_connect_ios == lwip_connect_tcp1)
		{
			Debug_Printf(PRINT_LEVEL_LOG, "lwip_connect_ios:lwip_connect_tcp1;\r\n");
		}
		else if(lwip_connect_ios == lwip_connect_tcp2)
		{
			Debug_Printf(PRINT_LEVEL_LOG, "lwip_connect_ios:lwip_connect_tcp2;\r\n");
		}
		else
		{
			Debug_Printf(PRINT_LEVEL_LOG, "lwip_connect_ios: ERROR ;\r\n");
		}
		}
	else
	{
		Debug_Printf(PRINT_LEVEL_LOG, "lwip_connect_ios: NULL ;\r\n");
	}
	Debug_Printf(PRINT_LEVEL_LOG, "----------------------------------------------------\r\n");
	Debug_Printf(PRINT_LEVEL_LOG, "link SQI:%d\r\n",getSQIReading_16Level());
}
static void link_check(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	double distanceToFault;
	char cableStatus;
	getVCTReading(&distanceToFault,&cableStatus);
	switch(cableStatus)
	{
	case 't':Debug_Printf(PRINT_LEVEL_LOG, "phy ok distanceToFault:%lf\r\n",distanceToFault);
		break;
	case 'o':Debug_Printf(PRINT_LEVEL_LOG, "phy open distanceToFault:%lf\r\n",distanceToFault);
		break;
	case 's':Debug_Printf(PRINT_LEVEL_LOG, "phy short distanceToFault:%lf\r\n",distanceToFault);
		break;
	default:
		break;
	}
}

static void tspreg(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  int status;
  sscanf((char const*)argv[0], "%u", &status );
  if((status > 1) || (argc != 1))
  {
	  Debug_Printf(PRINT_LEVEL_LOG, "Invalid parameters \r\n");
	  Debug_Printf(PRINT_LEVEL_LOG, "example : 1:set; 0:clear\r\n");
	  return;
  }

  if(status == 1)
  {
	  PamBuffer.SinReg = 1;
	  PamBuffer.TspReg = 1;
	  Debug_Printf(PRINT_LEVEL_LOG, "set reg flag.\r\n");
  }
  else if(status == 0)
  {
	  PamBuffer.SinReg = 0;
	  PamBuffer.TspReg = 0;
	  Debug_Printf(PRINT_LEVEL_LOG, "clear reg flag.\r\n");
  }
  else
  {
	  Debug_Printf(PRINT_LEVEL_LOG, "error reg flag.\r\n");
    return;
  }

    UpdateSboxStatus(SBOX_ST_SIMACTION, PamBuffer.SinReg);
    UpdateSboxStatus(SBOX_ST_TSPACTION, PamBuffer.TspReg);

  write_param();
  Debug_Printf(PRINT_LEVEL_LOG, "TSP : %d, SIM : %d\r\n",PamBuffer.TspReg, PamBuffer.SinReg);
  return;
}

int is_valid_hex_char(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
}
extern volatile uint32_t ios_rcv_data;
extern uint32_t Downlink_data1 ;
extern uint32_t Downlink_data2 ;
extern uint32_t Downlink_data3 ;
extern uint32_t Downlink_data4;
extern uint32_t scm_enqueue_cunt ;
extern uint32_t send_while_cunt ;
extern uint32_t scm_enqueue_cunt2 ;
extern uint32_t scm_cunt_subtract ;
extern uint32_t send_to_app_cunt;

extern uint32_t send_error_cunt ;
extern Lpuart_Uart_Ip_StatusType send_state ;
extern int buffererror;

extern  uint32_t bt_rcv1 ;
extern  uint32_t bt_rcv2 ;
extern uint8_t callstate;
extern uint8_t link_select;
extern uint8_t linkchange_ctrl;
static void scm_show(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
//	buffererror
	Debug_Printf(PRINT_LEVEL_LOG, "----------------------------scm_show-------------------------\r\n");
	Debug_Printf(PRINT_LEVEL_LOG, "\r\nlink_select: [%d] (1-ETH;2-BT;3-IOS;) \r\n",link_select);
	Debug_Printf(PRINT_LEVEL_LOG, "\r\nlinkchange_ctrl: [%d] \r\n",linkchange_ctrl);
	Debug_Printf(PRINT_LEVEL_LOG, "call-state [%d] \r\n",callstate);
	Debug_Printf(PRINT_LEVEL_LOG, "buffer-error [%d] \r\n",buffererror);

	Debug_Printf(PRINT_LEVEL_LOG, "\r\nTT_module  --> scm_uart:   [%d] \r\n",Downlink_data1);
	Debug_Printf(PRINT_LEVEL_LOG, "scm_uart   --> scm_buffer: [%d]   (scm_buffer full cunt:[%d])\r\n",scm_enqueue_cunt,scm_enqueue_cunt2);
	Debug_Printf(PRINT_LEVEL_LOG, "scm_buffer --> scm_task :  [%d] (%d)\r\n",Downlink_data2,scm_cunt_subtract);
	Debug_Printf(PRINT_LEVEL_LOG, "scm_task   --> bt_uart:    [%d] (%d)\r\n",Downlink_data3,Downlink_data4);

	Debug_Printf(PRINT_LEVEL_LOG, "BT_module  --> bt_uart:    [%d] \r\n",bt_rcv1);
	Debug_Printf(PRINT_LEVEL_LOG, "bt_uart    --> bt_task:    [%d] \r\n",bt_rcv2);
	Debug_Printf(PRINT_LEVEL_LOG, "\r\nios_rcv:    [%d] \r\n",ios_rcv_data);
	Debug_Printf(PRINT_LEVEL_LOG, "\r\nscm_error_cnt:    [%d] \r\n",scm_error_cnt);
	Debug_Printf(PRINT_LEVEL_LOG, "\r\nPamBuffer.SinReg:    [%d] \r\n",PamBuffer.SinReg);

	Debug_Printf(PRINT_LEVEL_LOG, "***************Whitelist************\r\n");
	for(uint8_t i = 0;i<WHITELISTNUM;i++)
	{
		Debug_Printf(PRINT_LEVEL_LOG,"[mac%d]:",i+1);
		if(is_valid_hex_char(PamBuffer.Whitelist[i][1]))
		{
			for(uint8_t j=1;j<13;j++)
			{
				Debug_Printf(PRINT_LEVEL_LOG,"%c",PamBuffer.Whitelist[i][j]);
			}
		}
		else
		{
			Debug_Printf(PRINT_LEVEL_LOG,"NULL");
		}
		Debug_Printf(PRINT_LEVEL_LOG,"\r\n");
	}
	Debug_Printf(PRINT_LEVEL_LOG, "************************************\r\n");
//	  m_printf("SBOX       --> APP:        [%d] \r\n",send_to_app_cunt);

//	  m_printf("\nsend_error_cunt[%d] \r\n",send_error_cunt);
//	  m_printf("send_while_cunt[%d] \r\n",send_while_cunt);
	Debug_Printf(PRINT_LEVEL_LOG, "-------------------------------------------------------------\r\n");
  return;
}

static void scm_show_clear(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	scm_error_cnt = 0;
	ios_rcv_data =0;
	buffererror=0;
	Downlink_data1=0;
	scm_enqueue_cunt=0;
	scm_enqueue_cunt2=0;
	Downlink_data2=0;
	Downlink_data3=0;
	Downlink_data4 = 0;
	bt_rcv1=0;
	bt_rcv2=0;
	tcp_rx_cunt = 0;
	tcp_tx_cunt = 0;
	scm_rx_cunt = 0;
	scm_tx_cunt = 0;
	scm_tx_cunt_dlc10 = 0;
	Debug_Printf(PRINT_LEVEL_LOG, "cleanup is over!\r\n");
  return;
}
extern void phy_set_slaver();
extern void phy_set_master();
static void setphy(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	int status;
	  sscanf((char const*)argv[0], "%u", &status );
	  if(status)
	  {
		  phy_set_master();
		  Debug_Printf(PRINT_LEVEL_LOG, "set phy master\r\n");
	  }
	  else
	  {
		  phy_set_slaver();
		  Debug_Printf(PRINT_LEVEL_LOG, "set phy slaver\r\n");
	  }
}
extern uint8_t link_select;
static void link_select_func(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  int status;
  sscanf((char const*)argv[0], "%u", &status );
  if((status > 3) || (argc != 1) || (status < 1))
  {
	  Debug_Printf(PRINT_LEVEL_LOG, "Invalid parameters! \r\n");
	  Debug_Printf(PRINT_LEVEL_LOG, "example : 1:ETH; 2:BT;3:ios\r\n");
	  return;
  }

  link_select = status;
  m_log("dbg set link_select%s\r\n", link_select);

  Debug_Printf(PRINT_LEVEL_LOG, "set link_select to [%d]\r\n",link_select);
  return;
}
uint8_t scm_test_flag = 0;//1开启测试
static void scm_test_func(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  int status;
  sscanf((char const*)argv[0], "%u", &status );
//  if((status > 2) || (argc != 1) || (status < 1))
//  {
//	  m_printf("Invalid parameters! \r\n");
//	  m_printf("example : 1:ETH; 2:BT\r\n");
//	  return;
//  }

  scm_test_flag = status;

  Debug_Printf(PRINT_LEVEL_LOG, "set scm_test_flag to [%d]\r\n",scm_test_flag);
  return;
}
extern void autoEcall();
extern uint8_t auto_ecall_test_ver;
static void autoEcall_test(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  int status;
  sscanf((char const*)argv[0], "%u", &status );
//  if((status > 2) || (argc != 1) || (status < 1))
//  {
//	  m_printf("Invalid parameters! \r\n");
//	  m_printf("example : 1:ETH; 2:BT\r\n");
//	  return;
//  }
  auto_ecall_test_ver = 1;

  if(status == 1)
  {
	  autoEcall();
	  Debug_Printf(PRINT_LEVEL_LOG, "do autoEcal\r\n",scm_test_flag);
  }
  else if(status == 0)
  {
	 extern xQueueHandle que_to_ECALL;

	 msg_heard ecall;
	 ecall.type = MANUALECACLL;
	 ecall.len = 0;
	 xQueueSend(que_to_ECALL, &ecall, 1);
 	 memset(&ecall, 0, sizeof(msg_heard));
 	Debug_Printf(PRINT_LEVEL_LOG, "do mamualEcal\r\n",scm_test_flag);
  }

//  m_printf("do autoEcal\r\n",scm_test_flag);
  return;
}

#include "../../app/update/uds_define.h"
#include "../can/can.h"
void ProgramResponse_test()
{
	uint8_t data[8] = {0};
	uint8_t temp_data = 0;

	data[0] = 0x06;
	data[1] = 0x50;
	data[2] = 0x02;

	temp_data = UDS_P2_SERVER_ECU_T;    	/* unit ms */
    data[3] = temp_data >> 8;
    data[4] = temp_data;
    temp_data = UDS_P2E_SERVER_ECU_T/10;	/* unit 10ms */

    data[5] = temp_data >> 8;
    data[6] = temp_data;
    data[7] = 0xCC;

    CAN_dbc_data_t can_buf = {0};
    can_buf.id      = UDS_CAN_ID_RES;
    can_buf.len        = 8;
    can_buf.type       = 0;
    can_buf.format     = 0;
    can_buf.isCANFDFrame      = 1;
    can_buf.time = 0;
	memcpy(can_buf.data, data, 8);
    can_send(can_buf);
}

static void clearttversion(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	extern uint8_t iccidValid, imsiValid;
	iccidValid = 0;
	imsiValid = 0;
	char temp[50]="";
	cfg_set_by_id(CFG_ITEM_ICCID, temp, 25, 0);
	cfg_set_by_id(CFG_ITEM_IMSI, temp, 16, 0);
	Debug_Printf(PRINT_LEVEL_LOG, "clear tt iccid imsi version & bt version mac!!! \r\n");

	cfg_set_by_id(CFG_ITEM_TT_SW_VERSION, temp, 30, 0);
	cfg_set_by_id(CFG_ITEM_TT_HW_VERSION, temp, 30, 0);
	cfg_set_by_id(CFG_ITEM_BT_VERSION, temp, 20, 0);
	cfg_set_by_id(CFG_ITEM_MAC, temp, 20, 0);
}

static void exit_enginner_mode(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	extern bool gEnginnerModeFlag;
	Debug_Printf(PRINT_LEVEL_LOG, "exit enginner mode!!!\r\n");
	gEnginnerModeFlag = 0;
	Debug_Printf(PRINT_LEVEL_LOG, "exit enginner mode!!!\r\n");
	m_log("exit enginner mode!!!\r\n");

	vTaskDelay(1000UL);
	log_close();
	sys_reset();
}

extern uint8_t APP_OTA_TYPE;
static void set_app_ota_cfg(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
  int data=0;
  int val=0;
    sscanf((char const*)argv[0], "%u", &data );
    sscanf((char const*)argv[1], "%u", &val );
    APP_OTA_TYPE = data;//强制ota类型
    Debug_Printf(PRINT_LEVEL_LOG,"set ota type to[%d]! \r\n",APP_OTA_TYPE);
    PamBuffer.Blacklist[0][0]=val;//ota bin size比较标杆
    Debug_Printf(PRINT_LEVEL_LOG,"set ota size limit to [%d] \r\n",PamBuffer.Blacklist[0][0]);
    m_log("set ota type to[%d]! set ota size limit to [%d]\r\n",APP_OTA_TYPE,PamBuffer.Blacklist[0][0]);
     return;
}

static void setbtname(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
     uint8_t temp[50] = "";
     uint8_t tmp_sn[10] = "";
     uint8_t sn[10] = "";
     unsigned int len = 8;
     uint8_t ret = cfg_get_para(CFG_ITEM_SN, sn, &len);

     memcpy(tmp_sn, &sn[2], 6);

     sprintf(temp,"AT#MMINS-%s\r\n", tmp_sn);
     BT_UART_SEND(temp, strlen(temp));

     if (0 != ret)
     {
         Debug_Printf(PRINT_LEVEL_LOG," set btname failed\r\n");
         return 2;
     }

     Debug_Printf(PRINT_LEVEL_LOG," set btname ok!\r\n");
     return;
}
uint8_t into_up1_flag = 0;//是否要控制进入UP1
static void set_bt_up1(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	into_up1_flag = 1;
	Debug_Printf(PRINT_LEVEL_LOG," set bt up1...\r\n");
     Debug_Printf(PRINT_LEVEL_LOG," set bt up1 ok!\r\n");

     return;
}

static void set_config_code(uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv)
{
	char configcode[30] = {0};

    snprintf(configcode, 30, "%s", (char const*)argv[0]);
    if(strlen(configcode) != 24 )
    {
        Debug_Printf(PRINT_LEVEL_LOG,"error len, must 24\r\n");
        return 1;
    }

	cfg_set_para(CFG_ITEM_VEHI_CONFIG, configcode, 24);

    if(0 == memcmp(configcode, "B60VS0000000000000000000", 24))
    {
    	set_funconfig_value(FUNC_VEHTYPE_B60VS);
    	m_log("shell set config code --> B60VS.\r\n");
    }
    else if(0 == memcmp(configcode, "B41VS0000000000000000000", 24))
    {
    	set_funconfig_value(FUNC_VEHTYPE_B41VS);
    	m_log("shell set config code --> B41VS.\r\n");
    }
    else
	{
    	Debug_Printf(PRINT_LEVEL_LOG, "shell use default cfg --> B60VS.\r\n");
    	m_log("shell use default cfg --> B60VS.\r\n");
    	set_funconfig_value(FUNC_VEHTYPE_B60VS);
	}

	Debug_Printf(PRINT_LEVEL_LOG,"set configcode %s.\r\n", configcode);
	m_log("set configcode %s.\r\n", configcode);

     return;
}

uint8_t tcp_flag = 0;//0 不发送 1 发送

static void clc_count(void)
{
	if(tcp_flag == 1)
	{
		Debug_Printf(PRINT_LEVEL_LOG,"rx_wifi_count-------: %d   \r\n",rx_cmd[7]);
	}
	tcp_flag = !tcp_flag;
	Debug_Printf(PRINT_LEVEL_LOG," tcp_TX_flag = %d  1-NO 0-YES\r\n",tcp_flag);
}



static void uart_speed(void)
{
	Debug_Printf(PRINT_LEVEL_LOG,"speed-------: %d   \r\n",uart_tick[3]);
}

static const commandStruct commandList[] =
{
    {"version",  (void *)showVersion,      "version."},
	{"reset",  (void *)reset,      "reset."},
    {"getrtctime",  (void *)getrtctime,      "getrtctime ."},
    {"setrtctime",  (void *)setrtctime,      "setrtctime ."},
    {"checkadc",  (void *)checkadc,      "checkadc ."},
    {"send_bt",  (void *)send_bt,      "send_bt ."},
    {"send_at",  (void *)send_at,      "send_at ."},
	{"setdbg",  (void *)setdbg,      "setdbg ."},
	{"setio",  (void *)setio,      "setio ."},
//	{"dumpst",  (void *)dumpst,      "dumpst ."},
    {"ls",  (void *)lsfile,      " file list ."},
    {"fatinit",  (void *)fatinit,      " FAT12 init ."},
	{"rx",  (void *)rxbin,      "rx ."},
	{"sleep",  (void *)sleep,      "sleep ."},
	{"cpu_info",  (void *)CPU_info,      "CPU_info ."},
	{"dumpcfg",  (void *)dumpcfg,      "dumpcfg ."},
    {"setdefault",  (void *)cfg_set_default,      "set default cfg."}, 
	{"setvin",  (void *)dev_shell_setvin,      "set vin."}, 
	{"setsn",  (void *)dev_shell_setsn,      "set sn."}, 
	{"hsedemo",  (void *)hsedemo,      "hsedemo."},
	{"dumpcv",  (void *)dumpcv,      "dumpcv."},
	{"update",  (void *)update,      "update."},
	{"setecall", (void *)setecallphone, "setecall"},
	{"showflash",  (void *)showflash,      "showflash ."},
    {"clearflash",  (void *)clearflash,      "clearflash ."},
	{"dumpuds",  (void *)dumpuds,      "dumpuds."},
	{"cleardt",  (void *)cleardt,      "cleardt."},
	{"tt_rst",  (void *)tt_rst,      "tt_rst ."},
	{"setuart_baud",  (void *)setuart_baud,      "setuart_baud ."},
	{"appcall_testmode_switch",  (void *)appcall_testmode_switch,      "appcall_testmode_switch ."},
	{"msdsendstatus",  (void *)msdsendstatus,      "msdsendstatus ."},
	{"flashstatus",  (void *)flashstatus,      "flashstatus ."},
	{"link",  (void *)link,      "link ."},
	{"link_check",  (void *)link_check,      "link_check ."},
	{"tspreg",  (void *)tspreg,      "tspreg ."},
//	{"setmac",  (void *)dev_shell_setcarmac,      "set car mac."},
	{"scm_show",  (void *)scm_show,      "scm_show ."},
	{"scm_show_clear",  (void *)scm_show_clear,      "scm_show_clear ."},
	{"setphy",  (void *)setphy,      "setphy ."},
	{"link_select_func",  (void *)link_select_func,      "link_select_func ."},
	{"scm_test_func",  (void *)scm_test_func,      "scm_test_func ."},
	{"autoEcall_test",  (void *)autoEcall_test,      "autoEcall_test ."},
    {"cansend_test",  (void *)ProgramResponse_test,      "cansend_test ."},
    {"getcrc",  (void *)getcrc,      "update_crc_test ."},
	{"xbin_boot",  (void *)xbin_boot,      "xbin_boot ."},
	{"clearttversion",  (void *)clearttversion,      "clearttversion ."},
	{"exitmode",  (void *)exit_enginner_mode,      "exit_enginner ."},
	{"set_app_ota_cfg",  (void *)set_app_ota_cfg,      "set_app_ota_cfg ."},
	{"scmup",  (void *)scm_up_start,      "scmup start ."},
	{"setbtname",  (void *)setbtname,      "setbtname ."},
	{"setflowcode",  (void *)dev_shell_setflowcode,      "setflowcode ."},
	{"set_bt_up1",  (void *)set_bt_up1,      "set_bt_up1 ."},
	{"setcfgcode",  (void *)set_config_code,      "set_config_code ."},
//	{"send_gt",  (void *)send_gt,      "send_gt ."},
	{"clc_count",  (void *)clc_count,      "clc_count ."},
	{"uart_speed",  (void *)uart_speed,      "uart_speed ."},
};

static void showHelp( uint8_t cmdSource,uint32_t instance )
{
    unsigned int i,j;
    commandStruct *pCmdList;
    Debug_Printf(PRINT_LEVEL_LOG,"Shell command List:num = %d\r\n",shellList[0].cmdNum);
    char buf[200];
    
    for ( i = 0; i < sizeof(shellList)/sizeof(shellList[0]); i++ )
    {
        if ( shellList[i].used )
        {
            pCmdList = shellList[i].cmdList;

            for( j = 0 ; j < shellList[0].cmdNum; j ++ )
            {
                //Debug_Printf(PRINT_LEVEL_LOG,"%.30s - %s\r\n", pCmdList[j].cmdName, pCmdList[j].cmdHelp);
                sprintf(buf,"%.30s - %s\r\n", commandList[j].cmdName, commandList[j].cmdHelp);//.11
            	ShellPrintf(cmdSource,instance,buf,strlen(buf));
            }
        }
    }
}

static unsigned int runCmd( uint8_t cmdSource,uint32_t instance,unsigned char *strLine )
{
    unsigned int argc, i,j;
    unsigned char argv[17][128];//256
    unsigned char *argvv[20];
    commandStruct *pCmdList;

    /* init argv */
    argv[0][0] = 0;
    /* get argv */
    argc = sscanf((char const *)strLine, "%s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s",
            &argv[0][0], &argv[1][0], &argv[2][0], &argv[3][0],
            &argv[4][0], &argv[5][0], &argv[6][0], &argv[7][0],
			&argv[8][0], &argv[9][0], &argv[10][0], &argv[11][0], &argv[12][0],
            &argv[13][0], &argv[14][0], &argv[15][0], &argv[16][0]);

    argvv[0] = argv[1];
    argvv[1] = argv[2];
    argvv[2] = argv[3];
    argvv[3] = argv[4];
    argvv[4] = argv[5];
    argvv[5] = argv[6];
    argvv[6] = argv[7];
    argvv[7] = argv[8];
    argvv[8] = argv[9];
    argvv[9] = argv[10];
    argvv[10] = argv[11];
    argvv[11] = argv[12];
    argvv[12] = argv[13];
    argvv[13] = argv[14];
    argvv[14] = argv[15];
    argvv[15] = argv[16];

    argvv[argc] = argv[0]; //command name

    for ( i = 0; i < sizeof(shellList)/sizeof(shellList[0]); i++ )
    {
        if ( shellList[i].used )
        {
            pCmdList = shellList[i].cmdList;

            for( j = 0 ; j < shellList[i].cmdNum; j ++ )
            {
                if( strcmp((char const *)argv[0], pCmdList[j].cmdName) == 0)
                {
                    ((void(*)(uint8_t,uint32_t,unsigned int, unsigned char**))(unsigned int)pCmdList[j].cmdHandler)
                        ( cmdSource,instance,argc - 1, (unsigned char**)argvv );

                    return 0;
                }
            }
        }
    }
    return 1;
}

unsigned int runShellCMD( uint8_t cmdSource,uint32_t instance,unsigned char *strLine )
{
    unsigned int i = 0, j = 0,len;
    len = strlen( (char const*)strLine );
    for( i = 0; i < len ; i++ )
    {
        if( (strLine[i] == '\r') && (strLine[i+1] == '\n') )
        {
            strLine[i] = '\0';
            if ( runCmd( cmdSource,instance,strLine + j ) )
            {
                Debug_Printf(PRINT_LEVEL_LOG,"Unkown1 shell cmd: %s\r\n", (strLine+j));
                showHelp(cmdSource,instance);
                return 1;
            }
            j = i + 2;
        }
    }
    if(( i == len) && ((j + 1) <= len))//string no \r\n
    {
        if ( runCmd( cmdSource,instance,strLine + j ) )
        {
            Debug_Printf(PRINT_LEVEL_LOG,"Unkown2 shell cmd: %s\r\n", (strLine+j));
            showHelp(cmdSource,instance);
            return 1;
        }
    }
    return 0;
}

void ShellInit( void )
{
    ShellStruct uShell ={   1,              /* used */
                                "user shell",   /* name */
                                0,              /* cmdNum */
                                0               /* cmdlist */
                            };
    uShell.used = 1;
    uShell.cmdNum = sizeof( commandList ) / sizeof( commandList[0] );
    uShell.cmdList = commandList;
    addShellList( &uShell );
    return;
}

void RingbufferInit( void )
{
  create_ringBuffer(&dbg_rx_ring,recvBuff,2048);
}
/* set task event (used in ISR) */
void kernelSetTaskEvent( unsigned int* mask,unsigned int event )
{
    *mask |= event;
    return;
}

void runcmd(void)
{
    runShellCMD(1,0,(unsigned char*)recvPipe);
    memset((void*)recvPipe,0,256);
}

void checkcmd(void)
{
    if(mask & TASK_SYS_EVENT_READ)
    {
        mask &= ( ~~ TASK_SYS_EVENT_READ );
        runcmd();
    }
    
    
}
//
/* Asynchronously receive callback function. */
void dbg_uart_rx_callback(uint8_t rx_data)
{
    uint8_t tempchar;
    static uint8_t lastchar;
//    if (SDRV_UART_RxCompleted == status) 
//    {           

        if(g_xModemCommEnable)
        {
            write_ringBuffer( &rx_data, 1 , &dbg_rx_ring);
        }
        else
        {
            tempchar = rx_data;
        }

        if(g_xModemCommEnable)
        {
            //uart_receive_interface(DEBUG_UART, dbg_uart_user_buffer, 1);
            return;
        }
                

        if(recvPtr>=256) {recvPtr = 0;}
        recvPipe[recvPtr++] = tempchar;
        if(lastchar == '\r' && tempchar == '\n')
        {
            recvPipe[recvPtr++] = 0;
            recvPtr = 0;
            SHELL_EVENT_READ;
        }
        lastchar = tempchar;
        

//    }
    return;
}

void debuguart_init(void)
{
        /* Set port pin for UART */

    uart_init_interface(DEBUG_UART);

}
void log_systeminit()
{
	extern uint8_t wakeup_source_mask;
	BOOT_VERSION version = {0};
	ReadIntWorkFlash(&version,BOOT_VERSION_BASE,sizeof(BOOT_VERSION));
	unsigned int len = 20;
	uint8_t bt_version[20] = {0x00};
		uint8_t tt_sw_version[30] = {0x00};
		uint8_t tt_hw_version[30] = {0x00};

		cfg_get_para(CFG_ITEM_BT_VERSION, bt_version, &len);

		len = 30;
		cfg_get_para(CFG_ITEM_TT_SW_VERSION, tt_sw_version, &len);
		cfg_get_para(CFG_ITEM_TT_HW_VERSION, tt_hw_version, &len);

	    uint8_t snlen = 8;
	    uint8_t sndata[10] = {0};
	    cfg_get_para(CFG_ITEM_SN, sndata, &snlen);
	    uint8_t vin[18] = {0};
	    unsigned int tmp_len = 17;
	    cfg_get_para(CFG_ITEM_VIN, vin, &tmp_len);


	m_log("system_start,wake:%x,version:%s,boot:%s,bt_version:%s,tt_sw:%s,tt_hw:%s,SN:%s,VIN:%s\n",wakeup_source_mask,funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].mcu_minor_ver,version.minor_ver,bt_version,tt_sw_version,tt_hw_version,sndata,vin);
//	m_log("system_start,wake:%x,version:%s,btl_version:%s\n",wakeup_source_mask,MINOR_VER,version.minor_ver);
//	Debug_Printf(PRINT_LEVEL_LOG,"system_start,wake:%x,version:%s,btl_version:%s\n",wakeup_source_mask,MINOR_VER,version.minor_ver);
	if(checklink())
	{
		Debug_Printf(PRINT_LEVEL_LOG, "link up\r\n");
		m_log("link up\r\n");
	}
	else
	{
		Debug_Printf(PRINT_LEVEL_LOG, "link down\r\n");
		m_log("link down\r\n");
		double distanceToFault;
		char cableStatus;
		toggle_gpio_output(WDI_PORT,WDI_PIN);
		getVCTReading(&distanceToFault,&cableStatus);
		switch(cableStatus)
		{
		case 't':Debug_Printf(PRINT_LEVEL_LOG, "phy ok distanceToFault:%lf\r\n",distanceToFault);
			m_log("phy ok distanceToFault:%lf\r\n",distanceToFault);
			break;
		case 'o':Debug_Printf(PRINT_LEVEL_LOG, "phy open distanceToFault:%lf\r\n",distanceToFault);
			m_log("phy open distanceToFault:%lf\r\n",distanceToFault);
			break;
		case 's':Debug_Printf(PRINT_LEVEL_LOG, "phy short distanceToFault:%lf\r\n",distanceToFault);
			m_log("phy short distanceToFault:%lf\r\n",distanceToFault);
			break;
		default:
			break;
		}
	}
}
