

#include "ble_protocol.h"

/* CRC 高位字节值表 */
const unsigned char auchCRCHi[256] = {
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
	0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
	0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
	0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
	0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
	0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
	0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
	0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
	0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
	0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40
};
	
const unsigned char auchCRCLo[256] = {
	0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06,
	0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04, 0xCC, 0x0C, 0x0D, 0xCD,
	0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09,
	0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A,
	0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC, 0x14, 0xD4,
	0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,
	0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3,
	0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4,
	0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A,
	0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38, 0x28, 0xE8, 0xE9, 0x29,
	0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED,
	0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,
	0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60,
	0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67,
	0xA5, 0x65, 0x64, 0xA4, 0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F,
	0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68,
	0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E,
	0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5,
	0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71,
	0x70, 0xB0, 0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92,
	0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C,
	0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B,
	0x99, 0x59, 0x58, 0x98, 0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B,
	0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
	0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42,
	0x43, 0x83, 0x41, 0x81, 0x80, 0x40
};

__attribute__ ((section(".my_data1")))char sms_msg[170] = {0};
char phone_num[12];
char send_sms_at[50] = "";
extern bool NowIsCallMustCloseDebugPrintf;
extern xQueueHandle APP_to_BT;
extern Param_Info PamBuffer;
extern void setvin( uint8_t cmdSource,uint32_t instance,unsigned int  argc, unsigned char **argv);
static UpgradeState g_state = UPGRADE_STATE_READY;
extern uint8_t ble_uart_recv;
uint8_t mcu_recv = 0;

__attribute__ ((section(".my_data1")))BLE_ota_request_t ota_data;
static uint32_t ota_recv_count = 0;
//__attribute__ ((section(".my_data1")))static uint8_t  ota_recv_buff[2048] = {0};
uint32_t flash_addr =  CODE_FLASH_BASE;
extern int sbox_register_status;//1未已经注册

#define FLASH_SECTOR_SIZE 1024

uint32_t bt_update_id = 0x01020304;
static int afterDevReboot = 0;
//static int g_fileSize = 0;
int g_fileSize = 0;
static int g_fileStartOffset = 0;
static int g_lastData = 0;
callback g_callback = NULL;
static int g_percent = 0;
__attribute__ ((section(".my_data1")))static uint8_t g_filecache[1024] = {0};
static uint16_t g_filecachenum = 0;



//__attribute__ ((section(".my_data1")))static uint8_t app_log_data_buffer[4096];
//static uint32_t log_bag_num = 0;
#define LOGBAGSIZE 128 

uint8_t can_transmission_status = 0;

int do_exit = 0;
static unsigned char serial_buf[sizeof(hid_response_msg_t) + 2] = {0};
//static unsigned char serial_buf[1] = {0};//临时改腾空间
int upgradeConnected = 0;
static UpdateResumePoint upgradeStatus = UPGRADE_RESUME_POINT_START;

uint32_t getIntBy4Bytes(uint8_t *bytes)
{
	return ((uint32_t)bytes[0]<<24) + ((uint32_t)bytes[1]<<16) + ((uint32_t)bytes[2]<<8) + ((uint32_t)bytes[3]);
}

static uint16_t getShortBy2Bytes(uint8_t *bytes)
{
	return ((uint32_t)bytes[0]<<8) + ((uint32_t)bytes[1]);
}

void display(int progress)
{
	Debug_Printf(PRINT_LEVEL_LOG,"up progress:%d \n", progress);
}

static int UpgradeHostReport(unsigned char *data, uint16_t dataSize)
{
    int ret = 0;
    int i;


        serial_buf[0] = 'U';
        serial_buf[1] = 'P';
        memcpy(&serial_buf[2], data, dataSize);         
        BT_UART_SEND(serial_buf, sizeof(serial_buf));
        
        memset(&serial_buf, 0, sizeof(hid_response_msg_t) + 2);
        return ret;

}

static int UpgradeHostReportData(unsigned char *data, uint16_t dataSize)
{
	return UpgradeHostReport(data, dataSize);
}


static int UpgradeHostReportCommand(unsigned char *data, uint16_t datasize)
{
	return UpgradeHostReport(data, datasize);
}


int UpgradeHostIFClientSendData(uint8_t *data, uint16_t dataSize)
{
	int rt = UPGRADE_SUCCESS;
	hid_data_msg_t *dataMsg = (hid_data_msg_t*)pvPortMalloc(sizeof(hid_data_msg_t));
        memset(dataMsg, 0, sizeof(hid_data_msg_t));
    
	dataMsg->report_id = HID_REPORTID_UPGRADE_DATA_TRANSFER;
	dataMsg->size = dataSize;
	memcpy(dataMsg->data, data, dataSize);
	
	rt = UpgradeHostReportData((unsigned char *)dataMsg, REPORT_TRANSFER_SIZE);
	vPortFree(dataMsg);
	return rt;
}

int UpgradeHostIFDataSendShortMsg(UpgradeMsgHost message)
{
	int rt;
    uint8_t *payload = pvPortMalloc(SHORT_MSG_SIZE);
    if(!payload){
        return UPGRADE_ERROR_NO_MEM;
    }
    memset(payload, 0 , SHORT_MSG_SIZE);
    
    payload[0] = message - UPGRADE_HOST_MSG_BASE;
    rt = UpgradeHostIFClientSendData(payload, SHORT_MSG_SIZE);
    vPortFree(payload);
    return rt;
}


int UpgradeHostIFDataSendSync(uint32_t inProgressId)
{
    int rt;
    uint16_t size = SHORT_MSG_SIZE + sizeof(UPGRADE_HOST_SYNC_REQ_T);
    Debug_Printf(PRINT_LEVEL_LOG,"\n SHORT_MSG_SIZE:%ld\n",SHORT_MSG_SIZE);
    Debug_Printf(PRINT_LEVEL_LOG,"\n sizeof(UPGRADE_HOST_SYNC_REQ_T):%ld\n",sizeof(UPGRADE_HOST_SYNC_REQ_T));
    uint8_t *payload = pvPortMalloc(size);
    if(!payload) {	
        return UPGRADE_ERROR_NO_MEM;
    }
    memset(payload, 0, size);

	payload[0] = UPGRADE_HOST_SYNC_REQ - UPGRADE_HOST_MSG_BASE;
	payload[1] = ((size-SHORT_MSG_SIZE) & 0xff00)>>8;
	payload[2] = (uint8_t)(size - SHORT_MSG_SIZE);
	payload[3] = inProgressId>>24;
	payload[4] = (inProgressId & 0xff0000)>>16;
	payload[5] = (inProgressId & 0xff00)>>8;
	payload[6] = (uint8_t)inProgressId;
	
    rt = UpgradeHostIFClientSendData(payload, size);
    vPortFree(payload);
    return rt;
}

int handleStateConnected(uint8_t *data)
{
	if(afterDevReboot)
	{
		return UpgradeHostIFDataSendSync(bt_update_id);
	}
	else
	{
		return UpgradeHostIFDataSendShortMsg(UPGRADE_HOST_ABORT_REQ);	
	}
}

int UpgradeHostConnectReq(void)
{
	hid_command_msg_t cmd = {0};

	cmd.report_id = HID_REPORTID_COMMAND;
	cmd.size = 1;
	cmd.command[0] = HID_CMD_CONNECTION_REQ;
	
	return UpgradeHostReportCommand((uint8_t *)&cmd, REPORT_COMMAND_SIZE);
}

int UpgradeHostDisconnectReq(void)
{
	hid_command_msg_t cmd = {0};

	cmd.report_id = HID_REPORTID_COMMAND;
	cmd.size = 1;
	cmd.command[0] = HID_CMD_DISCONNECT_REQ;
	
	return UpgradeHostReportCommand((uint8_t *)&cmd, REPORT_COMMAND_SIZE);
}



int UpgradeHostIFDataSendAction(UpgradeMsgHost msg, uint8_t action)
{
	int rt;
	uint16_t size = SHORT_MSG_SIZE + sizeof(uint8_t);
    uint8_t *payload = pvPortMalloc(size);
    if(!payload) {
        return UPGRADE_ERROR_NO_MEM;
    }
    memset(payload, 0, size);

	payload[0] = msg - UPGRADE_HOST_MSG_BASE;
	payload[1] = ((size-SHORT_MSG_SIZE) & 0xff00)>>8;
	payload[2] = (uint8_t)(size-SHORT_MSG_SIZE);
	
	payload[3] = action;
		
    rt = UpgradeHostIFClientSendData(payload, size);
    vPortFree(payload);
    return rt;
}

static int handleStateAbortCfm(uint8_t *data)
{
	uint8_t msgId = data[0];
	uint16_t dataLen = getShortBy2Bytes(&data[1]);
	
	if(msgId == UPGRADE_HOST_ABORT_CFM - UPGRADE_HOST_MSG_BASE)
	{
		return UpgradeHostIFDataSendSync(bt_update_id);
	}
	return UPGRADE_ERROR_INVALID_PARAM;
}

static int handleStateTransferCompleteInd(uint8_t *data)
{
	uint8_t msgId = data[0];
	uint16_t dataLen = getShortBy2Bytes(&data[1]);
	if(msgId == UPGRADE_HOST_TRANSFER_COMPLETE_IND - UPGRADE_HOST_MSG_BASE)
	{
		afterDevReboot = 1;
		return UpgradeHostIFDataSendAction(UPGRADE_HOST_TRANSFER_COMPLETE_RES, UPGRADE_HOSTACTION_YES);
	}
	return UPGRADE_ERROR_INVALID_PARAM;
}

static int handleStateInProgressInd(uint8_t *data)
{
	uint8_t msgId = data[0];
	uint16_t dataLen = getShortBy2Bytes(&data[1]);
	if(msgId == UPGRADE_HOST_IN_PROGRESS_IND - UPGRADE_HOST_MSG_BASE)
	{
		
	}
	return UPGRADE_ERROR_INVALID_PARAM;
}

static int handleStateErrorWarnInd(uint8_t *data)
{
    int rt = UPGRADE_SUCCESS;
	uint8_t msgId = data[0];
	uint16_t dataLen = getShortBy2Bytes(&data[1]);
	if(msgId == UPGRADE_HOST_ERRORWARN_IND- UPGRADE_HOST_MSG_BASE)
	{
		UPGRADE_HOST_ERRORWARN_IND_T ind;
		ind.errorCode = getShortBy2Bytes(&data[3]);
		
		Debug_Printf(PRINT_LEVEL_LOG,"Error Ind:%x\n", ind.errorCode);

        if((rt = UpgradeHostIFDataSendShortMsg(UPGRADE_HOST_ABORT_REQ))<0)  return rt;
		if((rt = UpgradeHostDisconnectReq())<0) return rt;
	}
	return UPGRADE_ERROR_INVALID_PARAM;
}

static int handleStateCommitReq(uint8_t *data)
{	
	uint8_t msgId = data[0];
	uint16_t dataLen = getShortBy2Bytes(&data[1]);
	if(msgId == UPGRADE_HOST_COMMIT_REQ - UPGRADE_HOST_MSG_BASE)
	{
		return UpgradeHostIFDataSendAction(UPGRADE_HOST_COMMIT_CFM, UPGRADE_HOSTACTION_YES);
	}
	return UPGRADE_ERROR_INVALID_PARAM;
}

static int handleStateCompleteInd(uint8_t *data)
{
    Debug_Printf(PRINT_LEVEL_LOG,"upgrade finish");
	PamBuffer.Btvalid = 0x03;
    write_param();
    g_percent = 100;
    if(g_callback)
        g_callback(100);
	return UpgradeHostDisconnectReq();
}

static int handleStateVersionCfm(uint8_t *data)
{
	uint8_t msgId = data[0];
	uint16_t dataLen = getShortBy2Bytes(&data[1]);
	if (msgId == UPGRADE_HOST_VERSION_CFM - UPGRADE_HOST_MSG_BASE)
	{
		UPGRADE_HOST_VERSION_CFM_T cfm;
		cfm.upgrade_version_major = getShortBy2Bytes(&data[3]);
		cfm.upgrade_version_minor = getShortBy2Bytes(&data[5]);
		cfm.ps_config_version = getShortBy2Bytes(&data[7]);
		
		Debug_Printf(PRINT_LEVEL_LOG,"version, major:%d, minor:%d, ps:%d\n", 
				cfm.upgrade_version_major, 
				cfm.upgrade_version_minor, 
				cfm.ps_config_version);
		return UpgradeHostDisconnectReq();
	}
	return UPGRADE_ERROR_INVALID_PARAM;
}

static int handleStateIsCsrValidDoneCfm(uint8_t *data)
{
	uint8_t msgId = data[0];
	uint16_t dataLen = getShortBy2Bytes(&data[1]);
	if(msgId == UPGRADE_HOST_IS_CSR_VALID_DONE_CFM- UPGRADE_HOST_MSG_BASE)
	{
		UPGRADE_HOST_IS_CSR_VALID_DONE_CFM_T cfm;
		cfm.backOffTime = getShortBy2Bytes(&data[3]);
		//LOGD("back off time:%d\n", cfm.backOffTime);

		vTaskDelay(1);
		return UpgradeHostIFDataSendShortMsg(UPGRADE_HOST_IS_CSR_VALID_DONE_REQ);	
	}
	return UPGRADE_ERROR_INVALID_PARAM;
}

static int handleStateVariantCfm(uint8_t *data)
{
	uint8_t msgId = data[0];
	uint16_t dataLen = getShortBy2Bytes(&data[1]);
	if(msgId == UPGRADE_HOST_VARIANT_CFM - UPGRADE_HOST_MSG_BASE)
	{
		
	}

	return UPGRADE_ERROR_INVALID_PARAM;
}

#define DATA_BUFFER_MAX_SIZE		(USB_DATA_MAX_SIZE-SHORT_MSG_SIZE-1)
uint32_t g_send_cnt = 0;
int UpgradeHostIFDataSendData(uint8_t lastData, uint8_t *data, uint32_t dataSize)
{
//	Debug_Printf(PRINT_LEVEL_LOG,"UpgradeHostIFDataSendData dataSize:%d",dataSize);
	g_send_cnt = g_send_cnt+dataSize;
	if(g_send_cnt < g_fileSize)
	{
		lastData = 0;
	}
	int rt;
#if 1
	int pos = 0;
	vTaskDelay(10);
	while(dataSize>DATA_BUFFER_MAX_SIZE){
		uint16_t size = USB_DATA_MAX_SIZE;
    		uint8_t *payload = pvPortMalloc(size);		
	    	if(!payload) {
			return UPGRADE_ERROR_NO_MEM;
	    	}
   	 	memset(payload, 0, size);

		payload[0] = UPGRADE_HOST_DATA - UPGRADE_HOST_MSG_BASE;
		payload[1] = ((DATA_BUFFER_MAX_SIZE+1) & 0xff00)>>8;
		payload[2] = (uint8_t)(DATA_BUFFER_MAX_SIZE+1);
		payload[3] = 0;//lastData;
		memcpy(&payload[4], data+pos, DATA_BUFFER_MAX_SIZE);
		pos += DATA_BUFFER_MAX_SIZE;
		dataSize -= DATA_BUFFER_MAX_SIZE;
//		Debug_Printf(PRINT_LEVEL_LOG,"UpgradeHostIFDataSendData remain:%d",dataSize);
    		rt = UpgradeHostIFClientSendData(payload, size);
    		vPortFree(payload);
		//usleep(2*1000);
    		vTaskDelay(5);
	}
	
	if(dataSize>0){
		uint16_t size = SHORT_MSG_SIZE + dataSize + 1;
	    	uint8_t *payload = pvPortMalloc(size);
	    	if(!payload) {
			return UPGRADE_ERROR_NO_MEM;
	    	}
	   	 memset(payload, 0, size);

		payload[0] = UPGRADE_HOST_DATA - UPGRADE_HOST_MSG_BASE;
		payload[1] = ((size-SHORT_MSG_SIZE) & 0xff00)>>8;
		payload[2] = (uint8_t)(size-SHORT_MSG_SIZE);
		
		payload[3] = lastData;
		memcpy(&payload[4], data+pos, dataSize);
		
	    	rt = UpgradeHostIFClientSendData(payload, size);
	    	vPortFree(payload);
	    	vTaskDelay(5);
	}
#endif
    	return rt;
}

static void fileOpen(void)
{
        g_fileSize = PamBuffer.sys_param.ble_update_size;
        
        Debug_Printf(PRINT_LEVEL_LOG,"gfilesize = %d\r\n",g_fileSize);
//        g_fileSize = 0x183AE4;        
        read_workflash(g_filecache,BT_FLASH_BASE,FLASH_SECTOR_SIZE);
/*
        for(int i = 0; i < 256; i++)
        {
            Debug_Printf(PRINT_LEVEL_LOG,"%x ",g_filecache[i]);
        }
        Debug_Printf(PRINT_LEVEL_LOG,"\r\n");
*/
        g_filecachenum = 0;
}

static int handleStateStartCfm(uint8_t *data)
{
	uint8_t msgId = data[0];
	uint16_t dataLen = getShortBy2Bytes(&data[1]);
	
	if(msgId == UPGRADE_HOST_START_CFM - UPGRADE_HOST_MSG_BASE)
	{
		UPGRADE_HOST_START_CFM_T cfm;
		cfm.status = data[3];
		cfm.batteryLevel = getShortBy2Bytes(&data[4]);
		
		//m_printf("start cfm, state:%d, bateryLevel:0x%x\r\n", cfm.status, cfm.batteryLevel);
                //m_printf("start cfm, afterDevReboot:%d, upgradeStatus:0x%x\r\n", afterDevReboot, upgradeStatus);
		if(cfm.status == 0 && cfm.batteryLevel == 0x666)
		{
			if(!afterDevReboot && upgradeStatus == UPGRADE_RESUME_POINT_START)
			{
				fileOpen();
				return UpgradeHostIFDataSendShortMsg(UPGRADE_HOST_START_DATA_REQ);
			}
			else if(afterDevReboot)
			{
				switch (upgradeStatus)
				{
					case UPGRADE_RESUME_POINT_POST_REBOOT:
						return UpgradeHostIFDataSendAction(UPGRADE_HOST_IN_PROGRESS_RES, UPGRADE_HOSTACTION_YES);
					default:
						break;
				}
			}
		}
	}
	return UPGRADE_ERROR_INVALID_PARAM;
}

static int handleStateDataByteReq(uint8_t *data)
{
	uint8_t msgId = data[0];
	uint16_t dataLen = getShortBy2Bytes(&data[1]);
	int remainingLength = 0;
	int byteToSend = 0;
	int rt = UPGRADE_SUCCESS;
	if(msgId == UPGRADE_HOST_DATA_BYTES_REQ - UPGRADE_HOST_MSG_BASE)
	{
		UPGRADE_HOST_DATA_BYTES_REQ_T cfm;
		cfm.numBytes = getIntBy4Bytes(&data[3]);
		cfm.startOffset = getIntBy4Bytes(&data[7]);
		
		m_printf("numBytes:%d, startOffSet:%d \n", cfm.numBytes, cfm.startOffset);
                
		g_fileStartOffset += (cfm.startOffset>0 && (cfm.startOffset+g_fileStartOffset)<g_fileSize)?cfm.startOffset:0;
                remainingLength = g_fileSize - g_fileStartOffset;
		byteToSend = (cfm.numBytes < remainingLength)?cfm.numBytes:remainingLength;
                
                g_lastData = g_fileSize - 28 - g_fileStartOffset <= byteToSend;
		
		uint8_t *buf = pvPortMalloc(2 * FLASH_SECTOR_SIZE);
		memset(buf, 0, 2 * FLASH_SECTOR_SIZE);
                
                if((FLASH_SECTOR_SIZE - g_fileStartOffset%FLASH_SECTOR_SIZE) >= byteToSend)
                {
                      memcpy(buf,&g_filecache[g_fileStartOffset%FLASH_SECTOR_SIZE],byteToSend);
                      
                      rt = UpgradeHostIFDataSendData(g_lastData, buf, byteToSend);
                }
                else
                {
                      memcpy(buf,&g_filecache[g_fileStartOffset%FLASH_SECTOR_SIZE],FLASH_SECTOR_SIZE - g_fileStartOffset%FLASH_SECTOR_SIZE);
                      read_workflash(g_filecache,BT_FLASH_BASE+FLASH_SECTOR_SIZE*(++g_filecachenum),FLASH_SECTOR_SIZE);
                      rt = UpgradeHostIFDataSendData(g_lastData, buf, FLASH_SECTOR_SIZE - g_fileStartOffset%FLASH_SECTOR_SIZE);
                      
                      if((byteToSend - (FLASH_SECTOR_SIZE - g_fileStartOffset%FLASH_SECTOR_SIZE)) >= FLASH_SECTOR_SIZE)
                      {
                          for(int i = 0; i < (byteToSend - (FLASH_SECTOR_SIZE - g_fileStartOffset%FLASH_SECTOR_SIZE))/FLASH_SECTOR_SIZE;i++)
                          {
                              memcpy(buf,g_filecache,FLASH_SECTOR_SIZE);
                              read_workflash(g_filecache,BT_FLASH_BASE+FLASH_SECTOR_SIZE*(++g_filecachenum),FLASH_SECTOR_SIZE);
                              
                              rt = UpgradeHostIFDataSendData(g_lastData, buf, FLASH_SECTOR_SIZE);
                          }
                      }
                      
                      memcpy(buf,g_filecache,byteToSend-(FLASH_SECTOR_SIZE - g_fileStartOffset%FLASH_SECTOR_SIZE)-((byteToSend - (FLASH_SECTOR_SIZE - g_fileStartOffset%FLASH_SECTOR_SIZE))/FLASH_SECTOR_SIZE)*FLASH_SECTOR_SIZE);
                      
                      rt = UpgradeHostIFDataSendData(g_lastData, buf, byteToSend-(FLASH_SECTOR_SIZE - g_fileStartOffset%FLASH_SECTOR_SIZE)-((byteToSend - (FLASH_SECTOR_SIZE - g_fileStartOffset%FLASH_SECTOR_SIZE))/FLASH_SECTOR_SIZE)*FLASH_SECTOR_SIZE);
                }
                
                 

		g_fileStartOffset += byteToSend;
                
                int percent = g_fileStartOffset * 100.0 / g_fileSize;
		if(percent > g_percent && percent != 100)
		{
                        Debug_Printf(PRINT_LEVEL_LOG,"---%d---", percent);
			g_percent = percent;
			if(g_callback)
			    g_callback(percent);
		}

		//LOGD("byteToSend:%d, lastPack:%d\n", byteToSend, g_lastData);
		
		
		
		vPortFree(buf);

		if(g_lastData)
		{
//			fileClose();
			vTaskDelay(1);
			rt = UpgradeHostIFDataSendShortMsg(UPGRADE_HOST_IS_CSR_VALID_DONE_REQ);	
		}
	}
	return rt;
}

static int handleStateSyncCfm(uint8_t *data)
{
	uint8_t msgId = data[0];
	uint16_t dataLen = getShortBy2Bytes(&data[1]);
	
	if(msgId == UPGRADE_HOST_SYNC_CFM - UPGRADE_HOST_MSG_BASE)
	{
		UPGRADE_HOST_SYNC_CFM_T cfm;
		cfm.upgradeState = data[3];
		cfm.inProgressId = getIntBy4Bytes(&data[4]);
		cfm.version = data[8];

		upgradeStatus = cfm.upgradeState;
		
		//LOGD("progressID:%x, state:%d, version:%d\n", cfm.inProgressId, cfm.upgradeState, cfm.version);
		return UpgradeHostIFDataSendShortMsg(UPGRADE_HOST_START_REQ);
	}
	return UPGRADE_ERROR_INVALID_PARAM;
}

static int handleStateReady(uint8_t *data)
{
	int rt = UPGRADE_SUCCESS;
	rt = UpgradeHostDisconnectReq();
	return rt;
}

void smSetState(UpgradeState state)
{
	g_state = state;
}

UpgradeState smGetState(void)
{
	return g_state;
}

void smStart(void)
{
	UpgradeHostConnectReq();
}

void smEnd(void)
{
    afterDevReboot = 0;
    g_fileSize = 0;
    g_fileStartOffset = 0;
    g_lastData = 0;
    g_callback = NULL;
    g_percent = 0;
    memset(g_filecache,0,FLASH_SECTOR_SIZE);
    g_filecachenum = 0;
    upgradeConnected = 0;
    do_exit  = 0;
}

int UpgradeSMHandleMsg(hid_response_msg_t *msg)
{
	int rt = UPGRADE_SUCCESS;
	//printMSG(msg);
        m_printf("gstate = %d\r\n",g_state);
    switch(g_state)
    {	
		case UPGRADE_STATE_READY: rt = handleStateReady(msg->response); break;
		case UPGRADE_STATE_CONNECTD: rt = handleStateConnected(msg->response); break;
		case UPGRADE_STATE_START_CFM: rt = handleStateStartCfm(msg->response); break;
		case UPGRADE_STATE_DATA_BYTES_REQ: rt = handleStateDataByteReq(msg->response); break; 
		case UPGRADE_STATE_ABORT_CFM: rt = handleStateAbortCfm(msg->response); break;
		case UPGRADE_STATE_TRANSFER_COMPLETE_IND: rt = handleStateTransferCompleteInd(msg->response); break;
		case UPGRADE_STATE_IN_PROGRESS_IND: rt = handleStateInProgressInd(msg->response); break;
		case UPGRADE_STATE_COMMIT_REQ: rt = handleStateCommitReq(msg->response); break;
		case UPGRADE_STATE_ERRORWARN_IND: rt = handleStateErrorWarnInd(msg->response); break;
		case UPGRADE_STATE_COMPLETE_IND: rt = handleStateCompleteInd(msg->response); break;
		case UPGRADE_STATE_SYNC_CFM: rt = handleStateSyncCfm(msg->response); break;
		case UPGRADE_STATE_IS_CSR_VALID_DONE_CFM: rt = handleStateIsCsrValidDoneCfm(msg->response); break;
		case UPGRADE_STATE_VERSION_CFM: rt = handleStateVersionCfm(msg->response); break;
		case UPGRADE_STATE_VARIANT_CFM: rt = handleStateVariantCfm(msg->response); break;
	    default:  Debug_Printf(PRINT_LEVEL_LOG,"Unhandled SM state %d ", g_state);  break;
	}
	return rt;
}

void handle_data_rsp(hid_response_msg_t *rsp)
{
	if(rsp->report_id == HID_REPORTID_UPGRADE_RESPONSE)
	{
		if(!upgradeConnected)
		{
			if(rsp->response[0] == 0){
				upgradeConnected = 1;
				smSetState(UPGRADE_STATE_CONNECTD);
			}
			else{
				smSetState(UPGRADE_STATE_READY);
			}
		}
		else
		{
			uint16_t msgId = rsp->response[0];
			msgId += UPGRADE_HOST_MSG_BASE;
			switch (msgId)
			{				
				case UPGRADE_HOST_START_CFM:smSetState(UPGRADE_STATE_START_CFM);break;
				case UPGRADE_HOST_DATA_BYTES_REQ:smSetState(UPGRADE_STATE_DATA_BYTES_REQ);break;
				case UPGRADE_HOST_ABORT_CFM:smSetState(UPGRADE_STATE_ABORT_CFM);break;
				case UPGRADE_HOST_TRANSFER_COMPLETE_IND:smSetState(UPGRADE_STATE_TRANSFER_COMPLETE_IND);break;
				case UPGRADE_HOST_IN_PROGRESS_IND:smSetState(UPGRADE_STATE_IN_PROGRESS_IND);	break;
				case UPGRADE_HOST_COMMIT_REQ:smSetState(UPGRADE_STATE_COMMIT_REQ);	break;
				case UPGRADE_HOST_ERRORWARN_IND:smSetState(UPGRADE_STATE_ERRORWARN_IND);break;
				case UPGRADE_HOST_SYNC_CFM:	smSetState(UPGRADE_STATE_SYNC_CFM);	break;
				case UPGRADE_HOST_IS_CSR_VALID_DONE_CFM:smSetState(UPGRADE_STATE_IS_CSR_VALID_DONE_CFM);break;
				case UPGRADE_HOST_VERSION_CFM:smSetState(UPGRADE_STATE_VERSION_CFM);break;
				case UPGRADE_HOST_VARIANT_CFM:smSetState(UPGRADE_STATE_VARIANT_CFM);break;
				case UPGRADE_HOST_COMPLETE_IND:	smSetState(UPGRADE_STATE_COMPLETE_IND);	do_exit = 1; return;
				default: Debug_Printf(PRINT_LEVEL_LOG,"unhandle msgid:%d\n", msgId);break;
			}
		}
	}
}

//将蓝牙升级文件写入外部flash后调用该函数升级
//@param uint32_t flash_addr：flash_addr - BT_FLASH_BASE = 升级文件大小
//发送AT#DP后  蓝牙模块回复DP 收到DP后置位升级标志位，在BTTASK文件中开始升级函数
void ble_ota_update(uint32_t flash_addr)
{
    PamBuffer.sys_param.ble_update_size = flash_addr - BT_FLASH_BASE;
    write_param();
    sys_sleep_ms(1000);
    BT_UART_SEND("AT#DP\r\n",sizeof("AT#DP\r\n"));
    return;
}
                  
//FRESULT get_files_data(uint8_t * data,uint8_t * path)
//{
//      FRESULT res;
//      FIL fil;        /* File object */
//      uint32_t size;
//
//      /* Open a text file */
//      res = f_open(&fil, path, FA_READ);
//      if (res) return (int)res;
//
//      /* Read data from the file */
//      res = f_read(&fil,data,4096,&size);
//      if (res) return (int)res;
//
//      m_printf("read file size = %d\r\n",size);
//
//      /* Close the file */
//      f_close(&fil);
//
//      return res;
//}



unsigned short GetCRC16(unsigned char *puchMsg, unsigned short usDataLen)
{
        unsigned char uchCRCHi = 0xFF ; 	/* 高 CRC 字节初始化 */
	unsigned char uchCRCLo = 0xFF ; 	/* 低 CRC 字节初始化 */
	unsigned uIndex = 0;				 /* CRC 循环中的索引 */
	while (usDataLen--) 				/* 传输消息缓冲区 */
	{
                uIndex = uchCRCHi ^ *puchMsg++ ; 	/* 计算 CRC */
                uchCRCHi = uchCRCLo ^ auchCRCHi[uIndex] ;
                uchCRCLo = auchCRCLo[uIndex] ;
	}
	return (unsigned short)((unsigned short)uchCRCHi << 8 | uchCRCLo) ;
}

void ble_protocol_send1(uint8_t *data, uint8_t len)
{
        uint8_t send_paket[256]= {0};
        uint8_t ble_lenth[3] = {0};

        ble_lenth[0] = (len)/100 + 0x30;
        ble_lenth[1] = ((len)/10)%10 + 0x30;
        ble_lenth[2] = (len)%10 + 0x30;
	
        send_paket[0] = 'A';
	send_paket[1] = 'T';
	send_paket[2] = '#';
	send_paket[3] = 'L';
	send_paket[4] = 'E';
        send_paket[5] = ble_lenth[0];
	send_paket[6] = ble_lenth[1];
	send_paket[7] = ble_lenth[2];
        send_paket[8] = ',';          
	//memcpy(&(send_paket[9]), data, len);
        for(int i = 0; i < len; i++)
        {
          send_paket[9 + i] = data[i];
        }
        
        send_paket[len+9] = 0x0D;//'/r'
        send_paket[len+10] = 0x0A;//'/n'
         
	BT_UART_SEND(send_paket, len + 11);
}

void ble_protocol_send_new(uint8_t *data, uint16_t len)
{
        uint8_t send_paket[1024]= {0};
        
	//memcpy(&(send_paket[9]), data, len);
        for(int i = 0; i < len; i++)
        {
          send_paket[i] = data[i];
        }
  
	BT_UART_SEND(send_paket, len);
}

void ble_protocol_send_spp(uint8_t *data, uint16_t len)
{
        uint8_t send_paket[500]= {0};
        uint8_t ble_lenth[3] = {0};

        ble_lenth[0] = (len)/100 + 0x30;
        ble_lenth[1] = ((len)/10)%10 + 0x30;
        ble_lenth[2] = (len)%10 + 0x30;
	
        send_paket[0] = 'A';
	send_paket[1] = 'T';
	send_paket[2] = '#';
	send_paket[3] = 'S';
	send_paket[4] = 'G';
        send_paket[5] = ble_lenth[0];
	send_paket[6] = ble_lenth[1];
	send_paket[7] = ble_lenth[2];
        send_paket[8] = ',';          
	//memcpy(&(send_paket[9]), data, len);
        for(int i = 0; i < len; i++)
        {
          send_paket[9 + i] = data[i];
        }
        
        send_paket[len+9] = 0x0D;//'/r'
        send_paket[len+10] = 0x0A;//'/n'
         
	BT_UART_SEND(send_paket, len + 11);
}

void ble_protocol_send_spp_all(uint8_t *data, uint16_t len)
{
        uint8_t send_paket[256]= {0};         
	//memcpy(&(send_paket[9]), data, len);
        for(int i = 0; i < len; i++)
        {
          send_paket[i] = data[i];
        }     
         
	BT_UART_SEND(send_paket, len);
}

//@para len: length of the data
//max len+11 = 201
//max len 190 byte 
void ble_protocol_send(uint8_t *data, uint8_t len, uint8_t cmd)
{
        uint8_t send_paket[256]= {0};
	uint16_t crc_temp;
        uint8_t ble_lenth[3] = {0};

        ble_lenth[0] = (len+11)/100 + 0x30;
        ble_lenth[1] = ((len+11)/10)%10 + 0x30;
        ble_lenth[2] = (len+11)%10 + 0x30;
	
        send_paket[0] = 'A';
	send_paket[1] = 'T';
	send_paket[2] = '#';
	send_paket[3] = 'L';
	send_paket[4] = 'E';
        send_paket[5] = ble_lenth[0];
	send_paket[6] = ble_lenth[1];
	send_paket[7] = ble_lenth[2];
        send_paket[8] = ',';          
	send_paket[9] = 0x68;
	send_paket[10] = 0;
	send_paket[11] = 0;
	send_paket[12] = 0;
	send_paket[13] = len + 11;
	send_paket[14] = cmd;
	memcpy(&(send_paket[15]), data, len);
        
	//校验不包括帧尾
	crc_temp = GetCRC16(&send_paket[9], len + 6);
	send_paket[len+15] = 0;
	send_paket[len+16] = 0;
	send_paket[len+17] = (crc_temp >> 8) & 0xff;
	send_paket[len+18] = crc_temp & 0xff;
	send_paket[len+19] = 0x16;
        
        send_paket[len+20] = 0x0D;//'/r'
        send_paket[len+21] = 0x0A;//'/n'
        
         
	BT_UART_SEND(send_paket, len+22);
}

void hexArrayToString(unsigned char* hexArray, int length, char* output) {
    int i;
    for (i = 0; i < length; i++) {
        sprintf(output + i * 2, "%02X", hexArray[i]);
    }
    output[length * 2] = '\0';
}

extern char tt_pos[35];
extern APP_STATUE app_state;
extern void ble_protocol_send1(uint8_t *data, uint8_t len);
extern void SCM_UART_SEND(const char *buf, int len);
extern int SCM_START_FLAGE;
extern void pthread_mutex_lock();
extern void pthread_mutex_unlock();
/*
*此处是把原来的售后功能注释掉了，防止 pcm 数据与原来的协议冲突
*/

void ble_protocol_receive(void)
{
	uint8_t receive_data[256]= {0};
        //uint8_t receive_data[2048]= {0};
	BLE_protocol_t ble_data;
	uint16_t ble_data_crc32;
	
        uint8_t quelen = uxQueueMessagesWaiting(APP_to_BT);
        for(int i = 0; i < quelen; i++){
	if(xQueueReceive(APP_to_BT, receive_data, 1))
	{
//              uint8_t tmp_len;      
//              tmp_len = MuxStrStr(receive_data) + 1;  //找到第二个 F9
//              Debug_Printf(PRINT_LEVEL_LOG," tmp_len = %d\r\n,", tmp_len);
//              for(int i = 0; i < tmp_len; i ++)
//                Debug_Printf(PRINT_LEVEL_LOG,"%x,", receive_data[i]);
//              Debug_Printf(PRINT_LEVEL_LOG,"\r\n");
		//解析成BLE_protocol
		ble_data.start = receive_data[0];
		//if(0x68 != ble_data.start)
		{       
                    //此处暂用于接收 ble数据
			//Debug_Printf(PRINT_LEVEL_LOG,"receive data packet start error\r\n");
                        //if(receive_data[0] == 'A')
                        //    Debug_Printf(PRINT_LEVEL_LOG,"receive_data = %x  %x  %x  %x  %x  %x  %x  %x \r\n",receive_data[0], receive_data[1], receive_data[2], receive_data[3],receive_data[4], receive_data[5], receive_data[6], receive_data[7]);
                        
                        static bool sms_recv_flag = false;
                        static bool phonenum_recv_flag = false;
                        uint8_t check0[3] = {0x41, 0x54, 0x44};  //ATD
                        
                        if(memcmp(&receive_data[8], check0, sizeof(check0)) == 0)  //打电话
                        {
#if 1
                            Debug_Printf(PRINT_LEVEL_LOG,"call to ... \r\n");
                            //char mux_cmd[16] = "ATD13477444250;\r";
                            static bool okflag = 1;
                            if(okflag)
                            {
                                okflag = 0;
                                char mux_cmd[17] = "AT^VOICEMODE=1\r\n";
								UihFrameCreate(mux_cmd, 16);
                            }
                            //vTaskDelay(1000UL);  
                            
                            //SCM_UART_SEND(&receive_data[4], 16 + 6);
                            vTaskDelay(1UL);
                            NowIsCallMustCloseDebugPrintf = true;
                            
                            //UihFrameCreate(&receive_data[4], 16);
#endif
                        }
                        else if(memcmp(&receive_data[0], check0, sizeof(check0)) == 0)  //调试 app 专用打电话
                        {
                            Debug_Printf(PRINT_LEVEL_LOG,"call to 13477444250... \r\n");
                            //char mux_cmd[16] = "ATD13477444250;\r";
                            char mux_cmd[15] = "AT^VOICEMODE=1\r";
                            UihFrameCreate(mux_cmd, 15);
                            
                            char phone[] = "ATD10000;\r";
                            
                            UihFrameCreate(phone, strlen(phone));
                            vTaskDelay(1000UL);
                            //NowIsCallMustCloseDebugPrintf = true; 
                        }
                        else if(strncmp(&receive_data[8], "AT+CHUP", strlen("AT+CHUP")) == 0)  //APP挂电话
                        {
                            Debug_Printf(PRINT_LEVEL_LOG,"call down from AT+CHUP... \r\n");
                            //NowIsCallMustCloseDebugPrintf = false;
                            //uint8_t len;      
                            //len = MuxStrStr(receive_data) + 1;  //找到第二个 F9
                          
                            //char mux_cmd[10] = "AT+CHUP\r";
                            //UihFrameCreate(mux_cmd, 10);
                            //SCM_UART_SEND(&receive_data[4], 13);//len);  //接收到的是原始数据（F9），可直接发送
                            //vTaskDelay(100UL);
                        }
                        else if(strncmp(&receive_data[8], "ATA", strlen("ATA")) == 0)  //接听电话
                        {
                            NowIsCallMustCloseDebugPrintf = true;
                            Debug_Printf(PRINT_LEVEL_LOG,"ATA come... \r\n");
                        }
                        else if(strncmp(&receive_data[8], "AT+CMGS=", strlen("AT+CMGS=")) == 0)//??  //接收从APP来的短信数据,这串数据不知道是干嘛的，反正下面一条能确定是要发送的短信
                        {
                          phonenum_recv_flag = true;
                        }
                        
                        
                        if(strncmp(&receive_data[0], "000,", strlen("000,")))
                        {
                          if(SCM_START_FLAGE)
                          {
                               
                              char str[4] = "000";
                              str[0] = receive_data[0];
                              str[1] = receive_data[1];
                              str[2] = receive_data[2];
                              uint8_t len;
                              sscanf(str, "%x", &len);
                              //Debug_Printf(PRINT_LEVEL_LOG,"len = %d \r\n", len);
                              uint8_t Len = len / 160;
             
                              if(phonenum_recv_flag)
                              {
                                  phonenum_recv_flag = false;
                                  Debug_Printf(PRINT_LEVEL_LOG,"sms2 len = %d \r\n", len);
                                  
                                  if(len > 160)
                                  {
                                    SCM_UART_SEND(&receive_data[4], 160);
                                    
                                    SCM_UART_SEND(&receive_data[164], len - 160);
                                  }
                                  else SCM_UART_SEND(&receive_data[4], len);
                              }
                              else
                              {   
                                  if(strncmp(&receive_data[4], "$HWACMD", strlen("$HWACMD")) && NowIsCallMustCloseDebugPrintf)
                                  {
//                                      Debug_Printf(PRINT_LEVEL_LOG,"len = %d --->", len);
//                                      for(int i = 0; i < len + 4; i++)
//                                      {
//                                        Debug_Printf(PRINT_LEVEL_LOG,"%x ", receive_data[i]);
//                                      }
//                                      Debug_Printf(PRINT_LEVEL_LOG,"\r\n");
//                                      SCM_UART_SEND(&receive_data[4 + 160 * Len], len - 160 * Len);
                                        
//                                        if(MW_GPIO_OUT_Read(GPIO_Y1) == 0)
//                                        {}
                                        //pthread_mutex_lock();
                                        SCM_UART_SEND(&receive_data[4], len);
                                        //pthread_mutex_unlock();
//vTaskDelay(3UL);
                          
                                        //SCM_UART_SEND(&receive_data[104], 107);
                                  }
                              }
                          
                          }
                          
                        }                 
			return;
		}

#if 0		
		ble_data.len = (receive_data[1] << 24) + (receive_data[2] << 16) + (receive_data[3] << 8) + receive_data[4];
		if(0x16 != receive_data[ble_data.len - 1])
		{
			Debug_Printf(PRINT_LEVEL_LOG,"receive data packet end error\r\n");
			return;
		}

		//获取crc校验部分
		ble_data.crc32 = receive_data[ble_data.len - 2] + (receive_data[ble_data.len - 3] << 8);
		
                ble_data_crc32 = GetCRC16(receive_data,ble_data.len - 5);
                
		if(ble_data.crc32 != ble_data_crc32)
		{
			Debug_Printf(PRINT_LEVEL_LOG,"receive data packet crc32 error = 0x%x 0x%x\r\n",ble_data_crc32,ble_data.crc32);
                        ble_uart_recv = 0;
                        mcu_recv = 0;
			return;
		}

		ble_data.cmd = receive_data[5];
		memcpy(ble_data.data,&(receive_data[6]),ble_data.len - 11);
                

                switch(ble_data.cmd)
		{
                    case 0x01:
				//0x01：日志导出查询（从->主）
				if(0x01 == ble_data.data[0])
				{
/*
                                      //导出日志信息
*/
                                      DIR dir;
                                      FRESULT res;
                                      static FILINFO fno,fns;
                                      char path[256];
                                      strcpy(path, "0:/");
                                      char filepath[20];
                                      
                                      res = f_opendir(&dir, path);                       /* Open the directory */
                                      if (res == FR_OK) 
                                      {
                                          for(;;)
                                          {
                                              uint8_t log[62] = {0};
                                              res = f_readdir(&dir, &fno);                   /* Read a directory item */
                                              if (res != FR_OK || fno.fname[0] == 0) break;  /* Break on error or end of dir */
                                              sprintf(filepath,"%s%s",path, fno.fname);
                                              
                                              f_stat(filepath,&fns);
                                              
                                              if(0 != fns.fsize)
                                              {
                                                  log_querry_response.log_size = fns.fsize;
                                                  log[0] = (log_querry_response.log_size >> 24) & 0xff ;
                                                  log[1] = (log_querry_response.log_size >> 16) & 0xff ;
                                                  log[2] = (log_querry_response.log_size >> 8) & 0xff ;
                                                  log[3] = log_querry_response.log_size & 0xff ;
                                                  
                                                  log_querry_response.log_bagnum = 32;
                                                  log[4] = (log_querry_response.log_bagnum >> 24) & 0xff ;
                                                  log[5] = (log_querry_response.log_bagnum >> 16) & 0xff ;
                                                  log[6] = (log_querry_response.log_bagnum >> 8) & 0xff ;
                                                  log[7] = log_querry_response.log_bagnum & 0xff ;
                                                  
                                                  log_querry_response.bag_len = 128;
                                                  log[8] = (log_querry_response.bag_len >> 8) & 0xff ;
                                                  log[9] = log_querry_response.bag_len & 0xff ;
                                                  
                                                  memset(log_querry_response.MD5,0,sizeof(log_querry_response.MD5));
                                                  memcpy(&log[10],log_querry_response.MD5,sizeof(log_querry_response.MD5));
                                                         
                                                  memcpy(&log[10+sizeof(log_querry_response.MD5)],filepath,20);  
                                                  
                                                  //0x02：日志导出查询响应（主->从）
                                                  ble_protocol_send(log, sizeof(log), 0x02);
                                              }
                                          }
                                          
                                      }
                                      f_closedir(&dir);
				}
				else if(0x02 == ble_data.data[0])
				{
                                      fatfs_reinit();
                                      log_querry_response.log_size = 0; //清除ok
                                      ble_protocol_send(log_querry_response.log, sizeof(log_querry_response), 0x02);
				}
                                break;
                    case 0x03:
                                //日志包信息响应
				if(0x01 == ble_data.data[0])
				{
					//日志包信息接收成功
                                        FRESULT res;
                                        char path[20] = {0};
                                        uint8_t send_log_data[133];
                                        memset(log_data,0,4096);//初始化发送文件缓存
                                        
                                        log_querry_response.log_bagnum = 32;
                                        
                                        memcpy(path,&ble_data.data[1],ble_data.len - 12);
                                        
                                        log_bag_num++;
                                        
                                        send_log_data[0] = (log_bag_num >> 24) & 0xff ;
                                        send_log_data[1] = (log_bag_num >> 16) & 0xff ;
                                        send_log_data[2] = (log_bag_num >> 8) & 0xff ;
                                        send_log_data[3] = log_bag_num & 0xff ;
                                        
                                        send_log_data[4] = LOGBAGSIZE;
                                        
                                        memcpy(&send_log_data[5],log_data,LOGBAGSIZE);
                                        
                                        ble_protocol_send(send_log_data, sizeof(send_log_data), 0x04);
				}
				else if(0x02 == ble_data.data[0])
				{
					//日志包信息接收失败
                                        Debug_Printf(PRINT_LEVEL_LOG,"-------------> ble protocol log message rcv error\r\n");
                                        memset(log_querry_response.log,0,sizeof(log_querry_response));
                                        memset(log_data,0,sizeof(log_data));
                                        log_bag_num = 0;
				}
				break;
                    case 0x05:
			//日志包响应
				if(0x01 == ble_data.data[0])
				{
                                        log_bag_num = getIntBy4Bytes(&ble_data.data[1]);
					//成功
                                        uint8_t send_log_data[133];
                                        send_log_data[4] = LOGBAGSIZE;
                                        if(log_bag_num >=  log_querry_response.log_bagnum)
                                        {
                                            memset(log_querry_response.log,0,sizeof(log_querry_response));
                                            memset(log_data,0,sizeof(log_data));
                                            log_bag_num = 0;
                                            break;
                                        }
                                        else
                                        {
                                              memcpy(&send_log_data[5],&log_data[log_bag_num * LOGBAGSIZE],LOGBAGSIZE);
                                        }
                                        
                                        log_bag_num++;
                                        Debug_Printf(PRINT_LEVEL_LOG,"-------------> ble protocol log bag num = %d\r\n",log_bag_num);
                                        send_log_data[0] = (log_bag_num >> 24) & 0xff ;
                                        send_log_data[1] = (log_bag_num >> 16) & 0xff ;
                                        send_log_data[2] = (log_bag_num >> 8) & 0xff ;
                                        send_log_data[3] = log_bag_num & 0xff ;
                                        
                                        ble_protocol_send(send_log_data, sizeof(send_log_data), 0x04);
				}
				else if(0x02 == ble_data.data[1])
				{
					//失败
                                        memset(log_querry_response.log,0,sizeof(log_querry_response));
                                        memset(log_data,0,sizeof(log_data));
                                        log_bag_num = 0;
				}
				break;
                    case 0x06:
                      {
                        char vin[17];
                        if(0x01 == ble_data.data[0])
                        {
                            //查询vin码
                            read_workflash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE, sizeof(Param_Info));
                            vin[0] = 0x01;
                            memcpy(&(vin[1]),PamBuffer.config_param.vin,16);

                            ble_protocol_send(vin, sizeof(vin), 0x07);
                        }
                        else if(0x02 == ble_data.data[0])
                        {
                            uint8_t res;
                            
                            uint8_t count[20] = {0};
                            count[0] = '0';
                            
                            memcpy(PamBuffer.config_param.vin, count, sizeof(PamBuffer.config_param.vin));
                            write_param();

                            //清除vin码成功
                            vin[1] = 0x01;
                            vin[0] = 0x02;
                            ble_protocol_send(vin, 2, 0x07);
                            Debug_Printf(PRINT_LEVEL_LOG,"--->BLEPROTOCOLRECEIVE init vin\r\n");

                        }
                        break;
                      }
                    case 0x08:
                      {
                        uint8_t status[2];
                        if(0x01 == ble_data.data[0])
                        {
                            status[0] = 0x01;
                            if(1 == sbox_register_status)
                            {
                                status[1] = 0x01;
                                ble_protocol_send(status, 2, 0x09);
                                Debug_Printf(PRINT_LEVEL_LOG,"--->BLEPROTOCOLRECEIVE find status successful\r\n");
                            }
                            else if(0 == sbox_register_status)
                            {
                                status[1] = 0x02;
                                ble_protocol_send(status, 2, 0x09);
                                Debug_Printf(PRINT_LEVEL_LOG,"--->BLEPROTOCOLRECEIVE find status error\r\n");
                            }
                        }
                        else if(0x02 == ble_data.data[0])
                        {
                            sbox_register_status = 0;
                            status[0] = 0x02;
                            status[1] = 0x01;
                            ble_protocol_send(status, 2, 0x09);
                            Debug_Printf(PRINT_LEVEL_LOG,"--->BLEPROTOCOLRECEIVE init status successful\r\n");
                        }
                        break;
                      }
                    case 0x10:
			//CAN透传操作请求
				if(0x01 == ble_data.data[0])
				{
					//开启
                                    can_transmission_status = 1;
				}
				else if(0x02 == ble_data.data[0])
				{
					//关闭
                                    can_transmission_status = 0;
                                    uint8_t response[2] = {0};
                                    response[0] = 0x2;
                                    response[1] = 0x1;
                                    ble_protocol_send(response, 2, 0x11);
				}
				break;
                    case 0x12://蓝牙OTA操作请求
                      {
                        uint8_t data[5] = {0};
                        ota_data.type = ble_data.data[0]; //0x0蓝牙升级包 0x1MCU升级包 0x2模组升级包
                        
                        ota_data.ver[0] = ble_data.data[1];
                        ota_data.ver[1] = ble_data.data[2];
                        ota_data.ver[2] = ble_data.data[3];
                        ota_data.ver[3] = ble_data.data[4];
                        
                        ota_data.size = getIntBy4Bytes(&ble_data.data[5]);
                        ota_data.len = ble_data.data[9];
                        ota_data.bagnum = getIntBy4Bytes(&ble_data.data[10]);
                        
                        getVersion(&(data[1]));
/*
                        if((data[1] == ota_data.ver[0]) && (data[2] == ota_data.ver[1]) && (data[3] == ota_data.ver[2]) && data[4] == ota_data.ver[3])
                        {
                            data[0] = 0x02;
                            ble_protocol_send(data, sizeof(data), 0x13);
                            memset(&ota_data,0,sizeof(ota_data));
                            break;
                        }
*/                        
                        data[0] = 0x01;
                        ble_protocol_send(data, sizeof(data), 0x13);
                        
                         if(0x01 == ota_data.type)//蓝牙升级文件接收
                          {
                              flash_addr = BT_FLASH_BASE;
                              PamBuffer.sys_param.ble_update_size = 0;
                              write_param();
                              mcu_recv = 1;
                          }
                          else if(0x02 == ota_data.type)//mcu升级文件接收
                          {
                              flash_addr = CODE_FLASH_BASE;
                              mcu_recv = 1;
                          }
                          else if(0x03 == ota_data.type)//模组升级文件接收
                          {
                              break;
                          }
                          else
                          {
                              break;
                          }
                        break;
                      }
                    case 0x14://蓝牙OTA传输数据响应
                      {
                              uint32_t bagnum = 0;
                              uint8_t len = 0;
                              int res = 1;
                              uint8_t response[5] = {0};
                              uint8_t data[128] = {0};
                              bagnum = getIntBy4Bytes(&ble_data.data[0]);
//                              m_printf("-------------------> bagnum = %d\r\n",bagnum);
                              if(bagnum == 0)
                              {
                                  m_printf("bag num = 0 error\r\n");
                                  response[0] = 0x03;
                                  memcpy(&response[1],&ble_data.data[0],4);
                                  ble_protocol_send(response, sizeof(response), 0x15);
                                  ble_uart_recv = 0;
                                  mcu_recv = 0;
                                  break;
                              }
                              
                              len = ble_data.data[4];
                              
                              if(bagnum == ota_data.bagnum )//接收完毕
                              {
                                  len = 128;
                              }
                              
                              for(int i = 0 ; i < len ; i++)
                              {
                                  data[i] = ble_data.data[len + 4 - i];
                              }                            
                              
                              if(SpiFlash_bankcheck(flash_addr) == 1)
                              {
                                   SpiFlash_WEN();
                                   res = SpiFlash_erase(flash_addr);
                                   SpiFlash_WIP();
                                   if(res == 1)
                                   {}
                                   else
                                   {
                                    	m_printf("erase error\r\n");
                                        response[0] = 0x04;
                                        memcpy(&response[1],&ble_data.data[0],4);
                                        ble_protocol_send(response, sizeof(response), 0x015);
                                        ble_uart_recv = 0;
                                        mcu_recv = 0;
                                    	break;
                                   }
                              }
                              
                              if (write_btflash(data, flash_addr, len) == 0)
                              {
                                  flash_addr += len;
                                  response[0] = 0x01;
                                  memcpy(&response[1],&ble_data.data[0],4);
                                  ble_protocol_send(response, sizeof(response), 0x015);
                              }
                              else
                              {
                                  if (write_btflash(data, flash_addr, len) == 0)
                                  {
                                      flash_addr += len;
                                      response[0] = 0x01;
                                      memcpy(&response[1],&ble_data.data[0],4);
                                      ble_protocol_send(response, sizeof(response), 0x015);
                                  }
                                  else
                                  {
                                      m_printf("write error\r\n");
                                      response[0] = 0x04;
                                      memcpy(&response[1],&ble_data.data[0],4);
                                      ble_protocol_send(response, sizeof(response), 0x015);
                                      ble_uart_recv = 0;
                                      mcu_recv = 0;
                                      break;
                                  }
                              }
                              
                              if(bagnum == ota_data.bagnum )//接收完毕
                              {
                                  response[0] = 0x01;
                                  ble_protocol_send(response, 1, 0x16);
                                  m_printf("receive file ok!!\r\n");
                                 
                                  if(0x01 == ota_data.type)
                                  {
                                      ble_ota_update(flash_addr);
                                      break;
                                  }
                                  else if(0x02 == ota_data.type)
                                  {
                                      PamBuffer.sys_param.bootparam = 0xAA55AA01;
                                      write_param();
                                      sys_sleep_ms(1000);
                                      sys_reset();
                                      break;
                                  }
                              }
                          
                        
                          break;
                      }
                    case 0x17:
			//SBOX基本信息请求
				if(0x01 == ble_data.data[0])
				{
                                    //获取基本信息
                                    // 将基本信息塞到 message
                                    uint8_t message[201];
                                    message[0] = 0x01;
                                    ble_protocol_send(message, sizeof(message), 0x18);
				}
				else if(0x02 == ble_data.data[0])
				{
					//获取其他信息
                                      // 将其它信息塞到 message
                                      uint8_t message[201];
                                      message[0] = 0x02;
                                      ble_protocol_send(message, sizeof(message), 0x18);
				}
				break;
                    default:
                      break;
                }
                
#endif		
	}
        }
}

extern uint8_t update_flag;
void spp_protocol_send(uint8_t *data, uint8_t len)
{
#if 0
	BT_UART_SEND(data, len);
#else

        uint8_t send_paket[180]= {0};//限制入参len160  AT#SG
        uint8_t ble_lenth[4] = {0};

        ble_lenth[0] = (len)/100 + 0x30;
        ble_lenth[1] = (((len)/10)%10) + 0x30;
        ble_lenth[2] = ((len)%10) + 0x30;
//        m_printf("\nBT_SEND len[%s]\r\n",ble_lenth);

        send_paket[0] = 'A';
		send_paket[1] = 'T';
		send_paket[2] = '#';
		send_paket[3] = 'S';
		send_paket[4] = 'G';
        send_paket[5] = ble_lenth[0];
		send_paket[6] = ble_lenth[1];
		send_paket[7] = ble_lenth[2];
        send_paket[8] = ',';
        //memcpy(&(send_paket[9]), data, len);
        for(int i = 0; i < len; i++)
        {
          send_paket[9 + i] = data[i];
        }

        send_paket[len+9] = 0x0D;//'/r'
        send_paket[len+10] = 0x0A;//'/n'

        if(update_flag != 1)
        {
        	BT_UART_SEND(send_paket, len + 11);
        }

        extern uint32_t Downlink_data4;
		Downlink_data4+=len;

//	m_printf("\nBT_SEND[%s]\r\n",send_paket);

#endif
}


extern xQueueHandle BT_UPQUE;
uint8_t irqbuf[USB_RESPONSE_MAX_SIZE + 2] = {0};
void Ble_update(void)
{
      int ret = 0;
      UBaseType_t uxPriority;
      g_callback = display;
      memset(irqbuf,0,USB_RESPONSE_MAX_SIZE);


    while (1)
    {

          if(xQueueReceive(BT_UPQUE, irqbuf, 1))
          {
        	  if(ble_print_flage==1)
        	  {
        	      Debug_Printf(PRINT_LEVEL_LOG,"\n------>UPQUERECEIVE:\r\n" );


//        	      Debug_Printf(PRINT_LEVEL_LOG,"\n***DLC10_rcv[len%d]:\n", spplen);
					for(int i=0;i<66;i++)
					{
						{
							Debug_Printf(PRINT_LEVEL_LOG,"%02x ",irqbuf[i]);
						}
					}
					Debug_Printf(PRINT_LEVEL_LOG,"\r\n");
        	  }

              hid_response_msg_t *rsp = (hid_response_msg_t *)irqbuf;
              if(rsp->report_id != HID_REPORTID_UPGRADE_RESPONSE)
              {
                  Debug_Printf(PRINT_LEVEL_LOG,"!!!!report_id != HID_REPORTID_UPGRADE_RESPONSE!!!!\n");
				  memset(irqbuf, 0, INTR_LENGTH);
				  do_exit = 1;
              }

              handle_data_rsp(rsp);

              ret = UpgradeSMHandleMsg(rsp);

              if(smGetState() == UPGRADE_STATE_READY)
              {

                  vTaskDelay(30);
                  smStart();
              }
              if(smGetState() ==  UPGRADE_STATE_ERRORWARN_IND)
              {
                ret = UPGRADE_ERROR_DEVICE_ERROR_IND;
              }

              if(smGetState() == UPGRADE_STATE_TRANSFER_COMPLETE_IND)
              {

                  vTaskDelay(12000 / portTICK_PERIOD_MS);
                  upgradeConnected = 0;
                  smStart();
              }

              if(ret >= 0)
              {
                  ret = UPGRADE_SUCCESS;
              }
              else
              {

                  do_exit = 1;
              }
              memset(irqbuf, 0, INTR_LENGTH);
        }

        if(do_exit)
        {
        	if(g_percent != 100)
        	{
        		if(PamBuffer.Btvalid == 0xB)
        		{
        			PamBuffer.Btvalid = 0x00;
        		}
        		else
        		{
        			PamBuffer.Btvalid = 0x0A;
        		}
        	}
        	else
        	{
        		PamBuffer.Btvalid = 0x03;
        	}
        	  write_param();
          m_printf("do_exit!\r\n");
          update_flag = 0;
          smEnd();

            //重启蓝牙
            PowerCtrlX(BT_PWR_EN,OFF);
            vTaskDelay(1300UL);
            PowerCtrlX(BT_PWR_EN,ON);

          m_printf("reset_bt ok!\r\n");
          break;
        }
        vTaskDelay(20UL);
    }
}

void bt_uart_ota(uint32_t size)
{

	    PamBuffer.sys_param.ble_update_size = size;
        m_printf("ble_update_size(%d)\r\n",PamBuffer.sys_param.ble_update_size);
//	    WriteIntWorkFlash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
	    write_param();
	    sys_sleep_ms(1000);
	    BT_UART_SEND("AT#DP\r\n",sizeof("AT#DP\r\n"));
	    return;

}



