#include "global.h"
#include "scmup.h"
#include "mux_public.h"
#include "../midware/tt/scm.h"
#include "../midware/flash/flash.h"
#include "../interface/uart/uart_interface.h"
#include "../midware/exflash/exflash.h"
#include "../midware/pm/power.h"
#include "../interface/gpio/gpio_interface.h"
// #define XMODEM_SOH 0x01      // 数据包起始字符
 #define XMODEM_128_SOH 0x01      // 数据包起始字符
#define XMODEM_SOH 0x02      // 数据包起始字符
#define XMODEM_EOT 0x04      // 传输结束字符
#define XMODEM_ACK 0x06      // 应答字符
#define XMODEM_NAK 0x15      // 拒绝字符
#define XMODEM_CAN 0x18      // 取消字符
#define XMODEM_TIMEOUT 1000   // 超时时间，单位：毫秒
#define RECIVE_TIMEOUT 2000   // 超时时间，单位：毫秒
// #define PACKET_SIZE 1024     // 每个数据包的大小
#define PACKET_SIZE 1024     // 每个数据包的大小
 #define PACKET_128_SIZE 128     // 每个数据包的大小
#define SEQUENCE_MAX 0xFF    // 序号最大值
#define FILE_SIZE (204800U)  //升级的小包

#pragma pack(push, 1)  // 按 1 字节对齐
typedef struct {
    uint8_t soh;           // 包头
    uint8_t seq;           // 序号
    uint8_t seq_inv;       // 序号的反码
    uint8_t data[PACKET_128_SIZE]; // 数据
    uint16_t checksum;          // CRC校验码
} xmodem_128_packet_t;
#pragma pack(pop)       // 恢复默认对齐

#pragma pack(push, 1)  // 按 1 字节对齐
typedef struct {
    uint8_t soh;           // 包头
    uint8_t seq;           // 序号
    uint8_t seq_inv;       // 序号的反码
    uint8_t data[PACKET_SIZE]; // 数据
    uint16_t checksum;          // CRC校验码
} xmodem_packet_t;
#pragma pack(pop)       // 恢复默认对齐
// 全局变量
//__attribute__ ((section(".my_data1")))uint8_t g_filecache[PACKET_SIZE]; // 读取的文件数据缓存
unsigned int file_size = FILE_SIZE; // 文件大小，单位字节 10,352,708
unsigned int update_size = 0;
int total_sessions = 0;
int total_packets = 0;

extern ScmQueue scmdataqueuq;
extern uint8_t tmpdata[SCM_MAX_SIZE];
extern uint8_t tt_moudle_ota;
extern uint8_t bt_moudle_ota;

uint8_t scm_ota_start = 1;
uint8_t g_scm_up_error_cnt = 0;
uint8_t scm_ota_update_cnt = 0;
uint8_t g_scm_send_flag = 0;
SCM_UpgradeSt upgrade_status = TT_UP_IDLE;
uint32_t scm_flash_addr = SCM_FLASH_BASE;



/**
 * @brief 计算 XMODEM 校验和
 * @param data 指向数据的指针
 * @param length 数据的长度（字节数）
 * @return 计算得到的 8 位校验和
 */
uint16_t crc_table[256];

// CRC表初始化（多项式0x1021）
void init_crc_table() {
    for (int i = 0; i < 256; i++) {
        uint16_t crc = i << 8;
        for (int j = 0; j < 8; j++) {
            crc = (crc & 0x8000) ? (crc << 1) ^ 0x1021 : crc << 1;
        }
        crc_table[i] = crc;
    }
}
// 计算CRC值
uint16_t calculate_xmodem_checksum(const uint8_t *data, size_t len) {
    uint16_t crc = 0x0000;
    for (size_t i = 0; i < len; i++) {
        crc = (crc << 8) ^ crc_table[((crc >> 8) ^ data[i]) & 0xFF];
    }
    return crc;
}



const uint16_t CRC16Table[256]={ /* CRC 字节余式表 */
    0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50a5, 0x60c6, 0x70e7,
    0x8108, 0x9129, 0xa14a, 0xb16b, 0xc18c, 0xd1ad, 0xe1ce, 0xf1ef,
    0x1231, 0x0210, 0x3273, 0x2252, 0x52b5, 0x4294, 0x72f7, 0x62d6,
    0x9339, 0x8318, 0xb37b, 0xa35a, 0xd3bd, 0xc39c, 0xf3ff, 0xe3de,
    0x2462, 0x3443, 0x0420, 0x1401, 0x64e6, 0x74c7, 0x44a4, 0x5485,
    0xa56a, 0xb54b, 0x8528, 0x9509, 0xe5ee, 0xf5cf, 0xc5ac, 0xd58d,
    0x3653, 0x2672, 0x1611, 0x0630, 0x76d7, 0x66f6, 0x5695, 0x46b4,
    0xb75b, 0xa77a, 0x9719, 0x8738, 0xf7df, 0xe7fe, 0xd79d, 0xc7bc,
    0x48c4, 0x58e5, 0x6886, 0x78a7, 0x0840, 0x1861, 0x2802, 0x3823,
    0xc9cc, 0xd9ed, 0xe98e, 0xf9af, 0x8948, 0x9969, 0xa90a, 0xb92b,
    0x5af5, 0x4ad4, 0x7ab7, 0x6a96, 0x1a71, 0x0a50, 0x3a33, 0x2a12,
    0xdbfd, 0xcbdc, 0xfbbf, 0xeb9e, 0x9b79, 0x8b58, 0xbb3b, 0xab1a,
    0x6ca6, 0x7c87, 0x4ce4, 0x5cc5, 0x2c22, 0x3c03, 0x0c60, 0x1c41,
    0xedae, 0xfd8f, 0xcdec, 0xddcd, 0xad2a, 0xbd0b, 0x8d68, 0x9d49,
    0x7e97, 0x6eb6, 0x5ed5, 0x4ef4, 0x3e13, 0x2e32, 0x1e51, 0x0e70,
    0xff9f, 0xefbe, 0xdfdd, 0xcffc, 0xbf1b, 0xaf3a, 0x9f59, 0x8f78,
    0x9188, 0x81a9, 0xb1ca, 0xa1eb, 0xd10c, 0xc12d, 0xf14e, 0xe16f,
    0x1080, 0x00a1, 0x30c2, 0x20e3, 0x5004, 0x4025, 0x7046, 0x6067,
    0x83b9, 0x9398, 0xa3fb, 0xb3da, 0xc33d, 0xd31c, 0xe37f, 0xf35e,
    0x02b1, 0x1290, 0x22f3, 0x32d2, 0x4235, 0x5214, 0x6277, 0x7256,
    0xb5ea, 0xa5cb, 0x95a8, 0x8589, 0xf56e, 0xe54f, 0xd52c, 0xc50d,
    0x34e2, 0x24c3, 0x14a0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
    0xa7db, 0xb7fa, 0x8799, 0x97b8, 0xe75f, 0xf77e, 0xc71d, 0xd73c,
    0x26d3, 0x36f2, 0x0691, 0x16b0, 0x6657, 0x7676, 0x4615, 0x5634,
    0xd94c, 0xc96d, 0xf90e, 0xe92f, 0x99c8, 0x89e9, 0xb98a, 0xa9ab,
    0x5844, 0x4865, 0x7806, 0x6827, 0x18c0, 0x08e1, 0x3882, 0x28a3,
    0xcb7d, 0xdb5c, 0xeb3f, 0xfb1e, 0x8bf9, 0x9bd8, 0xabbb, 0xbb9a,
    0x4a75, 0x5a54, 0x6a37, 0x7a16, 0x0af1, 0x1ad0, 0x2ab3, 0x3a92,
    0xfd2e, 0xed0f, 0xdd6c, 0xcd4d, 0xbdaa, 0xad8b, 0x9de8, 0x8dc9,
    0x7c26, 0x6c07, 0x5c64, 0x4c45, 0x3ca2, 0x2c83, 0x1ce0, 0x0cc1,
    0xef1f, 0xff3e, 0xcf5d, 0xdf7c, 0xaf9b, 0xbfba, 0x8fd9, 0x9ff8,
    0x6e17, 0x7e36, 0x4e55, 0x5e74, 0x2e93, 0x3eb2, 0x0ed1, 0x1ef0
};

unsigned short cRc16_Table(unsigned char *pcrc, unsigned int count)
{
	unsigned short crc16 =0;
	unsigned char crcregister;

	for( ;count >0;count--)
	{
		crcregister=(unsigned int)crc16 >> 8;
		crc16 <<= 8;
		crc16 ^= CRC16Table[crcregister ^ *pcrc];
		pcrc++;
	}
	return(crc16);
}
void create_xmodem_packet(xmodem_packet_t *packet, uint8_t seq, uint8_t *data)
{
    packet->soh = XMODEM_SOH;
    packet->seq = seq;
    packet->seq_inv = ~seq;
    memcpy(packet->data, data, PACKET_SIZE);
    packet->checksum = calculate_xmodem_checksum(data, PACKET_SIZE);
}

uint8_t send_xmodem_packet(const xmodem_packet_t *packet)
{
    return SCM_UART_SEND((uint8_t *)packet, sizeof(xmodem_packet_t));
}
uint8_t send_xmodem_128_packet(const xmodem_128_packet_t *packet)
{
    return SCM_UART_SEND((uint8_t *)packet, sizeof(xmodem_128_packet_t));
}

#define UART_BASE_ADDR 0x40328000U
#define UART_STAT_REG (UART_BASE_ADDR + 0x14)
#define UART_CTRL_REG (UART_BASE_ADDR + 0x18)
#define UART_DATA_REG (UART_BASE_ADDR + 0x1C)
#define UART_WATER_REG (UART_BASE_ADDR + 0x2C)
#define UART_FIFO_REG (UART_BASE_ADDR + 0x28)
#define UART_MCR      (UART_BASE_ADDR + 0x40)
#define UART_TDRE_BIT (1 << 23)  // TDRE 位
#define UART_TE_BIT (1 << 19)    // TE 位

#define  LPUART_CTRL_TE_MASK  (1 << 19)
#define  LPUART_CTRL_RE_MASK  (1 << 18)

extern uint8_t scm_uart_user_buffer[1024];

void SCM_SetBaud_115200(void)
{
	//波特率改为和tt相同：
	uart_abortrcv_interface(SCM_UART);
	vTaskDelay(500);
	uart_set_baudrate_interface(SCM_UART, 115200);
    IP_LPUART_0->MODIR = (1 << 3) | (1 << 0);  //开流控
	vTaskDelay(500);
	uart_receive_interface(SCM_UART, scm_uart_user_buffer, 1024);
}

static inline void clean_TxBuffer_uart0(void)
{
    IP_LPUART_0->FIFO |= LPUART_FIFO_TXFLUSH_MASK;
}

void SCM_SetBaud_921600(void)
{
	// 设置新的波特率
    Debug_Printf(PRINT_LEVEL_LOG,"...set_baud...\r\n");

    #if 1
	vTaskDelay(500);
	Lpuart_Uart_Ip_AbortReceivingData(SCM_UART);    // 停止接收
    // 清空 FIFO 的数据
    *(volatile uint32_t *)(UART_FIFO_REG) |= (1 << 15);
    *(volatile uint32_t *)(UART_FIFO_REG) |= (1 << 14);
    vTaskDelay(100);
	Lpuart_Uart_Ip_SetBaudRate(SCM_UART, 921600, 80000000);    // 设置新的波特率
    *(volatile uint32_t *)UART_DATA_REG = 0x00;;
	vTaskDelay(100);
	Lpuart_Uart_Ip_AsyncReceive(SCM_UART, scm_uart_user_buffer, 1024);// 恢复接收
    IP_LPUART_0->MODIR = (1 << 3) | (1 << 0);  //开流控
    *(volatile uint32_t *)(UART_CTRL_REG) |= LPUART_CTRL_TE_MASK; // 使能发送
    *(volatile uint32_t *)(UART_CTRL_REG) |= LPUART_CTRL_RE_MASK;
    #else
    vTaskDelay(500);
	uart_set_baudrate_interface(SCM_UART, 921600);
	vTaskDelay(500);
	uart_receive_interface(SCM_UART, scm_uart_user_buffer, 1024);
	vTaskDelay(500);

    #endif
}
extern void HuaLi_power_off();
void scmup_rst()
{
    //波特率改为和tt相同：
    uart_abortrcv_interface(SCM_UART);
    vTaskDelay(500);
    uart_set_baudrate_interface(SCM_UART, 115200);
    vTaskDelay(500);
    uart_receive_interface(SCM_UART, scm_uart_user_buffer, 1024);

//    ClearQueue(SCMCmdQueue);


	Debug_Printf(PRINT_LEVEL_LOG,"\n*****do ttup power_off...\r\n");
	IntCtrl_Ip_DisableIrq(LPUART0_IRQn);
	//        IntCtrl_Ip_EnableIrq(LPUART0_IRQn);
	HuaLi_power_off();//下电
	vTaskDelay(1000UL);
	Debug_Printf(PRINT_LEVEL_LOG,"\n*****do ttup power_on...\r\n");
    // ClearQueue(SCMCmdQueue);
	TT_init();//上电
    IntCtrl_Ip_EnableIrq(LPUART0_IRQn);
	vTaskDelay(1500UL);

    Debug_Printf(PRINT_LEVEL_LOG,"\n****tt do ttup ok..\r\n");
}

int scm_filter(uint8_t *data)
{
	int len = scmdataqueuq.count;
	int data_len = 0;
	for(int i = 0; i < len; i++)
	{
	  tmpdata[i] = scm_dequeue(&scmdataqueuq);
	  if(tmpdata[i] == '\n')
	  {
		  data_len = i;
		  if(data_len < 1023)
		  {
			  tmpdata[data_len+1] = 0;
		  }
		  else
		  {
			  tmpdata[1023] = 0;
		  }
		  break;
	  }
	}
	if(data_len < 2)
	{
		if((tmpdata[0] == '\r') || (tmpdata[0] == '\n'))
		{
			return 0;
		}
	}
	return 1;
}
int scm_up_rec(uint8_t *data, uint32_t timeout)
{
	int len = scmdataqueuq.count;
	if(len == 0)
	{
		int cnt = 0;
		while(len == 0)
		{
			vTaskDelay(1);
			int len = scmdataqueuq.count;
			cnt++;
			if(cnt > timeout)
			{
				return 0;
			}
		}
	}
	else
	{
		while(1)
		{
			if(scm_filter(data))
			{
				return 1;
			}
			else
			{
				len = scmdataqueuq.count;
				if(0 == len)
				{
					return 0;
				}
			}
		}
	}

	return 1;
}
void tt_up_status(SCM_UpgradeSt status, int* error_cnt)
{
	/*switch(upgrade_status)
		{
		case TT_UP_INIT:
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: switch TT_UP_INIT.\r\n");
			break;
		case TT_UP_RST:
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: switch TT_UP_RST.\r\n");
			break;
		case TT_UP_UPDATE:
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: switch TT_UP_UPDATE.\r\n");
			break;
		case TT_UP_READY:
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: switch TT_UP_READY.\r\n");
			break;
		case TT_UP_BAUD:
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: switch TT_UP_BAUD.\r\n");
			break;
		case TT_UP_LOADX:
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: switch TT_UP_LOADX.\r\n");
			break;
		case TT_UP_XMODEM_C:
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: switch TT_UP_XMODEM_C.\r\n");
			break;
		case TT_UP_XMODEM:
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: switch TT_UP_XMODEM .\r\n");
			break;
		case TT_UP_INITCRC:
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: switch TT_UP_INITCRC.\r\n");
			break;
		default:
			break;
		}*/
	upgrade_status = status;
	*error_cnt = 0;
}
extern bool tt_reset_flag;
extern void stop_tt_timer();
void tt_clear_queue()
{
	vTaskDelay(500);
	int len = scmdataqueuq.count;
	while(len > 0)
	{
		if(scm_up_rec(tmpdata,1000))
		{
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP clear queue: %s \r\n",tmpdata);
		}
		len = scmdataqueuq.count;
	}
}
void tt_up_rst(int* error_cnt)
{
	Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: stop  timer.\r\n");
	m_log("--->SCMUP: stop  timer.\r\n");
	stop_tt_timer();
//	if(scm_ota_start)
//	{
//		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: update over reset TT\r\n");
//		tt_reset_flag == true;
//		tt_up_status(TT_UP_IDLE, error_cnt);
//	}
//	else
//	{
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: reset scmup modem.\r\n");
		m_log("--->SCMUP: reset scmup modem.\r\n");
		scm_initQueue(&scmdataqueuq);
		scmup_rst();
		tt_up_status(TT_UP_INIT, error_cnt);
//		SCM_SetBaud_921600();
//	}


		if(g_scm_up_error_cnt > 5)
		{
			g_scm_up_error_cnt = 0;
			tt_up_status(TT_UP_FAILED, error_cnt);
		}
		else
		{
			g_scm_up_error_cnt++;
		}
}
void tt_up_init(int* error_cnt)
{
//	SCM_UART_SEND("AT\r\n", sizeof("AT\r\n"));
	if(scm_up_rec(tmpdata,1000))
	{
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP cmd: %s \r\n",tmpdata);
		m_log("--->SCMUP cmd: %s \r\n",tmpdata);
		if(strstr(tmpdata, "application") != NULL || strstr(tmpdata, "0x8000C000") != NULL)
		{
//			scm_initQueue(&scmdataqueuq);
			tt_up_status(TT_UP_UPDATE, error_cnt);
			SCM_UART_SEND("AT+UPDATE\r\n", strlen("AT+UPDATE\r\n"));
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP Send: AT+UPDATE \r\n");
			m_log("--->SCMUP Send: AT+UPDATE \r\n");
		}
		if(strncmp(tmpdata, "OK", 2) == 0)
		{
			scm_initQueue(&scmdataqueuq);
			tt_up_status(TT_UP_UPDATE, error_cnt);
			SCM_UART_SEND("AT+UPDATE\r\n", strlen("AT+UPDATE\r\n"));
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP Send: AT+UPDATE \r\n");
			m_log("--->SCMUP Send: AT+UPDATE \r\n");
//			SCM_SetBaud_115200();
		}
		if((strncmp(tmpdata, "ready", 5) == 0) || (strncmp(tmpdata, "Unknown command", 15) == 0))
		{
			tt_clear_queue();
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP ready\r\n");
			m_log("--->SCMUP ready\r\n");
			tt_up_status(TT_UP_BAUD, error_cnt);
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP set baud\r\n");
			m_log("--->SCMUP set baud\r\n");
			Debug_Printf(PRINT_LEVEL_LOG, "%d,%d\r\n",strlen("setbaud 921600\r\n"),strlen("setbaud 921600\r\n"));
			SCM_UART_SEND("setbaud 921600\r\n", strlen("setbaud 921600\r\n"));
			SCM_SetBaud_921600();
		}
	}
	else
	{
		(*error_cnt)++;
		SCM_UART_SEND("AT\r\n", strlen("AT\r\n"));
		if(*error_cnt > 3)
		{
			tt_up_status(TT_UP_RST, error_cnt);
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP init failed try reset TT\r\n");
			m_log("--->SCMUP init failed try reset TT\r\n");
		}
	}
}
void tt_up_update(int* error_cnt)
{
	if(scm_up_rec(tmpdata,1000))
	{
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP cmd: %s \r\n",tmpdata);
		m_log("--->SCMUP cmd: %s \r\n",tmpdata);
		if(strncmp(tmpdata, "OK", 2) == 0)
		{
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP ok\r\n");
			m_log("--->SCMUP ok\r\n");
			tt_up_status(TT_UP_READY, error_cnt);
		}
		if(strncmp(tmpdata, "ready", 5) == 0)
		{
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP ready\r\n");
			m_log("--->SCMUP ready\r\n");
			tt_up_status(TT_UP_BAUD, error_cnt);
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP set baud\r\n");
			m_log("--->SCMUP set baud\r\n");
			SCM_UART_SEND("setbaud 921600\r\n", strlen("setbaud 921600\r\n"));
			SCM_SetBaud_921600();
		}
	}
	else
	{
		(*error_cnt)++;
		SCM_UART_SEND("AT+UPDATE\r\n", strlen("AT+UPDATE\r\n"));
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP Send: AT+UPDATE again\r\n");
		m_log("--->SCMUP Send: AT+UPDATE again\r\n");
		if(*error_cnt > 3)
		{
			tt_up_status(TT_UP_RST, error_cnt);
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP update failed try reset TT\r\n");
			m_log("--->SCMUP update failed try reset TT\r\n");
		}
//		if(*error_cnt > 6)
//		{
//			tt_up_status(TT_UP_RST, error_cnt);
//			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP update failed try reset TT\r\n");
//		}
	}
}
void tt_up_ready(int* error_cnt)
{
	if(scm_up_rec(tmpdata,5000))
	{
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP cmd: %s \r\n",tmpdata);
		m_log("--->SCMUP cmd: %s \r\n",tmpdata);
		if(strncmp(tmpdata, "ready", 5) == 0)
		{
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP ready\r\n");
			m_log("--->SCMUP ready\r\n");
			tt_up_status(TT_UP_BAUD, error_cnt);
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP set baud\r\n");
			m_log("--->SCMUP set baud\r\n");
			SCM_UART_SEND("setbaud 921600\r\n", strlen("setbaud 921600\r\n"));
			SCM_SetBaud_921600();
		}
	}
	else
	{
		(*error_cnt)++;
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP recive loadx timeout :%d\r\n",*error_cnt);
		if(*error_cnt > 3)
		{
			tt_up_status(TT_UP_RST, error_cnt);
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP update failed try reset TT\r\n");
			m_log("--->SCMUP update failed try reset TT\r\n");
		}
	}
}
void tt_up_baud(int* error_cnt)
{

	if(scm_up_rec(tmpdata,5000))
	{
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP cmd: %s \r\n",tmpdata);
		m_log("--->SCMUP cmd: %s \r\n",tmpdata);
		if(strncmp(tmpdata, "baud ok", 7) == 0)
		{
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP uart baud set ok\r\n");
			m_log("--->SCMUP uart baud set ok\r\n");
			tt_up_status(TT_UP_INITCRC, error_cnt);
		}
	}
	else
	{
		(*error_cnt)++;
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP wait baud timeout :%d\r\n",*error_cnt);
		if(*error_cnt > 10)
		{
			tt_up_status(TT_UP_RST, error_cnt);
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP update failed try reset TT\r\n");
			m_log("--->SCMUP update failed try reset TT\r\n");
		}
	}
}
void tt_up_initcrc(int* error_cnt)
{
	Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP init crc table\r\n");
	m_log("--->SCMUP init crc table\r\n");
	init_crc_table();
	tt_up_status(TT_UP_LOADX, error_cnt);
}
void tt_up_loadx(int* error_cnt)
{
	tt_clear_queue();
	Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP request loadx\r\n");
	m_log("--->SCMUP request loadx\r\n");
	if(SCM_UART_SEND("loadx\r\n", strlen("loadx\r\n")))
	{
		tt_up_status(TT_UP_XMODEM_C, error_cnt);
	}
	else
	{
		(*error_cnt)++;
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP request loadx failed :%d\r\n",*error_cnt);
		m_log("--->SCMUP request loadx failed :%d\r\n",*error_cnt);
		if(*error_cnt > 10)
		{
			tt_up_status(TT_UP_RST, error_cnt);
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP update failed try reset TT\r\n");
			m_log("--->SCMUP update failed try reset TT\r\n");
		}
	}
}
void tt_up_xmodem_c(int* error_cnt)
{
	if(scm_up_rec(tmpdata,1000))
	{
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP cmd: %s \r\n",tmpdata);
		if(tmpdata[0] == 'C')
		{
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP tarnsfer\r\n");
			m_log("--->SCMUP tarnsfer\r\n");
			if(0 == scm_ota_update_cnt)
			{
				scm_flash_addr = SCM_FLASH_BASE;
			}
			else
			{
				if(update_size >= FILE_SIZE)
				{
					file_size = update_size - FILE_SIZE;
				}
				else
				{
					file_size = 0;
				}
				scm_flash_addr = SCM_FLASH_BASE + FILE_SIZE;
			}

			if(g_scm_send_flag == 0)
			{
			    const int packets_per_session = 255; // 每个会话的包数
			    total_packets = (file_size + PACKET_SIZE - 1) / PACKET_SIZE;//8063
			    total_sessions = (total_packets + packets_per_session - 1) / packets_per_session;//32
			    m_printf("total_packets:%u, total_sessions:%u\r\n", total_packets, total_sessions);
			    m_log("total_packets:%u, total_sessions:%u\r\n", total_packets, total_sessions);
			    Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP xmodem\r\n");
				m_log("--->SCMUP xmodem\r\n");
			tt_up_status(TT_UP_XMODEM, error_cnt);
			}
			else
			{
				const int packets_per_session = 255; // 每个会话的包数
				total_packets = (file_size + PACKET_128_SIZE - 1) / PACKET_128_SIZE;//8063
				total_sessions = (total_packets + packets_per_session - 1) / packets_per_session;//32
				m_printf("total_packets:%u, total_sessions:%u\r\n", total_packets, total_sessions);
				m_log("total_packets:%u, total_sessions:%u\r\n", total_packets, total_sessions);
				Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP xmodem128\r\n");
				m_log("--->SCMUP xmodem128\r\n");
				tt_up_status(TT_UP_XMODEM_128, error_cnt);
			}
		}
//		else
//		{
//			(*error_cnt)++;
//			if(*error_cnt > 5)
//			{
//				tt_up_status(TT_UP_LOADX, error_cnt);
//			}
//		}
	}
	else
	{
		(*error_cnt)++;
		if(*error_cnt > 20)
		{
			tt_up_status(TT_UP_LOADX, error_cnt);
		}
	}
}
void tt_up_xmodem(int* error_cnt)
{
	uint32_t tick = xTaskGetTickCount();
	uint8_t send_failed_cnt = 0;
	uint8_t sequence = 1;         // 数据包序号
	unsigned int bytes_sent = 0; // 已发送的字节数
	const int packets_per_session = 255; // 每个会话的包数
	int session_count = 0;   // 会话计数器
	xmodem_packet_t *packet = pvPortMalloc(sizeof(xmodem_packet_t));
	uint8_t *g_filecache  = pvPortMalloc(PACKET_SIZE);

//	if(scm_up_rec(tmpdata,XMODEM_TIMEOUT))
	{
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP tarnsfer start xmodem\r\n");
		m_log("--->SCMUP tarnsfer start xmodem\r\n");
		clean_TxBuffer_uart0();

		// m_printf(" bytes_sent:%u,file_size:%u\r\n",bytes_sent,file_size);
		//开始发送数据包
		while (bytes_sent < file_size)
		{
			int session = 0;
			for (int session = 0; session < total_sessions; session++)
			{
				int packets_in_current_session = packets_per_session;//255
				if (session == total_sessions - 1)
				{
					packets_in_current_session = total_packets - session * packets_per_session; //8064 - 7936
				}

				// 1. 检查当前会话是否完成
				// m_printf("current_session:%u\r\n",packets_in_current_session);
				// 2. 发送当前会话的包
				for (uint32_t i = 0; i < packets_in_current_session; i++)
				{
					uint32_t current_packet_size = PACKET_SIZE;
					// 1. 读取 1024 字节数据
					memset(g_filecache,0,PACKET_SIZE);
					if ((file_size - bytes_sent) < PACKET_SIZE) {
						current_packet_size = file_size - bytes_sent; // 剩余数据不足 1024 字节
						m_printf(" current_packet_size:%u\r\n",current_packet_size);
						m_log(" current_packet_size:%u\r\n",current_packet_size);
					}
					int ret_sh = 0;
					ret_sh = read_workflash(g_filecache, scm_flash_addr + (PACKET_SIZE * (sequence + session_count*255) - PACKET_SIZE), PACKET_SIZE);
					if(ret_sh != 0)
					{
						m_printf(" ret_sh:%d \r\n",ret_sh);
						m_log(" ret_sh:%d \r\n",ret_sh);
					}
					// 填充数据包以满足 1024 字节
					if (current_packet_size < PACKET_SIZE) {
						memset(g_filecache + current_packet_size, 0x1A, PACKET_SIZE - current_packet_size); // 填充控制字符 0x1A
					}
					// 2. 创建 XMODEM 数据包

					memset(packet,0,sizeof(xmodem_packet_t));
					packet->soh = XMODEM_SOH;
					packet->seq = sequence;
					packet->seq_inv = ~sequence; // 序号的反码

					memcpy(packet->data, g_filecache, PACKET_SIZE); // 填充数据

//					if (current_packet_size < PACKET_SIZE || i < 10){
//						m_printf("packet.data: \r\n");
//						for(int g = 0; g < 1024; g++) {
//							m_printf("%02X ", packet.data[g]);
//							// 每32个字节换行（31因为从0开始计数）
//							if((g + 1) % 32 == 0) {
//								m_printf("\r\n");
//							}
//						}
//						m_printf("\r\n");
//					}
	#if 1
					packet->checksum = cRc16_Table(packet->data, PACKET_SIZE); // 计算校验和
					uint8_t low_byte = (packet->checksum >> 8) & 0xFF;  // 0xE2
					uint8_t high_byte = packet->checksum & 0xFF;          // 0x51
					packet->checksum = ( high_byte << 8) | low_byte;
					// m_printf("Checksum (Hex): %hx\r\n",packet.checksum);
					// 3. 发送数据包
					// m_printf("soh:%u,seq:%u,seq_inv:%u\r\n",packet.soh,packet.seq,packet.seq_inv);
					if(send_xmodem_packet(packet))
					{

					}
					else
					{
						send_failed_cnt++;
						Debug_Printf(PRINT_LEVEL_LOG,"--->SCMUP send failed:%d\r\n",send_failed_cnt);
					}
					if(send_failed_cnt > 100)
					{
						Debug_Printf(PRINT_LEVEL_LOG,"--->SCMUP send update packet failed\r\n");
						Debug_Printf(PRINT_LEVEL_LOG,"--->SCMUP try 128 size\r\n");
						m_log("--->SCMUP send update packet failed\r\n");
						m_log("--->SCMUP try 128 size\r\n");
						g_scm_send_flag = 1;
						tt_up_status(TT_UP_RST, error_cnt);
						vPortFree(packet);
						vPortFree(g_filecache);
						return ;
					}
					if((xTaskGetTickCount() - tick) > (10*60*1000))
					{
						Debug_Printf(PRINT_LEVEL_LOG,"--->SCMUP update timeout\r\n");
						m_log("--->SCMUP update timeout\r\n");
						tt_up_status(TT_UP_RST, error_cnt);
						vPortFree(packet);
						vPortFree(g_filecache);
						return ;
						return ;
					}
					// 4. 等待接收方的应答
	//                memset(response,0,SCM_BUFFER_LEN);
	//                UBaseType_t Receive = xQueueReceive(SCMCmdQueue,&response,pdMS_TO_TICKS(XMODEM_TIMEOUT));
					scm_up_rec(tmpdata,XMODEM_TIMEOUT);
					// Debug_Printf(PRINT_LEVEL_LOG,"response:\r\n");
					// for(int j = 0;j<16;j++)
					// {
					//     Debug_Printf(PRINT_LEVEL_LOG,"%02X,",response[i]);
					// }
					// Debug_Printf(PRINT_LEVEL_LOG,"\r\n");
					#define MAX_RETRIES 50
					uint8_t retries = 0;

					if (tmpdata[0] == 0x43){
						while (retries < MAX_RETRIES) {
	//                        memset(response, 0, SCM_BUFFER_LEN);
							scm_up_rec(tmpdata,XMODEM_TIMEOUT);
							// m_printf("\r\n --->response[0]:%02X,retries:%d\r\n", response[0],retries);
							if (tmpdata[0] != 0x43) {
								break;  // 如果 response[0] 不等于 0x43，则跳出循环
							}
							retries++;
						}
					}
					// m_printf("--->response[0]:%02X\r\n",response[0]);
					if (tmpdata[0] == XMODEM_ACK)
					{
						// 应答正确，更新状态
						bytes_sent += PACKET_SIZE;
						// SCM_FLASH_BASE += PACKET_SIZE;
						sequence = (sequence % SEQUENCE_MAX) + 1; // 序号递增
						// m_printf("sequence:%d\r\n",sequence);
//						m_printf(" bytes_sent:%u\r\n",bytes_sent);

					} else if (tmpdata[0] == XMODEM_NAK)
					{
						// i--;
						// 应答错误或超时，重新发送当前包
						Debug_Printf(PRINT_LEVEL_LOG, "response1 error\r\n");
						m_log("response1 error\r\n");
						vTaskDelay(pdMS_TO_TICKS(100));
						continue;
					} else if (tmpdata[0] == XMODEM_CAN)
					{
						// 接收方取消传输，终止任务
						Debug_Printf(PRINT_LEVEL_LOG, "Cancel transf\r\n");
						m_log("Cancel transf\r\n");
						break;
					} else {
						Debug_Printf(PRINT_LEVEL_LOG, "-->SCM response:%s\r\n",tmpdata);
						// 无效应答，重发当前包
						// i--;
//						rx_c_flag =1 ;
					}
	#endif
				}
//				ClearQueue(SCMCmdQueue);
				// 5. 更新会话计数器
				session_count++;
				int percentage = ((session_count - 1) * 100 ) / total_sessions;  // 四舍五入
				m_printf("  %2d Uploading... : %d%%\r\n", session_count, percentage);
				m_log("  %2d Uploading... : %d%%\r\n", session_count, percentage);
				sequence = 1; // 重置序号
				// 6. 任务延时 100 ms
				// vTaskDelay(pdMS_TO_TICKS(200));
			}
		}
		Debug_Printf(PRINT_LEVEL_LOG, "--->: XMODEM_EOT\r\n");
		m_log("--->: XMODEM_EOT\r\n");
		// 3. 发送会话结束信号 EOT
		uint8_t EOT = 0x04;
		SCM_UART_SEND(&EOT, 1);
		// 4. 等待接收方确认会话结束
		// uint8_t response2 = receive_xmodem_response();
	//	memset(response,0,SCM_BUFFER_LEN);
		scm_up_rec(tmpdata,XMODEM_TIMEOUT);
		#define MAX_ATTEMPTS 50  // 定义最大尝试次数
		int attempts = 0;  // 初始化尝试次数
		while (attempts < MAX_ATTEMPTS && tmpdata[0] != XMODEM_ACK) {
			SCM_UART_SEND(&EOT, 1);
			Debug_Printf(PRINT_LEVEL_LOG, "--->: XMODEM_EOT 111\r\n");
			m_log("--->: XMODEM_EOT 111\r\n");
			scm_up_rec(tmpdata,XMODEM_TIMEOUT);
		}
		session_count = 0;
//		rx_c_flag = 0;
	}
//	else
//	{
//		(*error_cnt)++;
//	}
	vPortFree(packet);
	vPortFree(g_filecache);

	tt_up_status(TT_UP_CHECK_STATUS, error_cnt);
}
void tt_up_xmodem_128(int* error_cnt)
{
	uint32_t tick = xTaskGetTickCount();
	uint8_t send_failed_cnt = 0;
	uint8_t sequence = 1;         // 数据包序号
	unsigned int bytes_sent = 0; // 已发送的字节数
	const int packets_per_session = 255; // 每个会话的包数
	int session_count = 0;   // 会话计数器
	xmodem_128_packet_t *packet = pvPortMalloc(sizeof(xmodem_128_packet_t));

	uint8_t *g_filecache  = pvPortMalloc(PACKET_128_SIZE);


//	if(scm_up_rec(tmpdata,XMODEM_TIMEOUT))
	{
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP tarnsfer start xmodem\r\n");
		m_log("--->SCMUP tarnsfer start xmodem\r\n");
		clean_TxBuffer_uart0();

		// m_printf(" bytes_sent:%u,file_size:%u\r\n",bytes_sent,file_size);
		//开始发送数据包
		while (bytes_sent < file_size)
		{
			int session = 0;
			for (int session = 0; session < total_sessions; session++)
			{
				int packets_in_current_session = packets_per_session;//255
				if (session == total_sessions - 1)
				{
					packets_in_current_session = total_packets - session * packets_per_session; //8064 - 7936
				}

				// 1. 检查当前会话是否完成
				// m_printf("current_session:%u\r\n",packets_in_current_session);
				// 2. 发送当前会话的包
				for (uint32_t i = 0; i < packets_in_current_session; i++)
				{
					uint32_t current_packet_size = PACKET_128_SIZE;
					// 1. 读取 1024 字节数据
					memset(g_filecache,0,PACKET_128_SIZE);
					if ((file_size - bytes_sent) < PACKET_128_SIZE) {
						current_packet_size = file_size - bytes_sent; // 剩余数据不足 1024 字节
						m_printf(" current_packet_size:%u\r\n",current_packet_size);
						m_log(" current_packet_size:%u\r\n",current_packet_size);
					}
					int ret_sh = 0;
					ret_sh = read_workflash(g_filecache, scm_flash_addr + (PACKET_128_SIZE * (sequence + session_count*255) - PACKET_128_SIZE), PACKET_128_SIZE);
					if(ret_sh != 0)
					{
						m_printf(" ret_sh:%d \r\n",ret_sh);
						m_log(" ret_sh:%d \r\n",ret_sh);
					}
					// 填充数据包以满足 1024 字节
					if (current_packet_size < PACKET_128_SIZE) {
						memset(g_filecache + current_packet_size, 0x1A, PACKET_128_SIZE - current_packet_size); // 填充控制字符 0x1A
					}
					// 2. 创建 XMODEM 数据包

					memset(packet,0,sizeof(xmodem_128_packet_t));
					packet->soh = XMODEM_128_SOH;
					packet->seq = sequence;
					packet->seq_inv = ~sequence; // 序号的反码

					memcpy(packet->data, g_filecache, PACKET_128_SIZE); // 填充数据

//					if (current_packet_size < PACKET_128_SIZE || i < 10){
//						m_printf("packet.data: \r\n");
//						for(int g = 0; g < 1024; g++) {
//							m_printf("%02X ", packet.data[g]);
//							// 每32个字节换行（31因为从0开始计数）
//							if((g + 1) % 32 == 0) {
//								m_printf("\r\n");
//							}
//						}
//						m_printf("\r\n");
//					}
	#if 1
					packet->checksum = cRc16_Table(packet->data, PACKET_128_SIZE); // 计算校验和
					uint8_t low_byte = (packet->checksum >> 8) & 0xFF;  // 0xE2
					uint8_t high_byte = packet->checksum & 0xFF;          // 0x51
					packet->checksum = ( high_byte << 8) | low_byte;
					// m_printf("Checksum (Hex): %hx\r\n",packet.checksum);
					// 3. 发送数据包
					// m_printf("soh:%u,seq:%u,seq_inv:%u\r\n",packet.soh,packet.seq,packet.seq_inv);
					if(send_xmodem_128_packet(packet))
					{

					}
					else
					{
						send_failed_cnt++;
						Debug_Printf(PRINT_LEVEL_LOG,"--->SCMUP send failed:%d\r\n",send_failed_cnt);
					}
					if(send_failed_cnt > 10)
					{
						Debug_Printf(PRINT_LEVEL_LOG,"--->SCMUP send update packet failed\r\n");
						Debug_Printf(PRINT_LEVEL_LOG,"--->SCMUP try 1024 size\r\n");
						m_log("--->SCMUP send update packet failed\r\n");
						m_log("--->SCMUP try 1024 size\r\n");
						g_scm_send_flag = 0;
						tt_up_status(TT_UP_RST, error_cnt);
						vPortFree(packet);
						vPortFree(g_filecache);
						return ;
					}
					if((xTaskGetTickCount() - tick) > (10*60*1000))
					{
						Debug_Printf(PRINT_LEVEL_LOG,"--->SCMUP update timeout\r\n");
						m_log("--->SCMUP update timeout\r\n");
						tt_up_status(TT_UP_RST, error_cnt);
						vPortFree(packet);
						vPortFree(g_filecache);
						return ;
					}
					// 4. 等待接收方的应答
	//                memset(response,0,SCM_BUFFER_LEN);
	//                UBaseType_t Receive = xQueueReceive(SCMCmdQueue,&response,pdMS_TO_TICKS(XMODEM_TIMEOUT));
					scm_up_rec(tmpdata,XMODEM_TIMEOUT);
					// Debug_Printf(PRINT_LEVEL_LOG,"response:\r\n");
					// for(int j = 0;j<16;j++)
					// {
					//     Debug_Printf(PRINT_LEVEL_LOG,"%02X,",response[i]);
					// }
					// Debug_Printf(PRINT_LEVEL_LOG,"\r\n");
					#define MAX_RETRIES 50
					uint8_t retries = 0;

					if (tmpdata[0] == 0x43){
						while (retries < MAX_RETRIES) {
	//                        memset(response, 0, SCM_BUFFER_LEN);
							scm_up_rec(tmpdata,XMODEM_TIMEOUT);
							// m_printf("\r\n --->response[0]:%02X,retries:%d\r\n", response[0],retries);
							if (tmpdata[0] != 0x43) {
								break;  // 如果 response[0] 不等于 0x43，则跳出循环
							}
							retries++;
						}
					}
					// m_printf("--->response[0]:%02X\r\n",response[0]);
					if (tmpdata[0] == XMODEM_ACK)
					{
						// 应答正确，更新状态
						bytes_sent += PACKET_128_SIZE;
						// SCM_FLASH_BASE += PACKET_128_SIZE;
						sequence = (sequence % SEQUENCE_MAX) + 1; // 序号递增
						// m_printf("sequence:%d\r\n",sequence);
//						m_printf(" bytes_sent:%u\r\n",bytes_sent);

					} else if (tmpdata[0] == XMODEM_NAK)
					{
						// i--;
						// 应答错误或超时，重新发送当前包
						Debug_Printf(PRINT_LEVEL_LOG, "response1 error\r\n");
						m_log("response1 error\r\n");
						vTaskDelay(pdMS_TO_TICKS(100));
						continue;
					} else if (tmpdata[0] == XMODEM_CAN)
					{
						// 接收方取消传输，终止任务
						Debug_Printf(PRINT_LEVEL_LOG, "Cancel transf\r\n");
						m_log("Cancel transf\r\n");
						break;
					} else {
						Debug_Printf(PRINT_LEVEL_LOG, "-->SCM response:%s\r\n",tmpdata);
						// 无效应答，重发当前包
						// i--;
//						rx_c_flag =1 ;
					}
	#endif
				}
//				ClearQueue(SCMCmdQueue);
				// 5. 更新会话计数器
				session_count++;
				int percentage = ((session_count - 1) * 100 ) / total_sessions;  // 四舍五入
				m_printf("  %2d Uploading... : %d%%\r\n", session_count, percentage);
				m_log("  %2d Uploading... : %d%%\r\n", session_count, percentage);
				sequence = 1; // 重置序号
				// 6. 任务延时 100 ms
				// vTaskDelay(pdMS_TO_TICKS(200));
			}
		}
		Debug_Printf(PRINT_LEVEL_LOG, "--->: XMODEM_EOT\r\n");
		m_log("--->: XMODEM_EOT\r\n");
		// 3. 发送会话结束信号 EOT
		uint8_t EOT = 0x04;
		SCM_UART_SEND(&EOT, 1);
		// 4. 等待接收方确认会话结束
		// uint8_t response2 = receive_xmodem_response();
	//	memset(response,0,SCM_BUFFER_LEN);
		scm_up_rec(tmpdata,XMODEM_TIMEOUT);
		#define MAX_ATTEMPTS 50  // 定义最大尝试次数
		int attempts = 0;  // 初始化尝试次数
		while (attempts < MAX_ATTEMPTS && tmpdata[0] != XMODEM_ACK) {
			SCM_UART_SEND(&EOT, 1);
			Debug_Printf(PRINT_LEVEL_LOG, "--->: XMODEM_EOT 111\r\n");
			m_log("--->: XMODEM_EOT 111\r\n");
			scm_up_rec(tmpdata,XMODEM_TIMEOUT);
		}
		session_count = 0;
//		rx_c_flag = 0;
	}
//	else
//	{
//		(*error_cnt)++;
//	}
	vPortFree(packet);
	vPortFree(g_filecache);

	tt_up_status(TT_UP_CHECK_STATUS, error_cnt);
}
void tt_up_check_status(int* error_cnt)
{
	toggle_gpio_output(WDI_PORT,WDI_PIN);
	if(scm_up_rec(tmpdata,XMODEM_TIMEOUT))
	{
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP cmd: %s \r\n",tmpdata);
		m_log("--->SCMUP cmd: %s \r\n",tmpdata);
		if(strncmp(tmpdata, "done", 4) == 0)
		{
			tt_up_status(TT_UP_OK, error_cnt);
		}
		else if(strncmp(tmpdata, "f", 1) == 0)
		{
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: File upload failed.\r\n");
			m_log("--->SCMUP: File upload failed.\r\n");
			tt_up_status(TT_UP_FAILED, error_cnt);
		}
		else
		{
			Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: unknown message\r\n");
			m_log("--->SCMUP: unknown message\r\n");
			(*error_cnt)++;
		}
	}
	else
	{
		(*error_cnt)++;
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: updatetimeout:%d\r\n",*error_cnt);
	}
	if(*error_cnt > 150)
	{
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: upload failed. Type:2\r\n");
		m_log("--->SCMUP: upload failed. Type:2\r\n");
		tt_up_status(TT_UP_FAILED, error_cnt);
	}
}
void tt_up_failed(int* error_cnt)
{
	scm_ota_start = 1; //退出本次升级
	tt_moudle_ota = 0;
	if(PamBuffer.ScmValid == 0x0B)
	{
		PamBuffer.ScmValid = 0x00;  //升级两次次失败
	}
	else
	{
		PamBuffer.ScmValid = 0x0A;  //升级一次失败
	}
	write_param();
	m_log("--->SCMUP: update failed reset TT\r\n");
	Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: update failed reset TT\r\n");
	tt_reset_flag = true;
}
void tt_up_ok(int* error_cnt)
{
	if(0 == scm_ota_update_cnt)
	{
		scmup_start();
		scm_ota_update_cnt = 1;
		Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: successful ready update next\r\n");
	}
	else
	{
	scm_ota_start = 1; //退出本次升级
	tt_moudle_ota = 0;
	//发送文件结束后，AP收到done表示升级成功，AP重启BP
	PamBuffer.ScmValid = 0x03;
	write_param();
	m_log("--->SCMUP: File upload successful.\r\n");
	Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: File upload successful.\r\n");
	Debug_Printf(PRINT_LEVEL_LOG, "--->SCMUP: update over reset TT\r\n");
	tt_reset_flag = true;
	}
}
void scm_up(SCM_UpgradeSt upgrade_status, int* error_cnt)
{
	switch(upgrade_status)
	{
	case TT_UP_INIT:
		tt_up_init(error_cnt);
		break;
	case TT_UP_RST:
		tt_up_rst(error_cnt);
		break;
	case TT_UP_UPDATE:
		tt_up_update(error_cnt);
		break;
	case TT_UP_READY:
		tt_up_ready(error_cnt);
		break;
	case TT_UP_BAUD:
		tt_up_baud(error_cnt);
		break;
	case TT_UP_LOADX:
		tt_up_loadx(error_cnt);
		break;
	case TT_UP_XMODEM_C:
		tt_up_xmodem_c(error_cnt);
		break;
	case TT_UP_XMODEM_128:
		tt_up_xmodem_128(error_cnt);
		break;
	case TT_UP_XMODEM:
		tt_up_xmodem(error_cnt);
		break;
	case TT_UP_CHECK_STATUS:
		tt_up_check_status(error_cnt);
		break;
	case TT_UP_INITCRC:
		tt_up_initcrc(error_cnt);
		break;
	case TT_UP_FAILED:
		tt_up_failed(error_cnt);
		break;
	case TT_UP_OK:
		tt_up_ok(error_cnt);
		break;
	default:
		break;
	}
}


void scmup_start(void)
{
    upgrade_status = TT_UP_RST;
	scm_ota_start = 0;
	g_scm_up_error_cnt = 0;
	g_scm_send_flag = 0;
	scm_ota_update_cnt = 0;
	file_size = FILE_SIZE;
	scm_flash_addr = SCM_FLASH_BASE;
}

void set_scmup_filesize(unsigned int filesize)
{
	update_size = filesize;
	m_printf("update size :%d\n",update_size);
//    const int packets_per_session = 255; // 每个会话的包数
//    total_packets = (file_size + PACKET_SIZE - 1) / PACKET_SIZE;//8063
//    total_sessions = (total_packets + packets_per_session - 1) / packets_per_session;//32
//    m_printf("total_packets:%u, total_sessions:%u\r\n", total_packets, total_sessions);
}
