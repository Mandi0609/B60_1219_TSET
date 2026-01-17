#include <FreeRTOS.h>
#include "mux.h"
#include "mux_public.h"
#include <task.h>
#include <queue.h>
#include "global.h"
#include "stdlib.h"
#include "semphr.h"
//#include "../midware/ble/ble.h"
#include "../midware/tt/scm.h"
#include "at.h"
#include "../midware/cfg/cfg_para.h"
#include "../app/bluetooth/ble_protocol.h"

#define MUX_START_CMD  "AT+CMUX=0,0,5,1600\r\n"

/**********************
**0---> 车机（默认）
**1--->  APP
*********************/
bool muxorcar_select = 1;   //选择PCM走车机还是APP

APP_STATUE app_state;
bool NowIsCallMustCloseDebugPrintf = false;   //拨打电话时关闭AT指令的解析打印，以免打印过多眼花
bool AppOpenDebugPrintf = false;              //APP联调时，(mux)debug总开关 20231215用于调试已默认开启，记得关闭  2024.1.22必须关,否则 MCU 会挂

extern void ble_protocol_send1(uint8_t *data, uint8_t len);
extern xQueueHandle SCMCmdQueue;
extern bool open_mux_ok;
extern void BT_UART_SEND(const char *buf, int len);
static void UartMuxDataReq(unsigned char *pUartSndBuff, unsigned short usUartLen);
//static void SendUihFcONCommond();
static void SendUihServiceNegCommond();
static void SendUihRTRONCommond();

//??? 这些全局变量都是什么作用？
static ST_MUX_MNG           g_MuxDlcMng;            //dlc管理
static ST_MUX_FRAME_MNG     g_MuxFrameMng;
//static ST_RETRANSMIT_BUFF   g_MuxRetranBuffer;
//static ST_URAT_BUFF         g_UartBuffer;			// UART接收缓冲区

/*
*为当前要操作的 DLC 设置固定状态： DLC链路建立，可以传输数据
*我也不知道为什么，后续所有的数据发送（调用该函数 UihFrameCreate() ）都是通道 1，但这并不影响操作，MCU仅仅是作为中转站
*APP给的数据都是封包好的，我只管转发就行，故不用担心使用那个通道，只管通道 1 的 AT 发送即可
*/
void set_g_MuxDlcMng(int data)
{
  g_MuxDlcMng.Dlc0.ucFlowId = MUX_FLOW_NONE;
  g_MuxDlcMng.Dlc[data].ucStatus = MUX_STATUS_CONNECTED;
}

/*
*设置当前要操作的是哪个 DLC
*/
void set_mux_mng(int data)
{
  g_MuxDlcMng.ucDlciIndex = data;
}

/*
*由于未按照标准的 MUX 走，故此处需要将 Dlc0 的状态置为 3
*也就是 #define MUX_STATUS_CONNECTED   3    DLC链路建立，可以传输数据
*/
void set_dlc0_statues()
{
  g_MuxDlcMng.Dlc0.ucStatus = 3;
}

/* add for add <cr> */
static char g_ADD_CR = 0;				// 用于表示AT中末尾是否经过处理增加了0x0D字节  //not use


/*
*此处的锁好像没啥意义，但不想删了，先放在这里
*/
//xSemaphoreHandle MUX_MUTEX, BLE_MUTEX;
//void Mux_InitSemaphore()
//{
//    BLE_MUTEX = xSemaphoreCreateMutex();
//    MUX_MUTEX = xSemaphoreCreateMutex();
//}
//
//void pthread_mutex_lock()
//{
//    xSemaphoreTakeRecursive(MUX_MUTEX, portMAX_DELAY);
//}
//
//void pthread_mutex_unlock()
//{
//    xSemaphoreGiveRecursive(MUX_MUTEX);
//}
//
//void ble_pthread_mutex_lock()
//{
//    xSemaphoreTakeRecursive(BLE_MUTEX, portMAX_DELAY);
//}
//
//void ble_pthread_mutex_unlock()
//{
//    xSemaphoreGiveRecursive(BLE_MUTEX);
//}

/*******************************************
* 函数功能：组建Mux启动AT指令并发送
*******************************************/
void AtMuxStartReq()
{
    /* AT+CMUX=0,0,5,500 */
    unsigned char i;
    //char *pAtCmux = NULL;

    Debug_Printf(PRINT_LEVEL_DEBUG, "Function AtMuxStartReq\r\n");

    //pAtCmux = (char *)MuxMalloc(18 + 1);                                         /* At commond length          */
    //MuxMemCopy(pAtCmux, "AT+CMUX=0,0,5,1600\r", 19);
    for (i = 0; i < MUX_DLC_NUM; i++)
    {
        g_MuxDlcMng.Dlc[i].ParaInfo.ucDlci = i + 1;                          /* 通道号                      */
        g_MuxDlcMng.Dlc[i].ParaInfo.ucT1 = 10;                               /* default value is 10 (100ms) */
        g_MuxDlcMng.Dlc[i].ParaInfo.usN1 = 1600;                             /* maximum frame size 1600B     */
        g_MuxDlcMng.Dlc[i].ParaInfo.ucT2 = 30;                               /* default value is 30 (300ms) */
        g_MuxDlcMng.Dlc[i].ParaInfo.ucN2 = MUX_MAX_NUM_OF_RETRANS;           /* maximum number of re-transmissions(default value)*/
    }

    g_MuxFrameMng.FrameBuff.usBuffLen = 1600 * 2;
#if 1 //是否开mux
    g_MuxFrameMng.FrameBuff.pRcvData = MuxMalloc(g_MuxFrameMng.FrameBuff.usBuffLen);
#else
    g_MuxFrameMng.FrameBuff.pRcvData = NULL;
#endif
    g_MuxDlcMng.Dlc0.ucFlowId = MUX_FLOW_START_UP;

    //Debug_Printf(PRINT_LEVEL_LOG, "Mux start: AT+CMUX=0,0,5,1600\r");
    //UartMuxDataReq(pAtCmux, 18 + 1);
    //SCM_UART_SEND("AT+CMUX=0,0,5,1600\r\n", sizeof("AT+CMUX=0,0,5,1600\r\n"));
    //MuxFree(pAtCmux);
    return;
}

/*******************************************
* 函数功能：区分信息类型（AT指令、数据、语音、传真等），发送给RIL（这里修改为发送到指定的地方）
*******************************************/
static void SendDatatoRil()
{
    unsigned short usLen = g_MuxFrameMng.FrameInfo.UihInfo.usLen;

    //Debug_Printf(PRINT_LEVEL_DEBUG, "Function SendDatatoRil, ucDlciIndex = %d, ucService = %d\r\n", g_MuxDlcMng.ucDlciIndex, g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ucService);

    /* add for AT ECHO DISPLAY */
    if(usLen <= 1)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "AT ECHO DISPLAY!\r\n");
        return;
    }

    if(MUX_SERV_VOICE != g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ucService)
    //if (MUX_SERV_AT == g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ucService)
    {
        /* AT命令不做发送逻辑判断，直接发送 */
        //AtMuxDataInd(g_MuxFrameMng.FrameInfo.UihInfo.pData, usLen); /*kcy*///屏蔽，使用 mux 接口发送，如下
        at_handler_from_port(g_MuxFrameMng.FrameInfo.UihInfo.pData, usLen);
        //Debug_Printf(PRINT_LEVEL_LOG, "%x %x %x %x %x %x %x %x %x %x %x\r\n",g_MuxFrameMng.FrameInfo.UihInfo.pData[0], g_MuxFrameMng.FrameInfo.UihInfo.pData[1], g_MuxFrameMng.FrameInfo.UihInfo.pData[2], g_MuxFrameMng.FrameInfo.UihInfo.pData[3], g_MuxFrameMng.FrameInfo.UihInfo.pData[4], g_MuxFrameMng.FrameInfo.UihInfo.pData[5], g_MuxFrameMng.FrameInfo.UihInfo.pData[6], g_MuxFrameMng.FrameInfo.UihInfo.pData[7], g_MuxFrameMng.FrameInfo.UihInfo.pData[8], g_MuxFrameMng.FrameInfo.UihInfo.pData[9], g_MuxFrameMng.FrameInfo.UihInfo.pData[10]);
//        if(strncmp(&g_MuxFrameMng.FrameInfo.UihInfo.pData[2], "^DSCI: 1,0,6,", strlen("^DSCI: 1,0,6,")) == 0)  //前两位是 od oa, 从第二位开始解析  //strncmp(&g_MuxFrameMng.FrameInfo.UihInfo.pData[2], "^CEND", strlen("^CEND")) == 0 ||
//        {
//            NowIsCallMustCloseDebugPrintf = false;
//            Debug_Printf(PRINT_LEVEL_LOG,"call down...\r\n");
//        }
//
//        //拨号中
//        if(strncmp(&g_MuxFrameMng.FrameInfo.UihInfo.pData[2], "^DSCI: 1,0,2,", strlen("^DSCI: 1,0,2,")) == 0)  //前两位是 od oa, 从第二位开始解析  //strncmp(&g_MuxFrameMng.FrameInfo.UihInfo.pData[2], "^CEND", strlen("^CEND")) == 0 ||
//        {
//            NowIsCallMustCloseDebugPrintf = true;
//            Debug_Printf(PRINT_LEVEL_LOG,"current ^DSCI: 1,0,2,\r\n");
//        }

        //if(!NowIsCallMustCloseDebugPrintf && AppOpenDebugPrintf)
        if(AppOpenDebugPrintf)
        {
            Debug_Printf(PRINT_LEVEL_LOG, "recv at data : %s\r\n", g_MuxFrameMng.FrameInfo.UihInfo.pData);
            Debug_Printf(PRINT_LEVEL_LOG, "------------- recv end -------------\r\n\r\n");
        }
        g_MuxFrameMng.FrameInfo.UihInfo.pData = NULL;  /*kcy add 20231215,若出问题，记得注释掉这行*/
    }

    return;
}

/*******************************************
* 函数功能：依据当前状态，进行后续流程处理
*******************************************/
static void FlowProcessfuncs()
{
    //ST_URAT_MSG *pStTmp = NULL;

    Debug_Printf(PRINT_LEVEL_DEBUG, "Function FlowProcessfuncs,id=%d,%d\r\n",g_MuxDlcMng.Dlc0.ucFlowId,g_MuxDlcMng.Dlc0.ucDlciFlowOver);                    /* trace output               */

	// 依据当前的流程ID来判别后续操作，gxw
    switch (g_MuxDlcMng.Dlc0.ucFlowId)
    {
    case MUX_FLOW_TEST:
        //SendUihTestCommond();
        break;
   case MUX_FLOW_NONE:
       Debug_Printf(PRINT_LEVEL_DEBUG, "TTL_FlowProcessfuncs,id=%d,%d\r\n",
                                g_MuxDlcMng.Dlc0.ucDlciFlowOver,
                                g_MuxDlcMng.Dlc[g_MuxDlcMng.Dlc0.ucDlciFlowOver - 1].ucFlowId
                                );

        switch (g_MuxDlcMng.Dlc[g_MuxDlcMng.Dlc0.ucDlciFlowOver - 1].ucFlowId)
        {
        case MUX_FLOW_DLC_ESTABLISH :
//            if (MUX_DLC_AT_1 == g_MuxDlcMng.Dlc0.ucDlciFlowOver)
//            {
//                SendUihFcONCommond();
//            }
            //SendSABMFrame();
            break;
        case MUX_FLOW_SERVICE_NEGOTIATION:
            //SendUihServiceNegCommond();
            break;
        case MUX_FLOW_APL_FC_ON :
            //SendUihRTRONCommond();
            break;
        case MUX_FLOW_RECEIVE_DATA_FROM_UART :				//??? 抗干扰主要在这个分支？
            SendDatatoRil();
            break;
        default:
            break;
        }
    default:
        break;
    }
    return;
}

/*******************************************
* 函数功能：将信息通过UART口发送出去
* 函数参数：pUartSndBuff-待发送数据；
*  	     usUartLen-待发送数据长度
*******************************************/
static void UartMuxDataReq(unsigned char *pUartSndBuff, unsigned short usUartLen)
{
    unsigned short  SendLen = 0;		// 每次实际发送的字节数
    //unsigned short  SendOffset = 0;		// 用于统计已完成发送的字节数
    //int i;
//    char *pCharstring = NULL;
//
//	// 将待发送的十六进制数据转换成为字符串
//    pCharstring = MuxHex2Char(pUartSndBuff, usUartLen);
//    Debug_Printf(PRINT_LEVEL_LOG, "Uart send data%d:%s\r\n", usUartLen, pCharstring);
//    MuxFree(pCharstring);

//    pthread_mutex_lock();
    SCM_UART_SEND(pUartSndBuff, usUartLen);
    if(2==at_log)
    {
    	m_printf("\n------>send_to_scm[%d]:\r\n",usUartLen );
		for(int i=0;i<usUartLen;i++)
		{
			{
				m_printf("%02x ",pUartSndBuff[i]);
			}
		}
		m_printf("\n\n");
    }
//    pthread_mutex_unlock();

    return;
}

/*******************************************
*函数功能；将给出的信息按照格式要求做成Frame帧并完成发送
*函数参数：pBuffer-待发送信息
*          usBufferLen-待发送信息长度
*******************************************/
void UihFrameCreate(char *pBuffer, unsigned short usBufferLen)
{
    unsigned short usFrameLen = 0;                      /* 发送帧长度 */
    unsigned char  *pDataFrame = NULL;                  /* 帧的数据 */
    unsigned char  ucFcs = 0;                           /* 校验位 */
    unsigned char  i = 0;
    unsigned char  n = 0;                               /* 发送帧的个数 */
    unsigned char  *pUihData = NULL;

    Debug_Printf(PRINT_LEVEL_DEBUG, "Function UihFrameCreate\r\n");

    if ((0 == usBufferLen) || (NULL == pBuffer))
    {/* 收到的数据为空 */
        Debug_Printf(PRINT_LEVEL_DEBUG, "data of pBuffer is empty Or usBufferLen is 0\r\n");
        return;
    }

	// 判别需要分成几个Frame来进行发送
    /* 1byte Length Indicator */
    if (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.usN1 <= (MUX_MAX_LENGTH_INDICATOR + 6))
    {
        /* Frame length(Length Indicator 1 Oct) without Information */
        n = (usBufferLen - 1) / (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.usN1 - 6) + 1;
    }
    /* 2byte Length Indicator */
    else
    {
        /* Frame length(Length Indicator 2 Oct) without Information */
        n = (usBufferLen - 1) / (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.usN1 - 7) + 1;
    }

    /* 做n次FRAME，并发送 */
    for (i = 0; i < n; i++)
    {
        /* 帧长度为N1时 */
        if (i < (n - 1))
        {
            usFrameLen = g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.usN1;
            if (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.usN1 <= (MUX_MAX_LENGTH_INDICATOR + 6))
            {
                usBufferLen   = usBufferLen - (usFrameLen - 6);
                pUihData   = &pBuffer[i * (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.usN1 - 6)];
            }
            else
            {
                usBufferLen   = usBufferLen - (usFrameLen - 7);
                pUihData   = &pBuffer[i * (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.usN1 - 7)];
            }
        }
        /* 帧长度小于N1时 */
        else
        {
            if(usBufferLen <= MUX_MAX_LENGTH_INDICATOR)
            {
                usFrameLen = usBufferLen + 6;
                if (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.usN1 <= (MUX_MAX_LENGTH_INDICATOR + 6))
                {
                    //usFrameLen = usBufferLen + 6;
                    pUihData   = &pBuffer[i * (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.usN1 - 6)];
                }
                else
                {
                    //usFrameLen = usBufferLen + 7;
                    pUihData   = &pBuffer[i * (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.usN1 - 7)];
                }
            }
            else
            {
                usFrameLen = usBufferLen + 7;
                pUihData   = &pBuffer[i * (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.usN1 - 7)];
            }
        }
        pDataFrame =(unsigned char *)MuxMalloc((unsigned long)usFrameLen);
        /* 做成FRAME */
        pDataFrame[0]  = MUX_FLAG_SEQUENCE_FIELD;                                            /* Flag Sequence Field(0xF9) */
        pDataFrame[1]  = 0x01 | (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.ucDlci << 2);/* Address Field (EA=1 CR=0 DLCI = g_MuxDlcMng.ucDlciIndex) */
        //pDataFrame[1]  = 0x03 | (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.ucDlci << 2);
        pDataFrame[2]  = MUX_UIH_FRAME;                                                      /* Control Field (UIH Frame F=0) */
        /* 1byte Length Indicator */
        if (usFrameLen <= (MUX_MAX_LENGTH_INDICATOR + 6))
        {
            pDataFrame[3]  = 0x01 | ((usFrameLen - 6) << 1) ;           /* Length Field (EA=1) */
            ucFcs          = SenderCreateFcs(3, &pDataFrame[1]);
            MuxMemCopy(&pDataFrame[4], pUihData, (usFrameLen - 6));		// 将要发送的数据拷贝的Frame中去
        }
        /* 2byte Length Indicator */
        else
        {
            pDataFrame[3]  = ((usFrameLen - 7) << 1) & 0xFE;            /* Length Field (EA=0) */
            pDataFrame[4]  = (usFrameLen - 7) >> 7;
            ucFcs          = SenderCreateFcs(4, &pDataFrame[1]);
            MuxMemCopy(&pDataFrame[5], pUihData, (usFrameLen - 7));
        }
        pDataFrame[usFrameLen - 2] = ucFcs;                                                   /* FCS */
        pDataFrame[usFrameLen - 1] = MUX_FLAG_SEQUENCE_FIELD;                                 /* Flag Sequence Field(0xF9) */
        /* 发送 */
        Debug_Printf(PRINT_LEVEL_DEBUG, "send a Frame whose length is %d to uart\r\n", usFrameLen);
        UartMuxDataReq(pDataFrame, usFrameLen);
        MuxFree((char*)pDataFrame);
    }

    return;
}

extern void ble_protocol_send_spp(uint8_t *data, uint8_t len);
extern void ble_protocol_send_new(uint8_t *data, uint8_t len);
extern TickType_t SCM_TIME_START;
/*******************************************
* 函数功能：将g_MuxFrameMng.MsgRcv.pData中Mux接收到的数据与g_MuxFrameMng.FrameBuff.pRcvData中的数据进行合并
* 			 解析处理，如果能够找到整帧，则放入到g_MuxFrameMng.FrameBuff.pFrameData中待后续处理
*******************************************/
static unsigned char GetFrameFromDataStream()
{
    unsigned char   *pData = NULL;
    unsigned char   *pTmpFrame = NULL;     /* 截取收到的数据 */
    unsigned char   *pMsg = NULL;
    unsigned short  i, j, usLen;

    Debug_Printf(3, "Function GetFrameFromDataStream\r\n");

    /* 截取最大buff长的数据 */
    if (NULL != g_MuxFrameMng.MsgRcv.pData)
    {
        /* 截取最大buff长的数据 */
		// 通过比较剩余空间与所接收信息的长度，计算usLen值，记录FrameBuff中所能容纳的数据，by gxw
        if ((g_MuxFrameMng.FrameBuff.usBuffLen - g_MuxFrameMng.FrameBuff.usRcvDataLen) < g_MuxFrameMng.MsgRcv.usLen)
        {
            usLen = g_MuxFrameMng.FrameBuff.usBuffLen - g_MuxFrameMng.FrameBuff.usRcvDataLen;
        }
        else
        {
            usLen = g_MuxFrameMng.MsgRcv.usLen;
        }

        /* 本次接收到的数据，连接到已经保存的之后，FrameBuff变量 */
        MuxMemCopy(g_MuxFrameMng.FrameBuff.pRcvData + g_MuxFrameMng.FrameBuff.usRcvDataLen, g_MuxFrameMng.MsgRcv.pData, usLen);
        g_MuxFrameMng.FrameBuff.usRcvDataLen += usLen;

        /* buff装不下的数据继续放在g_MuxFrameMng.MsgRcv里 */
        g_MuxFrameMng.MsgRcv.usLen -= usLen;
        if (0 != g_MuxFrameMng.MsgRcv.usLen)
        {
            /*kcy*///缓存区不足时，单独开一个仅供本次数据大小的空间，用于存储；
            /*kcy*///再将缓存区清空，将单独开辟的区域数据放到清空后的缓存区内
            pMsg = MuxMalloc(g_MuxFrameMng.MsgRcv.usLen);
            MuxMemCopy(pMsg, g_MuxFrameMng.MsgRcv.pData + usLen, g_MuxFrameMng.MsgRcv.usLen);
            MuxFree((void*)g_MuxFrameMng.MsgRcv.pData);
            g_MuxFrameMng.MsgRcv.pData = pMsg;
        }
        else
        {
            //正常情况为 0;
            MuxFree(g_MuxFrameMng.MsgRcv.pData);
            g_MuxFrameMng.MsgRcv.pData = NULL;
        }
    }

    pTmpFrame = g_MuxFrameMng.FrameBuff.pRcvData;

    for (i = 0; i < g_MuxFrameMng.FrameBuff.usRcvDataLen; i++)
    {
        /* 找出frame的起始标记 */
        if (MUX_FLAG_SEQUENCE_FIELD == pTmpFrame[i])
        {
            break;
        }
    }

    /*kcy*///由于是使用的消息队列，每一次的数据均是一帧F9 9F,故以下均注释
//#if 1
    /* 没有找到frame的起始标记 */
	// 在没有找到frame帧起始标记的情况下，对frame中的内容进行清空丢弃，gxw
    if (i == g_MuxFrameMng.FrameBuff.usRcvDataLen)
    {
        /* 清空pRcvData */
        if ((NULL != pTmpFrame) && (0 != g_MuxFrameMng.FrameBuff.usRcvDataLen))
        {
//            Debug_Printf(PRINT_LEVEL_LOG, "Not frame!. discard data len:%d\r\n", g_MuxFrameMng.FrameBuff.usRcvDataLen);
            //ble_protocol_send1(pTmpFrame, 100);
            MuxMemSet(pTmpFrame, 0, g_MuxFrameMng.FrameBuff.usRcvDataLen);
        }
        g_MuxFrameMng.FrameBuff.usRcvDataLen = 0;

        /* pMsg中如有截取的数据，再做一遍GetFrameFromDataStream */
        if (NULL != g_MuxFrameMng.MsgRcv.pData)
        {
            Debug_Printf(PRINT_LEVEL_LOG, "Function GetFrameFromDataStream finish\r\n");
            return (MUX_CONTINUE);
        }
        else
        {
            return (MUX_FALSE);
        }
    }

	// 已经找到了frame的起始标记的情况，by gxw
    /* frame的起始标记后小于一个frame的最小长度5个字节 */
    if (5 > (g_MuxFrameMng.FrameBuff.usRcvDataLen - i))
    {
        /* 起始标记前面有无效数据则将无效数据进行清除 */
        if (0 != i)
        {
            pData = MuxMalloc(g_MuxFrameMng.FrameBuff.usRcvDataLen - i);
            /* 起始标记指针存入pData，丢弃pData前的数据 */
            MuxMemCopy(pData, pTmpFrame + i, g_MuxFrameMng.FrameBuff.usRcvDataLen - i);
            MuxMemSet(pTmpFrame, 0, g_MuxFrameMng.FrameBuff.usRcvDataLen);
            MuxMemCopy(pTmpFrame, pData, g_MuxFrameMng.FrameBuff.usRcvDataLen - i);
            g_MuxFrameMng.FrameBuff.usRcvDataLen -= i;

            MuxFree((void*)pData);
            Debug_Printf(PRINT_LEVEL_LOG, "discard data before F9!. len:%d\r\n", i);
        }

        /* pMsg中如有截取的数据，再做一遍GetFrameFromDataStream */
        if (NULL != g_MuxFrameMng.MsgRcv.pData)
        {
            return (MUX_CONTINUE);
        }
        else
        {
            return (MUX_FALSE);
        }
    }
//#endif
	// 找到frame帧的起始位置，并且长度不小于5的情况下，通过帧信息的内容获取Frame帧应具有的长度,gxw
    /* 判断Length Indicator字节没有E/A */
    if (1 == (0x01 & pTmpFrame[i + 3]))
    {
        /* 向FrameInfo中更新长度 */
        g_MuxFrameMng.FrameInfo.usLength = pTmpFrame[i + 3];
        /* 去掉E/A占的bit位 */
        usLen = g_MuxFrameMng.FrameInfo.usLength >> 1;
        /* 加上Address Control Length FCS所占的4字节，即除去起始终了标志的长度 */
        usLen += 4;
    }
    else
    {
        /* Length用两字节表示时，向FrameInfo中更新长度 */
        g_MuxFrameMng.FrameInfo.usLength = pTmpFrame[i + 4];
        g_MuxFrameMng.FrameInfo.usLength <<= 8;
        g_MuxFrameMng.FrameInfo.usLength |= pTmpFrame[i + 3];
        /* 去掉E/A占的bit位 */
        usLen = g_MuxFrameMng.FrameInfo.usLength >> 1;
        /* 加上Address Control Length FCS所占的5字节，即除去起始终了标志的长度 */
        usLen += 5;
    }

    /* 一个Frame占的所有字节是不是都在FrameBuff中，2表示FCS Flag */
    if (g_MuxFrameMng.FrameBuff.usRcvDataLen < (i + usLen + 2))			// 当FrameBuff中收到的字节数还不足帧长度情况，gxw
    {
        /* 起始标记前面有无效数据 */
        if (0 != i)
        {
            //ble_protocol_send1(pTmpFrame, 100);
            pData = MuxMalloc(g_MuxFrameMng.FrameBuff.usRcvDataLen - i);
            /* 起始标记指针存入pData，丢弃pData前的数据 */
            MuxMemCopy(pData, pTmpFrame + i, g_MuxFrameMng.FrameBuff.usRcvDataLen - i);
            MuxMemSet(pTmpFrame, 0, g_MuxFrameMng.FrameBuff.usRcvDataLen);
            MuxMemCopy(pTmpFrame, pData, g_MuxFrameMng.FrameBuff.usRcvDataLen - i);
            g_MuxFrameMng.FrameBuff.usRcvDataLen -= i;

            MuxFree((void*)pData);
            Debug_Printf(PRINT_LEVEL_LOG, "discard data before F9!. len:%d\r\n", i);
        }
		// 起始标识前并无无用字符的情况，目前所收内容已达buff最大长度，但还不足整帧长度情况，gxw
        /* usDataLen已经是最大buff长 */
        else if (g_MuxFrameMng.FrameBuff.usRcvDataLen == g_MuxFrameMng.FrameBuff.usBuffLen)
        {
            Debug_Printf(PRINT_LEVEL_LOG, "USB data overflow!. discard data len:%d\r\n", g_MuxFrameMng.FrameBuff.usRcvDataLen);
            /* 解不出，丢弃这段数据 */
            g_MuxFrameMng.FrameBuff.usRcvDataLen = 0;
        }
        else
        {
        }

        /* pMsg中如有截取的数据，再做一遍GetFrameFromDataStream */
        if (NULL != g_MuxFrameMng.MsgRcv.pData)
        {
            return (MUX_CONTINUE);
        }
        else
        {
            return (MUX_FALSE);
        }
    }

	// 以下为整帧已全部在buff内的情况
    /* frame的终了标记与长度指示的不一致 */
    if (MUX_FLAG_SEQUENCE_FIELD != pTmpFrame[i + usLen + 1])
    {
    	// 向后找frame终了标记的位置，gxw
        /* 找出frame的终了标记 */
        for (j = i + 1; j < g_MuxFrameMng.FrameBuff.usRcvDataLen; j++)
        {
            if (MUX_FLAG_SEQUENCE_FIELD == pTmpFrame[j])
            {
                break;
            }
        }
        /* 终了标记没找到 */
		// 没有找到终了标记，丢弃此帧数据
        if (j == g_MuxFrameMng.FrameBuff.usRcvDataLen)
        {
            /* 清空FrameBuff.pRcvData */
            MuxMemSet(pTmpFrame, 0, g_MuxFrameMng.FrameBuff.usRcvDataLen);
            g_MuxFrameMng.FrameBuff.usRcvDataLen = 0;
            Debug_Printf(PRINT_LEVEL_LOG, "no F9 match!. discard all data, len:%d\r\n", g_MuxFrameMng.FrameBuff.usRcvDataLen);

            /* pMsg中如有截取的数据，再做一遍GetFrameFromDataStream */
            if (NULL != g_MuxFrameMng.MsgRcv.pData)
            {
                return (MUX_CONTINUE);
            }
            else
            {
                return (MUX_FALSE);
            }
        }

        /* 终了标记找到了，丢弃此段frame  */
		// 由于终了标记位置与帧长度指示不一致，丢弃此帧信息
        Debug_Printf(PRINT_LEVEL_LOG, "no F9 match!. discard data before next F9, len:%d\r\n", j);
        g_MuxFrameMng.FrameBuff.usRcvDataLen -= j;
        pData = MuxMalloc(g_MuxFrameMng.FrameBuff.usRcvDataLen);
        /* 终了标记指针存入pData，丢弃pData前的数据 */
        MuxMemCopy(pData, pTmpFrame + j, g_MuxFrameMng.FrameBuff.usRcvDataLen);
        MuxMemSet(pTmpFrame, 0, g_MuxFrameMng.FrameBuff.usRcvDataLen + j);
        MuxMemCopy(pTmpFrame, pData, g_MuxFrameMng.FrameBuff.usRcvDataLen);
        MuxFree((void*)pData);
        return (MUX_CONTINUE);
    }

    /* frame终了标记与记录的长度一致 */
    /* 除去起始终了标志的长度给usFrameLen */
    g_MuxFrameMng.FrameBuff.usFrameDataLen  = usLen;
    g_MuxFrameMng.FrameBuff.pFrameData = MuxMalloc(g_MuxFrameMng.FrameBuff.usFrameDataLen);

    /* pFrameData中仅存放一个frame帧的有效数据部分Address Control Length Information FCS */
    MuxMemCopy(g_MuxFrameMng.FrameBuff.pFrameData,
        pTmpFrame + i + 1,
        g_MuxFrameMng.FrameBuff.usFrameDataLen);

    /* 截出此段frame后还有未解数据 */
    if (g_MuxFrameMng.FrameBuff.usRcvDataLen != (i + usLen + 2))
    {
        g_MuxFrameMng.FrameBuff.usRcvDataLen -= (i + usLen + 2);
        pData = MuxMalloc(g_MuxFrameMng.FrameBuff.usRcvDataLen);
        MuxMemCopy(pData, pTmpFrame + i + usLen + 2, g_MuxFrameMng.FrameBuff.usRcvDataLen);
        MuxMemSet(pTmpFrame, 0, g_MuxFrameMng.FrameBuff.usRcvDataLen + i + usLen + 2);

        /* pTmpFrame == FrameBuff.pRcvData,剩下的数据下一次解 */
        MuxMemCopy(pTmpFrame, pData, g_MuxFrameMng.FrameBuff.usRcvDataLen);
        MuxFree((void*)pData);
    }
    else
    {
        /* 清空FrameBuff.pRcvData */
        MuxMemSet(pTmpFrame, 0, g_MuxFrameMng.FrameBuff.usRcvDataLen);
        g_MuxFrameMng.FrameBuff.usRcvDataLen = 0;
    }
#if 0
    /*kcy 20231214*///此处用于往蓝牙发送截取的每个有效帧，包括起始位，主要是为了加个 F9 头和尾
    static int mux_bag = 0;
    static int mux_ble_bag = 0;
    int one_frame_len = g_MuxFrameMng.FrameBuff.usFrameDataLen + 2;
    char *tmp = MuxMalloc(one_frame_len);
    tmp[0] = 0xF9;
    tmp[g_MuxFrameMng.FrameBuff.usFrameDataLen + 1] = 0xF9;
    MuxMemCopy(&tmp[1], g_MuxFrameMng.FrameBuff.pFrameData, g_MuxFrameMng.FrameBuff.usFrameDataLen);
//    Debug_Printf(PRINT_LEVEL_LOG, "one_frame_len = %d, %x %x %x %x \r\n", one_frame_len,
//                 tmp[g_MuxFrameMng.FrameBuff.usFrameDataLen -2],
//                 tmp[g_MuxFrameMng.FrameBuff.usFrameDataLen - 1],
//                 tmp[g_MuxFrameMng.FrameBuff.usFrameDataLen],
//                 tmp[g_MuxFrameMng.FrameBuff.usFrameDataLen + 1]);

    /*用于打印 mcu 往蓝牙发送的数据*/
//    if(usLen < 50)  //不打印 PCM 数据，否则程序会挂掉
//    {
//        Debug_Printf(PRINT_LEVEL_LOG, "mcu send to ble [%d]:", one_frame_len);
//        for(int i = 0; i < one_frame_len ; i++)
//        {
//          Debug_Printf(PRINT_LEVEL_LOG, "%x ", tmp[i]);
//        }
//        Debug_Printf(PRINT_LEVEL_LOG, "\r\n");
//    }

    //mcu send data to ble C0 03
    //5e43505354
//    if(one_frame_len == 18)
//    {
//      //Debug_Printf(PRINT_LEVEL_LOG, "18 is : %s\r\n", tmp);
//
//      MuxFree(tmp);
//      return (MUX_TRUE);
//    }

    //if(tmp[3] != 0xC0 && tmp[4] != 0x03)
    if(true)
    {
#if 0
        if(tmp[3] == 0x80 && tmp[4] == 0x07)
        {
              Debug_Printf(PRINT_LEVEL_LOG, "one_frame_len = %d\r\n", one_frame_len);
//            memset(&tmp[5], 0x01, 155);
//            memset(&tmp[160], 0x02, 160);
//            memset(&tmp[320], 0x03, 160);
//            memset(&tmp[480], 0x04, 160);
//            memset(&tmp[640], 0x05, 160);
//            memset(&tmp[800], 0x06, 160);
//            memset(&tmp[960], 0x07, 5);
            memset(&tmp[5], 0x01, 239);
            memset(&tmp[244], 0x02, 244);
            memset(&tmp[488], 0x03, 244);
            memset(&tmp[732], 0x04, 233);

            uint8_t Len = one_frame_len / 244;
            for(int i = 0; i < Len; i++)
            {
                //ble_protocol_send1(&tmp[160 * i], 160);
                ble_protocol_send_new(&tmp[244 * i], 244);
                vTaskDelay(5UL);
            }
            //ble_protocol_send1(&tmp[160 * Len], one_frame_len - 160 * Len);
            ble_protocol_send_new(&tmp[244 * Len], one_frame_len - 244 * Len);
//            MuxFree(tmp);
//            return (MUX_TRUE);
//        }
//        uint8_t Len = one_frame_len / 183;
//        for(int i = 0; i < Len; i++)
//        {
//            ble_protocol_send1(&tmp[183 * i], 183);
//            //ble_protocol_send_spp(&tmp[160 * i], 160);
//            vTaskDelay(7UL);
//        }
//        ble_protocol_send1(&tmp[183 * Len], one_frame_len - 183 * Len);
//        uint8_t Len = one_frame_len / 185;
//        for(int i = 0; i < Len; i++)
//        {
//            ble_protocol_send_spp(&tmp[185 * i], 185);
//            vTaskDelay(5UL);
//        }
//        ble_protocol_send_spp(&tmp[185 * Len], one_frame_len - 185 * Len);
//        if(one_frame_len < 960)
//        {
//          static TickType_t tixk_time_pcm_last = 0;
//          static int pcm_outime_num = 0;
//          static TickType_t tixk_time_pcm_now = 0;
//          tixk_time_pcm_now = xTaskGetTickCount();
//
//
//          if((tixk_time_pcm_now - tixk_time_pcm_last) > 60)
//          {
//              pcm_outime_num ++;
//              Debug_Printf(PRINT_LEVEL_LOG, "pcm_outime_num = %d， time_diff = %d\r\n", pcm_outime_num, tixk_time_pcm_now - tixk_time_pcm_last);
//          }
//          else
//          {
//            Debug_Printf(PRINT_LEVEL_LOG, "not over 60ms， time_diff = %d\r\n", tixk_time_pcm_now - tixk_time_pcm_last);
//          }
//
//          tixk_time_pcm_last = tixk_time_pcm_now ;
//        }
        }
#endif

        //else{
        if(one_frame_len<160)
		{
			uint8_t Len = one_frame_len;
			BT_UART_SEND(&tmp[0], one_frame_len);//找到帧直接发给蓝牙
		}
		else
		{
        uint8_t Len = one_frame_len / 160;

        for(int i = 0; i < Len; i++)
        {
				BT_UART_SEND(&tmp[160 * i], 160);//找到帧直接发给蓝牙
//				vTaskDelay(5UL);
			}
			BT_UART_SEND(&tmp[160 * Len], one_frame_len - 160 * Len);
        }




    }
    else
    {
      Debug_Printf(PRINT_LEVEL_LOG, "tmp[3] = 0xC0 && tmp[4] = 0x03\r\n");
    }

    MuxFree(tmp);
#endif
    //mux_bag++;
    //Debug_Printf(PRINT_LEVEL_LOG, "mux_bag = %d, mux_ble_bag = %d\r\n", mux_bag, mux_ble_bag);

    /* FrameBuff.pFrameData中存放了一个正常frame帧的数据 */
    return (MUX_TRUE);
}

/*******************************************
* 函数功能：Frame帧合法性判别及解析，
* 返回值：		MUX_CONTINUE-标识本帧内容无效；
*
*******************************************/
static unsigned char FrameValidityCheckAndParse(void)
{
    unsigned char  i, ucRet;
    unsigned char  ucFieldLen;                              /* 需要做FCS的Field长度 */
    unsigned char  ucType;                                  /* UIH帧的Message Type */
    unsigned char  ucAddress, ucControl, ucPFbit, ucFcs;    /* frame中各Field定义 */
    unsigned short usLength;                                /* frame中各Field定义 */

    //MuxTrace(MUX_LOG_LEVEL_3, "Function FrameValidityCheckAndParse");

	// 依据帧结构，提取根断内容，gxw
    ucAddress = g_MuxFrameMng.FrameBuff.pFrameData[0];					// 地址
    ucControl = g_MuxFrameMng.FrameBuff.pFrameData[1] & 0xEF;			// 控制
    ucPFbit   = g_MuxFrameMng.FrameBuff.pFrameData[1] & 0x10;			// PF比特位内容
    usLength  = g_MuxFrameMng.FrameInfo.usLength >> 1;					// 长度
    ucFcs     = g_MuxFrameMng.FrameBuff.pFrameData[g_MuxFrameMng.FrameBuff.usFrameDataLen - 1];			// 校验部分

	// 调试信息输出各部分内容
    Debug_Printf(PRINT_LEVEL_DEBUG, "Function FrameValidityCheckAndParse ucAddress=%x,ucControl=%x,ucPFbit=%x,usLength=%x,ucFcs=%x\r\n",
                                ucAddress,ucControl,ucPFbit,usLength,ucFcs);

    /* Address Check */
	// 通过判断E/A比特位，判别长度指示域是否为1个字节。此种情况下，E/A应为1，长度域应为1个字节，gxw
    if (!(ucAddress & 0x01))
    {
        /* Address只允许是一个字节 */
        Debug_Printf(PRINT_LEVEL_LOG, "Address Check Fail\r\n");
        return (MUX_CONTINUE);
    }

    /* 更新DLCI */
    g_MuxFrameMng.FrameInfo.ucDlci = ucAddress >> 2;			// 提取地址域中的DLC标识（通道号？），gxw
    // 输出DLC通道号和控制信息（帧类型）
//    if(!NowIsCallMustCloseDebugPrintf && AppOpenDebugPrintf)
//        Debug_Printf(PRINT_LEVEL_DEBUG, "Address->DLCI = %d, ucControl = %d\r\n", g_MuxFrameMng.FrameInfo.ucDlci, ucControl);

    /* 帧类型分类处理 */
    switch (ucControl)
    {
    // DM响应帧用于在链接还没有建立的状态下，接收端对接收到的DISC命令帧的响应。在链接还没有建立的状态下，
    // 接收端对于接收到的命令（除DISC外)不响应。gxw
    case MUX_DM_FRAME:				// DM帧
        Debug_Printf(PRINT_LEVEL_DEBUG, "Control->FRAME TYPE = MUX_DM_FRAME\r\n");

        if (0 == ucPFbit)			// F功能应为1，gxw
        {
            /* F bit == 0,忽略该消息 */
            Debug_Printf(PRINT_LEVEL_LOG, "F bit in MUX_DM_FRAME is 0\r\n");
            return (MUX_CONTINUE);
        }

        /* 由于是失败消息，ucAddress中的DLCI不作判断 */
        for (i = 0; i < MUX_DLC_NUM; i++)
        {
            /* 重新做DLC建立的frame */
            if (MUX_FLOW_DLC_ESTABLISH == g_MuxDlcMng.Dlc[i].ucFlowId)
            {
                Debug_Printf(PRINT_LEVEL_LOG, "Establish Dlci %d Again\r\n", g_MuxDlcMng.Dlc[i].ParaInfo.ucDlci);
                /* 这个DLC重新建立 */
                g_MuxDlcMng.Dlc0.ucFlowId = MUX_FLOW_NONE;
                g_MuxDlcMng.Dlc0.ucDlciFlowOver = g_MuxDlcMng.Dlc[i].ParaInfo.ucDlci;
                break;
            }

            /* 重新做DLC释放的frame */
            if (MUX_FLOW_DLC_RELEASE == g_MuxDlcMng.Dlc[i].ucFlowId)
            {
                Debug_Printf(PRINT_LEVEL_LOG, "Release Dlci %d Again\r\n", g_MuxDlcMng.Dlc[i].ParaInfo.ucDlci);
                /* 这个DLC重新释放 */
                g_MuxDlcMng.Dlc0.ucFlowId = MUX_FLOW_NONE;
                g_MuxDlcMng.Dlc0.ucDlciFlowOver =  g_MuxDlcMng.Dlc[i].ParaInfo.ucDlci;
                break;
            }
        }
        if (MUX_DLC_NUM == i)
        {
            Debug_Printf(PRINT_LEVEL_DEBUG, "There is no DLC establish or release, ignore this frame\r\n");
            return (MUX_CONTINUE);
        }
        break;

	// UA响应帧用于接收端对收到并且认可的SABM帧或DISC帧的应答，gxw
    case MUX_UA_FRAME:					// UA帧
        Debug_Printf(PRINT_LEVEL_LOG, "Control->FRAME TYPE = MUX_UA_FRAME\r\n");

        if (0 == ucPFbit)			// F功能应为1，gxw
        {
            /* F bit == 0,忽略该消息 */
            Debug_Printf(PRINT_LEVEL_LOG, "F bit in MUX_UA_FRAME is 0\r\n");
            return (MUX_CONTINUE);
        }

        /* Dlci超最大支持范围 */
        if (MUX_DLC_NUM < g_MuxFrameMng.FrameInfo.ucDlci)
        {
            /* 丢弃这条frame */
            Debug_Printf(PRINT_LEVEL_LOG, "Dlci out of range,Ignore this frame\r\n");
            return (MUX_CONTINUE);
        }

        /* Address field + Control field + length field */
        ucFieldLen = 3;
        /* FCS检查 */
        if (MUX_FALSE ==  ReceiverCheckFcs(ucFcs, ucFieldLen, g_MuxFrameMng.FrameBuff.pFrameData))
        {
            Debug_Printf(PRINT_LEVEL_LOG, "FCS check fail\r\n");
            return (MUX_CONTINUE);
        }

        /* Information长度不能是两字节,且长度应该为0 */
        if ((0 == (g_MuxFrameMng.FrameInfo.usLength & 0x0001)) || (0 != (g_MuxFrameMng.FrameInfo.usLength >> 1)))
        {
            Debug_Printf(PRINT_LEVEL_LOG, "Length check fail\r\n");
            return (MUX_CONTINUE);
        }

		// 循环遍历所有通道，找到DLC标识对应并且建立连接或释放连接的通DLC
        for (i = 0;i < MUX_DLC_NUM; i ++)
        {
            /* 找正在建立的DLC */
            if ((g_MuxFrameMng.FrameInfo.ucDlci == g_MuxDlcMng.Dlc[i].ParaInfo.ucDlci) &&
                (g_MuxDlcMng.Dlc[i].ucFlowId == MUX_FLOW_DLC_ESTABLISH))
            {
                Debug_Printf(PRINT_LEVEL_LOG, "Dlci %d establish successfully\r\n", g_MuxDlcMng.Dlc[i].ParaInfo.ucDlci);
                /* 收到UA响应，DLC建立成功，开始参数协商流程 */
                g_MuxDlcMng.Dlc0.ucFlowId = MUX_FLOW_NONE;
                g_MuxDlcMng.Dlc0.ucDlciFlowOver = g_MuxFrameMng.FrameInfo.ucDlci;
                g_MuxDlcMng.Dlc[i].ucStatus = MUX_STATUS_CONNECTED;
                //g_MuxDlcMng.Dlc[i].ucFlowId = MUX_FLOW_SERVICE_NEGOTIATION;  /*kcy*///屏蔽
                //open_mux_ok = true;
                break;

            }
            open_mux_ok = true;

            /* 找正在释放的DLC */
            if ((g_MuxFrameMng.FrameInfo.ucDlci == g_MuxDlcMng.Dlc[i].ParaInfo.ucDlci) &&
                (g_MuxDlcMng.Dlc[i].ucFlowId == MUX_FLOW_DLC_RELEASE))
            {
                Debug_Printf(PRINT_LEVEL_LOG, "Dlci %d release successfully\r\n", g_MuxDlcMng.Dlc[i].ParaInfo.ucDlci);
                /* 收到UA响应，DLC释放成功，后续流程待定 */
                g_MuxDlcMng.Dlc[i].ucStatus = MUX_STATUS_DISCONNECTED;
                g_MuxDlcMng.Dlc[i].ucFlowId = MUX_FLOW_NONE;
                g_MuxDlcMng.Dlc0.ucFlowId = MUX_FLOW_NONE;
                g_MuxDlcMng.Dlc0.ucDlciFlowOver = MUX_DLC0;
                break;
            }
        }

        if (MUX_DLC_NUM == i)
        {
            Debug_Printf(PRINT_LEVEL_LOG, "There is no DLC establish or release, ignore this frame\r\n");
            return (MUX_CONTINUE);
        }
        break;
    case MUX_UIH_FRAME:					// UIH帧
        Debug_Printf(PRINT_LEVEL_DEBUG, "Control->FRAME TYPE = MUX_UIH_FRAME\r\n");  /*kcy 20231214 这个注释需要则开*/

        /* Dlci超最大支持范围 */
        if (MUX_DLC_NUM < g_MuxFrameMng.FrameInfo.ucDlci)
        {
            /* 丢弃这条frame */
            Debug_Printf(PRINT_LEVEL_DEBUG, "Dlci out of range\r\n");
            return (MUX_CONTINUE);
        }
        /* Address field + Control field + Length field */
        if (g_MuxFrameMng.FrameInfo.usLength & 0x0001)
        {
            ucFieldLen = 3;
        }
        /* length field有两字节 */
        else
        {
            ucFieldLen = 4;
        }

        /* FCS检查 */
        if (MUX_FALSE == ReceiverCheckFcs(ucFcs, ucFieldLen, g_MuxFrameMng.FrameBuff.pFrameData))
        {
            Debug_Printf(PRINT_LEVEL_LOG, "FCS check fail\r\n");
            return (MUX_CONTINUE);
        }

        /* 保存Information的实际长度和实际内容，到UihInfo */
        g_MuxFrameMng.FrameInfo.UihInfo.usLen = g_MuxFrameMng.FrameInfo.usLength >> 1;
        g_MuxFrameMng.FrameInfo.UihInfo.pData = g_MuxFrameMng.FrameBuff.pFrameData + ucFieldLen;

        /* UIH帧中是控制信息 */
        if (MUX_DLC0 == g_MuxFrameMng.FrameInfo.ucDlci)
        {
            ucType = g_MuxFrameMng.FrameInfo.UihInfo.pData[0];

            /* Message Type不能是两字节 */
            if (1 != (ucType & 0x01))
            {
                Debug_Printf(PRINT_LEVEL_LOG, "UIH_FRAME Type check fail\r\n");
                return (MUX_CONTINUE);
            }

            /* 根据UIH类型进行解析 */    /* kcy 20231214 由于未使用服务协商以及流控，故该解析类型可忽略*/
            /*kcy*///ucRet = MuxUihParse(ucType);
            return (MUX_TRUE);//ucRet;
        }
        /* UIH帧中是数据 */
        else
        {
            Debug_Printf(PRINT_LEVEL_DEBUG, "Receive data from uart\r\n");
            g_MuxDlcMng.ucDlciIndex = g_MuxFrameMng.FrameInfo.ucDlci - 1;
            g_MuxDlcMng.Dlc0.ucFlowId = MUX_FLOW_NONE;
            g_MuxDlcMng.Dlc0.ucDlciFlowOver = g_MuxFrameMng.FrameInfo.ucDlci;
            g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ucFlowId = MUX_FLOW_RECEIVE_DATA_FROM_UART;
        }
        break;
    default:
        /* 其他帧类型忽略 */
        Debug_Printf(PRINT_LEVEL_DEBUG, "Control->FRAME TYPE = %X, Ignore this frame\r\n", ucControl);
        return (MUX_CONTINUE);
    }

    return (MUX_TRUE);
}

/*******************************************
* 函数功能：处理Uart收到的信息
*******************************************/
static void MuxUartmain()
{
    unsigned char ucRet = 0;                /* 返回操作结果 */

    //Debug_Printf(PRINT_LEVEL_LOG, "------------- recv start -------------\r\n\r\n");
    Debug_Printf(PRINT_LEVEL_DEBUG, "Function MuxUartmain\r\n");

    for (; ;)
    {
        /* 从数据流中找frame帧 */
        ucRet = GetFrameFromDataStream();

        Debug_Printf(PRINT_LEVEL_DEBUG, "TTL_Function MuxUartmain,ucRet=%d\r\n",ucRet);

        /* 成功找出一个frame帧 */
        if (MUX_TRUE == ucRet)
        {
            /* 清空DLC标识 */
            g_MuxDlcMng.ucDlciIndex = 0;

            ucRet = FrameValidityCheckAndParse();
            Debug_Printf(PRINT_LEVEL_DEBUG, "FrameValidityCheckAndParse = %d, %d, %d\r\n", ucRet,g_MuxDlcMng.Dlc0.ucFlowId,g_MuxDlcMng.ucDlciIndex);
            switch (ucRet)
            {
            case MUX_TYPE_INVALID:
                //MuxSendUihNscResponse();
                break;
            case MUX_TRUE:
                FlowProcessfuncs();
                break;
            default:
                break;
            }
            MuxFree((char *)(g_MuxFrameMng.FrameBuff.pFrameData));
            //MuxFree((char *)(g_MuxFrameMng.MsgRcv.pData));  //kcy add 1213
            g_MuxFrameMng.FrameBuff.pFrameData = NULL;
            g_MuxFrameMng.FrameBuff.usFrameDataLen = 0;
        }

        if (MUX_FALSE == ucRet)
        {
            break;
        }

    }
    return;
}

/*******************************************
* 函数功能：处理Uart接收的数据信息
* 函数参数：pUartRcvBuff-接收信息；
*	    usUartLen-数据长度；
* 返回值：
*******************************************/
void UartMuxDataInd(char *pUartRcvBuff, unsigned short usUartLen)
{
    g_MuxFrameMng.MsgRcv.pData = MuxMalloc(usUartLen);

    if(g_MuxFrameMng.MsgRcv.pData == NULL)  //分配失败 return
    {
      Debug_Printf(PRINT_LEVEL_LOG, "UartMuxDataInd g_MuxFrameMng.MsgRcv.pData MuxMalloc error!!! len is %d\r\n", usUartLen);
      return;
    }

    MuxMemCopy(g_MuxFrameMng.MsgRcv.pData, pUartRcvBuff, usUartLen);
    g_MuxFrameMng.MsgRcv.usLen = usUartLen;

    MuxUartmain();
    return;

}

/*******************************************
*函数功能：进行Mux初始化工作
*******************************************/
void MuxInit()
{
    unsigned char  i;

    Debug_Printf(PRINT_LEVEL_LOG, "Function MuxInit\r\n");

    /* 初始化全局量 */
    MuxMemSet((char *)&g_MuxDlcMng, 0, sizeof(ST_MUX_MNG));
    MuxMemSet((char *)&g_MuxFrameMng, 0, sizeof(ST_MUX_FRAME_MNG));
    //MuxMemSet((char *)&g_MuxRetranBuffer, 0, sizeof(ST_RETRANSMIT_BUFF));
    //MuxMemSet((char *)&g_UartBuffer, 0, sizeof(ST_URAT_BUFF));

    g_MuxDlcMng.Dlc0.ucStatus               = MUX_STATUS_CLOSED_DOWN;
    g_MuxDlcMng.Dlc0.ucFlowId               = MUX_FLOW_NONE;

    for (i = 0; i < MUX_DLC_NUM; i++)
    {
        if(i == 3 || i == 4 || i == 5 || i == 6 || i == 7 )
        {
          continue;
        }
        g_MuxDlcMng.Dlc[i].ucStatus         = MUX_STATUS_DISCONNECTED;
        g_MuxDlcMng.Dlc[i].ucFlowId         = MUX_FLOW_DLC_ESTABLISH;   //MUX_FLOW_NONE;
        g_MuxDlcMng.Dlc[i].ucFc             = MUX_OFF;
        g_MuxDlcMng.Dlc[i].ucRtrFc          = MUX_OFF;
        g_MuxDlcMng.Dlc[i].ucMode           = OFFLINE_AT_MODE;
        g_MuxDlcMng.Dlc[i].ucPppStatus      = DTX_READY;
        g_MuxDlcMng.Dlc[i].ucPppFc          = MUX_OFF;
        //g_MuxDlcMng.Dlc[i].ucCr             = 0xff;
        //g_MuxDlcMng.Dlc[i].ucFcDelayFlg     = MUX_OFF;
        g_MuxDlcMng.Dlc[i].ParaInfo.ucDlci  = i + 1;
        g_MuxDlcMng.Dlc[i].ParaInfo.ucN2    = MUX_MAX_NUM_OF_RETRANS;
        g_MuxDlcMng.Dlc[i].ParaInfo.ucT1    = MUX_DEFAULT_TIME_OF_T1;
        g_MuxDlcMng.Dlc[i].ParaInfo.ucT2    = MUX_DEFAULT_TIME_OF_T2;
        g_MuxDlcMng.Dlc[i].ParaInfo.usN1    = MUX_MAX_SIZE_OF_FRAME;
    }
    g_MuxDlcMng.Dlc[0].ucService            = MUX_SERV_AT;
    g_MuxDlcMng.Dlc[1].ucService            = MUX_SERV_DATA;
    g_MuxDlcMng.Dlc[2].ucService            = MUX_SERV_AT;
    //g_MuxDlcMng.Dlc[3].ucService            = MUX_SERV_DATA;
    //g_MuxDlcMng.Dlc[4].ucService            = MUX_SERV_DATA;
    //g_MuxDlcMng.Dlc[5].ucService            = MUX_SERV_DATA;
    //g_MuxDlcMng.Dlc[6].ucService            = MUX_SERV_VOICE;
    g_MuxDlcMng.Dlc[8].ucService            = MUX_SERV_VOICE;

//-----------------begin-------------
// add by gxw, 20180210，区分RC和抗干扰AI
//#if		MUX_AI_DEBUG
//	g_MuxDlcMng.Dlc[6].ucService			= MUX_SERV_AJ;
//#else
//    g_MuxDlcMng.Dlc[6].ucService            = MUX_SERV_VOICE;
//#endif
////-----------------end-------------
//
//
//    g_MuxDlcMng.Dlc[7].ucService            = MUX_SERV_FAX;
//
//#if RECORD_AUDIO_DEBUG
//    g_MuxDlcMng.Dlc[8].ucService            = MUX_SERV_REC;
//#endif

    return;
}
extern uint8_t SCM_UART_SEND(const char *buf, int len);
extern void lwip_write_tcp(int tcp_handle,const void *data, int size);
//根据自定义帧组mux帧,且发送蓝牙：（mux帧按长度大于127分为两种情况，我们按照现在的方案长度不大于127）
void MyDLCUihFrameCreate(unsigned char *pBuffer, unsigned short usBufferLen, uint8_t dlc, uint8_t uart_id)
{
    unsigned short usFrameLen = 0;                      /* 发送帧长度 */
    unsigned char  *pDataFrame = NULL;                  /* 帧的数据 */
    unsigned char  ucFcs = 0;                           /* 校验位 */
    //Debug_Printf(PRINT_LEVEL_DEBUG, "Function UihFrameCreate\r\n");
    if ((0 == usBufferLen) || (NULL == pBuffer))
    {/* 收到的数据为空 */
        Debug_Printf(PRINT_LEVEL_DEBUG, "data of pBuffer is empty Or usBufferLen is 0\r\n");
        return;
    }
    if(usBufferLen <= MUX_MAX_LENGTH_INDICATOR)
    {
    usFrameLen = usBufferLen + 6;//头4尾2
    }
    else
    {
    	usFrameLen = usBufferLen + 7;//头4尾2
    }
	pDataFrame =(unsigned char *)MuxMalloc((unsigned long)usFrameLen);
	/* 做成FRAME */
	pDataFrame[0]  = MUX_FLAG_SEQUENCE_FIELD;                                            /* Flag Sequence Field(0xF9) */
	pDataFrame[1]  = 0x01 | (dlc << 2);/* Address Field (EA=1 CR=0 DLCI = g_MuxDlcMng.ucDlciIndex) */
	//pDataFrame[1]  = 0x03 | (g_MuxDlcMng.Dlc[g_MuxDlcMng.ucDlciIndex].ParaInfo.ucDlci << 2);
	pDataFrame[2]  = MUX_UIH_FRAME;                                                      /* Control Field (UIH Frame F=0) */
	if(dlc == 10)
	{
		pDataFrame[3] = 0x01;
		MuxMemCopy(&pDataFrame[4], pBuffer, (usFrameLen - 6));		// 将要发送的数据拷贝的Frame中去
	}
	else
	{
	/* 1byte Length Indicator */
	if (usFrameLen <= (MUX_MAX_LENGTH_INDICATOR + 6))
	{
		pDataFrame[3]  = 0x01 | ((usFrameLen - 6) << 1) ;           /* Length Field (EA=1) */
//		ucFcs          = SenderCreateFcs(3, &pDataFrame[1]);
		MuxMemCopy(&pDataFrame[4], pBuffer, (usFrameLen - 6));		// 将要发送的数据拷贝的Frame中去
	}
	/* 2byte Length Indicator */
	else
	{
		pDataFrame[3]  = ((usFrameLen - 7) << 1) & 0xFE;            /* Length Field (EA=0) */
		pDataFrame[4]  = (usFrameLen - 7) >> 7;
//		ucFcs          = SenderCreateFcs(4, &pDataFrame[1]);
		MuxMemCopy(&pDataFrame[5], pBuffer, (usFrameLen - 7));
	}
	}
//	/* 1byte Length Indicator */
//		pDataFrame[3]  = 0x01 | ((usFrameLen - 6) << 1) ;           /* Length Field (EA=1) */
//		ucFcs          = SenderCreateFcs(3, &pDataFrame[1]);
//		MuxMemCopy(&pDataFrame[4], pBuffer, (usFrameLen - 6));		// 将要发送的数据拷贝的Frame中去
//	pDataFrame[usFrameLen - 2] = ucFcs;                                                   /* FCS */
	pDataFrame[usFrameLen - 2] = 0x00;                            /*由于app处理的需求，改为0。 240925*/
	pDataFrame[usFrameLen - 1] = MUX_FLAG_SEQUENCE_FIELD;                                 /* Flag Sequence Field(0xF9) */
	/* 发送 */
	Debug_Printf(PRINT_LEVEL_DEBUG, "send a Frame whose length is %d to uart\r\n", usFrameLen);
//	 btsendcut += usFrameLen; //debug
	switch(uart_id)
	{
	    case 0:   //SCM_UART
	    	SCM_UART_SEND(pDataFrame, usFrameLen);
	    	break;
	    case 1:  //BLUETOOTH_UART
#if 0
	    	BT_UART_SEND(pDataFrame, usFrameLen);
#else
	    	if(usFrameLen<160)
	    	{
	    		spp_protocol_send(pDataFrame, usFrameLen);
	    		Debug_Printf(PRINT_LEVEL_DEBUG, "len<160!\r\n");
	    	}
	    	else
	    	{
	    		uint8_t Len = usFrameLen / 160;
				for(int i = 0; i < Len; i++)
				{
					spp_protocol_send(&pDataFrame[160 * i], 160);//直接发给蓝牙
					Debug_Printf(PRINT_LEVEL_DEBUG, "bt send[%d/%d]\r\n",Len,usFrameLen);
				}
				if(usFrameLen % 160 > 0)
				{
					Debug_Printf(PRINT_LEVEL_DEBUG, "bt send[%d/%d]\r\n",Len,usFrameLen);
					spp_protocol_send(&pDataFrame[160 * Len], usFrameLen - 160 * Len);
				}
	    	}
	    	break;
#endif
	    case 2:  //TO ETH
	    {
	    	lwip_write_tcp(1,pDataFrame, usFrameLen);
			break;
	    }
	    case 3:  //TO ETH2
	    {
	    	lwip_write_tcp(2,pDataFrame, usFrameLen);
			break;
	    }
	    default:
	    	break;
	}
	MuxFree((char*)pDataFrame);
    return;
}
