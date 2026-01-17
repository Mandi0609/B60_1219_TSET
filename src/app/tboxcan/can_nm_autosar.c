#include <FreeRTOS.h>
#include <task.h>
#include "global.h"
#include "can_nm_autosar.h"
#include "queue.h"
#include "../midware/flash/flash.h"
#include "../midware/pm/power.h"
#include "../midware/can/can.h"
#include "../midware/adc/adc.h"
#include "../midware/pm/power.h"

extern uint8_t wakeup_source_mask;
extern  Param_Info PamBuffer;
extern void can_sendd_scan_reset();
extern void can_sendd_scan_stop();
extern char get_can_busoff_flag(int port);
extern bool DiagFlag;
extern uint8_t wakeup_source_mask_cycle;
#define NM_CAN_ID (0x461)
#define CFG_CANIO_MAX_PORT 1

static bool app_send_once = false;

char can_busoff_flag[1] = {0};

/*#define time_diff(_t1, _t2) (\
{\
    typeof(_t1) __t1 = (_t1); typeof(_t2) __t2 = (_t2);\
    (void)(&__t1 == &__t2); (int)(__t1 - __t2);\
})
#define MYMAX(a, b) ((a) > (b) ? (a) : (b))
#define time_leftms(_tm)            (MYMAX(time_diff(_tm, time_msec()), 0))*/

unsigned int time_msec( void )
{
    return xTaskGetTickCount() / 1 ;
}

int time_leftms(unsigned time)
{

    if(time > time_msec())
    {
        //printf("true time:%d,tick:%d\n",time,time_msec());
        return 1;
    }
    else
    {
        //printf("false time:%d,tick:%d\n",time,time_msec());
        return 0;
    }
}

can_nm_autosar_t can_nm_autosar;
static int nm_app_send_flag[CAN_PORT_MAX];

extern xQueueHandle can_que_to_bus;//, can_que_to_uds;
extern bool NM_CAN_FLAG;
bool NM_ON_FLAG=0;  //1 on线接上-唤醒  0断开
uint8_t NOT_NET_REQ = 0;  //没有通过 Network Request 进入到重复模式  0 void; 1 NOT ON; 2 ON

//返回值为1表示唤醒  0不唤醒
unsigned char on_statue_check(void)
{
    return NM_ON_FLAG;
}


/**********************************************************/
/***************************供外部使用 start***************************/
uint8_t get_can_nm_autosar_state_nm_state()
{
    return can_nm_autosar.state.nm_state;
}

void set_during_uds_flag(bool state)
{
    can_nm_autosar.state.during_uds_flag = state;
}
/***************************供外部使用 end***************************/

//下电操作
extern void POWER_sleep_mode();
void all_pow_close()
{
  PowerDown();
  POWER_sleep_mode();
}

char unsigned __send_stat[MAX_PORT] = {0x00};  //can 初始状态

/*****************************************************************************
 *Function   :cantx_silent
 *Description:设置can发送状态为监听状态
 *Notes      :
 * @param[in]           unsigned port  端口号，只有 0
                        int silent     状态
 * @return              none
 ****************************************************************************/
void cantx_silent(unsigned port, int silent)
{
    if (port > MAX_PORT)
    {
       return;
    }
    CLR_STAT(port, 0xFF);
    SET_STAT(port, silent);
}

/*****************************************************************************
 *Function   :cantx_status
 *Description:获取can发送状态
 *Notes      :
 * @param[in]           unsigned port  端口号，只有 0
 * @return              int            can状态
 ****************************************************************************/
int cantx_status(unsigned port)
{
    if(port > MAX_PORT)
      return -1;
    else
    {
      return GET_STAT(port);
    }
}

/*****************************************************************************
 *Function   :can_nm_autosar_init
 *Description:网络管理初始化
 *Notes      :
 * @param[in]           none
 * @return              none
 ****************************************************************************/
int can_nm_autosar_init(void)
{
    memset(&can_nm_autosar,0 ,sizeof(can_nm_autosar_t));

#if DV_TEST
    can_nm_autosar.cfg.base_id = 0x500;
    can_nm_autosar.cfg.max_id = 0x510;
    can_nm_autosar.cfg.min_id = 0x510;
#else
    can_nm_autosar.cfg.base_id = NM_BASE_ID;
    can_nm_autosar.cfg.max_id = NM_MAX_ID;
    can_nm_autosar.cfg.min_id = NM_BASE_ID;
#endif

    can_nm_autosar.state.last_nm_state = NM_MODE_NONE;
    can_nm_autosar.state.nm_state = NM_MODE_BUS_SLEEP;
    can_nm_autosar.state.wakeup_source = NM_WAKEUP_SRC_DEFAULT;//
    can_nm_autosar.state.remainwakeup_source = NM_WAKEUP_SRC_DEFAULT;
    can_nm_autosar.state.AWB = NM_WAKEUP_PASSIVE;//
    can_nm_autosar.state.during_uds_flag = false;

    return 0;
}

void autosar_wakeup_reset(TimerHandle_t pxTimer)
{
    NM_CAN_FLAG = false;
}

/*****************************************************************************
 *Function   :can_nm_as_wakeup_event_callback
 *Description:网络管理唤醒源检查回调
 *Notes      :
 * @param[in]           unsigned int wakeup_src   唤醒类型（物理&虚拟）
                        unsigned char state       唤醒状态
 * @return              int
 ****************************************************************************/
int can_nm_as_wakeup_event_callback(unsigned int wakeup_src,unsigned char state)
{
    switch(wakeup_src)
    {
        case WAKEUP_SRC_ON:
        {
            if(state)
            {
                can_nm_autosar.state.local_wakeup_source |= WAKEUP_SRC_ON;

                if(can_nm_autosar.state.wakeup_source == NM_WAKEUP_SRC_DEFAULT)
                {
                    can_nm_autosar.state.wakeup_source = NM_WAKEUP_SRC_ON;
                    Debug_Printf(PRINT_LEVEL_LOG,"NM_WAKEUP_SRC_ON!!!\r\n");
                }

            }
            else can_nm_autosar.state.local_wakeup_source &= ~WAKEUP_SRC_ON;

            break;
        }

        case WAKEUP_SRC_VIRTUAL:
        {
            if(state)
            {
                can_nm_autosar.state.local_wakeup_source |= WAKEUP_SRC_VIRTUAL;

                if(can_nm_autosar.state.wakeup_source == NM_WAKEUP_SRC_DEFAULT)
                {
                    can_nm_autosar.state.wakeup_source = NM_WAKEUP_SRC_BLE;
                    Debug_Printf(PRINT_LEVEL_LOG,"NM_WAKEUP_SRC_BT!!!\r\n");
                }

            }
            else can_nm_autosar.state.local_wakeup_source &= ~WAKEUP_SRC_VIRTUAL;

            break;
        }

        default:break;
    }
    can_nm_autosar.state.remainwakeup_source = can_nm_autosar.state.local_wakeup_source;
    return 0;
}

//接收网络报文管理
/*****************************************************************************
 *Function   :can_rxer_autosar
 *Description:网络管理报文接收判断
 *Notes      :
 * @param[in]           rawcan_t *candata
 * @return              none
 ****************************************************************************/
bool NM_CAN_FLAG = false;
int recv_nm_time = 0;
void can_rxer_autosar(rawcan_t *candata)
{
    if (candata == NULL)
    {
        return;
    }

    if(candata->size == 0)
    {
        can_nm_autosar.state.can_rx_err = !false;
    }
    else
    {
        can_nm_autosar.state.can_rx_err = false;

        if((can_nm_autosar.cfg.min_id <= (candata->msid & 0x7FF) ) &&
            (can_nm_autosar.cfg.max_id >= (candata->msid & 0x7FF) ))
        {
            can_nm_autosar.timer.nm_timer = T_NM_TIMEOUT + time_msec();//As soon as the NM message is received, restart the timer
            recv_nm_time = xTaskGetTickCount();
            can_nm_autosar.state.rx_nm_pdus_flag = !false;

            if((candata->data[1] & 0x01) != 0)                        //捷途不支持
            {/******recvice repeat message bit********/
                can_nm_autosar.state.rx_rmb_flag = !false;
            }

        }

    }

    return;
}


/*****************************************************************************
 *Function   :nm_can_state_get
 *Description:网络管理状态获取
 *Notes      :
 * @param[in]           rawcan_t *candata
 * @return              none
 ****************************************************************************/
int nm_can_state_get(unsigned port)
{

    if (port >= CAN_PORT_MAX)
    {
        return -1;
    }

    return nm_app_send_flag[port];
}


/*****************************************************************************
 *Function   :can_D_stop
 *Description:can静默
 *Notes      :
 * @param[in]           unsigned char port  端口号
 * @return              none
 ****************************************************************************/
int can_D_stop(unsigned char port)
{
    int ret = -1;

    if(port >= CAN_PORT_MAX)
    {
        return ret;
    }

    can_set_mode(CAN_LISTEN_ONLY_MODE);
    cantx_silent(port, STAT_SILENT); //set can port ->   listen Only

    Debug_Printf(PRINT_LEVEL_LOG, "~~~~~~~~~~~~~~~~can port %d switch to listen only!\r\n",port);
    return ret;
}

/*****************************************************************************
 *Function   :can_D_Init
 *Description:can恢复正常
 *Notes      :
 * @param[in]           unsigned char port
 * @return              none
 ****************************************************************************/
int can_D_Init(unsigned char port)
{
    int ret = 0;

    if(port >= CAN_PORT_MAX)
    {
        return ret;
    }

    cantx_silent(port, STAT_NORMAL); //set can port ->   normal
    can_set_mode(CAN_NORMAL_MODE);

    Debug_Printf(PRINT_LEVEL_LOG, "~~~~~~~~~~~~~~~~can port %d switch to normal!\r\n",port);
    return ret;
}

bool KL15_ON = false;
/*****************************************************************************
 *Function   :can_KL15_state_check
 *Description:can恢复正常
 *Notes      :
 * @param[in]           none
 * @return              none
 ****************************************************************************/
unsigned char can_KL15_state_check(void)
{
    static bool state = true;
    static uint8_t kl15_lock = false;

    if(!NM_ON_FLAG)
    {
        {
            state = false;
            Debug_Printf(PRINT_LEVEL_DEBUG, "kl15 is power up!!\r\n");
        }
    }
    else if(NM_ON_FLAG)
    {
        state = true;
        Debug_Printf(PRINT_LEVEL_DEBUG, "kl15 is power down!!\r\n");
    }

    return state;
}

unsigned char BT_wakeup_state_check(void)
{
    static bool bt_state = true;

    if(wakeup_source_mask & BT_WAKEUP_EVENT)
    {
        {
        	bt_state = true;
        }
    }
    else
    {
    	bt_state = false;
    }

    return bt_state;
}

//unsigned char ACC_wakeup_state_check(void)
//{
//    static bool acc_state = true;
//
//    if(wakeup_source_mask & ACC_WAKEUP_EVENT)
//    {
//        {
//        	acc_state = true;
//        }
//    }
//    else
//    {
//    	acc_state = false;
//    }

//    return acc_state;
//}

/*****************************************************************************
 *Function   :can_nm_as_pdu_tx
 *Description:发送pdu报文
 *Notes      :
 * @param[in]           unsigned char port    端口号
 * @return              unsigned char state   未使用
 ****************************************************************************/
extern bool DiagFlag;
extern uint32_t UDS_GetCANTxStatus(void);
extern bool can_is_ok;
int can_nm_as_pdu_tx(unsigned char port,unsigned char state)
{
    int ret = -1;
    static bool FirstWakeUpFlag = false;
    static can_nm_pdu_t can_nm_pdu;

    if(port > CAN_PORT_MAX)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "can port %d error\r\n",port);
        return ret;
    }
    //extern char get_can_busoff_flag(int port);
    if(get_can_busoff_flag(port))
    {
        ret = -2;
        Debug_Printf(PRINT_LEVEL_LOG, "can port %d send autosar pdu is fail,busoff\r\n",port);
        return ret;
    }

    if (!can_is_ok)
    {
        ret = -3;
        Debug_Printf(PRINT_LEVEL_LOG, "can port %d send autosar pdu is fail,communication voltage abnormity\r\n",port);
        return ret;
    }

    if(!UDS_GetCANTxStatus())  //此处同 28 服务，先判断是否处于进制通信状态
    {
        ret = -4;
//        Debug_Printf(PRINT_LEVEL_LOG, "uds 28 set\r\n");
        return ret;
    }

    //memset(&can_nm_pdu,0 ,sizeof(can_nm_pdu_t));

    can_nm_pdu.byte0.ecu_add = (unsigned char)(NM_CAN_ID &0xFF); //这个值应当是可变的
    can_nm_pdu.byte1.coordinator_sleep_ready = 0;
    can_nm_pdu.byte1.pni = 1;

    if(NM_MODE_BUS_SLEEP == can_nm_autosar.state.last_nm_state ||
    		NM_MODE_READY_SLEEP == can_nm_autosar.state.last_nm_state)
    {
    	if(wakeup_source_mask_cycle > 1)
		{
			can_nm_pdu.byte5.wake_up_source = 0x02;   //ON
		}
		else if(can_nm_autosar.state.rx_nm_pdus_flag == 1)
		{
			can_nm_pdu.byte5.wake_up_source = 0x01;   //NM
		}
		else
		{
			can_nm_pdu.byte5.wake_up_source = 0x00;   //NONE
		}
    }

    if((NM_MODE_READY_SLEEP == can_nm_autosar.state.last_nm_state ||
    		NM_MODE_NORMAL == can_nm_autosar.state.last_nm_state)
    	&& (NM_MODE_REPEAT_MSG == can_nm_autosar.state.nm_state ||
    		NM_MODE_REPEAT_MSG_IMMEDIATE == can_nm_autosar.state.nm_state))
    {
    	can_nm_pdu.byte1.repeat_msg_req = 1;
    	can_nm_pdu.byte6.network_management = 0x00;
    }
    else if(NM_MODE_REPEAT_MSG != can_nm_autosar.state.nm_state &&
    		NM_MODE_REPEAT_MSG_IMMEDIATE != can_nm_autosar.state.nm_state)
    {
    	can_nm_pdu.byte1.repeat_msg_req = 0;
    	can_nm_pdu.byte6.network_management = 0x01;
    }

    if((NM_MODE_PRE_SLEEP == can_nm_autosar.state.last_nm_state ||
    		NM_MODE_BUS_SLEEP == can_nm_autosar.state.last_nm_state)
    	&& (NM_MODE_REPEAT_MSG == can_nm_autosar.state.nm_state ||
    		NM_MODE_REPEAT_MSG_IMMEDIATE == can_nm_autosar.state.nm_state))
    {
    	if(NM_ON_FLAG)
    	{
    		can_nm_pdu.byte1.active_wakeup = 1;
    	}
    	else
    	{
    		can_nm_pdu.byte1.active_wakeup = 0;
    	}
    }
    else if(NM_MODE_BUS_SLEEP == can_nm_autosar.state.nm_state)
    {
    	can_nm_pdu.byte1.active_wakeup = 0;
    }

    CAN_dbc_data_t cansenddata = {0};
    cansenddata.len = 8;
    cansenddata.id = NM_CAN_ID;
    cansenddata.isCANFDFrame = 0;
    memcpy(cansenddata.data, &can_nm_pdu, cansenddata.len);

    ret = xQueueSend(can_que_to_bus, &cansenddata, 1);

    if (ret != true)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "can send fail %d\r\n", ret);
    }
    return ret;
}

/*****************************************************************************
 *Function   :nm_can_state_set
 *Description:发送pdu报文
 *Notes      :
 * @param[in]           unsigned port    端口号
 * @return              unsigned state   状态
 ****************************************************************************/
int  nm_can_state_set(unsigned port, int state)
{
    if (port >= CAN_PORT_MAX)
    {
        return -1;
    }
    Debug_Printf(PRINT_LEVEL_LOG, "port %d, state %d\r\n", port, state);
    nm_app_send_flag[port] = state;
    return 0;
}

/*****************************************************************************
 *Function   :can_nm_as_uds_event
 *Description:uds事件处理
 *Notes      :
 * @param[in]           unsigned time_ms    事件时间
 * @return              int ret             处理状态
 ****************************************************************************/
int can_nm_as_uds_event(unsigned time_ms)
{
    int ret = -1;
    /*In this state, it is possible to respond to the UDS diagnostic message by turning on the UDS timer  */
    /*在此状态下，可以通过打开UDS定时器来响应UDS诊断消息*/
    //kcy 疑问：此处关闭uds定时器是要做什么
    if(can_nm_autosar.state.during_uds_flag == true)
    {
        can_nm_autosar.timer.uds_timer = time_ms + T_WAIT_DIAG_REQ ;
        //Debug_Printf(PRINT_LEVEL_LOG,"can_nm_autosar.timer.uds_timer = %d\r\n", can_nm_autosar.timer.uds_timer);
    }

    return ret;
}

/*****************************************************************************
 *Function   :can_nm_as_switch_in_rm_immediate
 *Description:切换到立即(快速)重复
 *Notes      :
 * @param[in]           unsigned port       端口号
 * @return              unsigned time_ms    事件时间
 ****************************************************************************/
int can_nm_as_switch_in_rm_immediate(unsigned port,unsigned time_ms)
//切换到立即(快速)重复
{
    switch(can_nm_autosar.state.nm_state)
    {
        case NM_MODE_NORMAL:
            can_nm_autosar.state.rx_rmb_flag = false;
            can_nm_autosar.state.nm_state_switch = NM_SWITCH_RM_FROM_NORMAL;
            Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH! GO TO IMMEDIATE REPEAT MESSAGE STATE  FROM NORMAL\r\n");
            break;
        case NM_MODE_READY_SLEEP:
            can_nm_autosar.state.rx_rmb_flag = false;
            can_nm_autosar.state.nm_state_switch = NM_SWITCH_RM_FROM_READYSLEEP;
            Debug_Printf(PRINT_LEVEL_LOG,"STATE SWITCH! GO TO IMMEDIATE REPEAT MESSAGE STATE  FROM READY SLEEP\r\n");
            break;
        case NM_MODE_PRE_SLEEP:
            can_nm_autosar.state.AWB = NM_WAKEUP_ACTIVE;//20220318
            can_nm_autosar.state.nm_state_switch = NM_SWITCH_RM_FROM_PRESLEEP;

            Debug_Printf(PRINT_LEVEL_LOG,"STATE SWITCH! GO TO IMMEDIATE REPEAT MESSAGE STATE FROM PREPARE SLEEP\r\n");
            break;
        case NM_MODE_BUS_SLEEP:
            can_D_Init(port);  //can port switch to normal mode!
            can_nm_autosar.state.AWB = NM_WAKEUP_ACTIVE;
            can_nm_autosar.state.rx_nm_pdus_flag = false;
            can_nm_autosar.state.nm_state_switch = NM_SWITCH_RM_FROM_SLEEP;

            Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH! GO TO IMMEDIATE REPEAT MESSAGE STATE FROM BUS SLEEP\r\n");
            break;
        default:break;
    }

    can_nm_autosar.state.last_nm_state = can_nm_autosar.state.nm_state;
    can_nm_autosar.state.nm_state = NM_MODE_REPEAT_MSG_IMMEDIATE;

    //can_nm_autosar.timer.nm_timer = time_ms + T_NM_TIMEOUT;//T_NM_TIMEOUT;   //kcy edit 20240823 nm报文只有接收或发送时才能更新
    can_nm_autosar.timer.repeat_timer = time_ms + T_REPEAT_MESSAGE;

    can_nm_autosar.pdu_tx.timeout = T_NM_ImmediateCycleTime;
    can_nm_autosar.pdu_tx.cnt = N_ImmediateNM_TIMES;
    can_nm_autosar.pdu_tx.enble = 1 ;

    nm_can_state_set(port, 1);   //pdu 发送标志位置1
    return 0;
}

/*****************************************************************************
 *Function   :can_nm_as_switch_in_repeat_msg
 *Description:切换到（正常）重复消息状态
 *Notes      :
 * @param[in]           unsigned port       端口号
 * @return              unsigned time_ms    事件时间
 ****************************************************************************/
int can_nm_as_switch_in_repeat_msg(unsigned char port,unsigned time_ms)
//切换到（正常）重复消息状态
{
    switch(can_nm_autosar.state.nm_state)
    {
        case NM_MODE_NORMAL:
            can_nm_autosar.state.nm_state_switch = NM_SWITCH_RM_FROM_NORMAL;
            Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH! GO TO REPEAT MESSAGE STATE  FROM NORMAL\r\n");
            break;
        case NM_MODE_READY_SLEEP:
            can_nm_autosar.state.nm_state_switch = NM_SWITCH_RM_FROM_READYSLEEP;
            Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH! GO TO REPEAT MESSAGE STATE  FROM READY SLEEP\r\n");
            break;
        case NM_MODE_PRE_SLEEP:
            can_nm_autosar.state.AWB = NM_WAKEUP_PASSIVE;
            can_nm_autosar.state.wakeup_source = NM_WAKEUP_SRC_WakedUpByNetwork;
            can_nm_autosar.state.nm_state_switch = NM_SWITCH_RM_FROM_PRESLEEP;
            //can_state_set(port,CAN_STATE_NM_DISABLE_BC,false);//enble send bc pdu;
            Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH! GO TO REPEAT MESSAGE STATE FROM PREPARE SLEEP\r\n");
            break;
        case NM_MODE_BUS_SLEEP:
            can_D_Init(port);  //can port switch to normal mode!
            can_nm_autosar.state.AWB = NM_WAKEUP_PASSIVE;
            can_nm_autosar.state.wakeup_source = NM_WAKEUP_SRC_WakedUpByNetwork;
            can_nm_autosar.state.nm_state_switch = NM_SWITCH_RM_FROM_SLEEP;
            //can_state_set(port,CAN_STATE_NM_DISABLE_BC,false);
            Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH! GO TO REPEAT MESSAGE STATE FROM BUS SLEEP\r\n");
            break;

        default:break;
    }

    if(can_nm_autosar.state.nm_state == NM_MODE_REPEAT_MSG_IMMEDIATE)
    {
        Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH!GO TO NORMAL REPEAT MESSAGE STATE FROM IMMEDIATE MSG\r\n");
    }
    else
    {
        //can_nm_autosar.timer.nm_timer = time_ms + T_NM_TIMEOUT;//;  //kcy edit 20240823 nm报文只有接收或发送时才能更新
        can_nm_autosar.timer.repeat_timer = time_ms + T_REPEAT_MESSAGE;
    }

    can_nm_autosar.pdu_tx.timeout = T_NM_MessageCycle;
    can_nm_autosar.state.last_nm_state = can_nm_autosar.state.nm_state;
    can_nm_autosar.state.nm_state = NM_MODE_REPEAT_MSG;
    can_nm_autosar.pdu_tx.cnt = 0;
    can_nm_autosar.pdu_tx.enble = 1 ;

    nm_can_state_set(port, 1);

    return 0;
}

/*****************************************************************************
 *Function   :can_nm_as_switch_in_normal
 *Description:切换到正常状态
 *Notes      :
 * @param[in]           unsigned port       端口号
 * @return              unsigned time_ms    事件时间
 ****************************************************************************/
int can_nm_as_switch_in_normal(unsigned char port,unsigned time_ms)
{
    switch(can_nm_autosar.state.nm_state)
    {
        case NM_MODE_REPEAT_MSG:
            can_nm_autosar.state.nm_state_switch = NM_SWITCH_NORMAL_FROM_RM;
            Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH! GO TO NORMAL STATE  FROM REPEAT MESSAGE \r\n");
            break;
        case NM_MODE_READY_SLEEP:
            can_nm_autosar.pdu_tx.timeout = T_NM_MessageCycle;//
            can_nm_autosar.pdu_tx.cnt = 0;
            can_nm_autosar.state.nm_state_switch = NM_SWITCH_NORMAL_FROM_READYSLEEP;
            Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH! GO TO NORMAL STATE  FROM READY SLEEP\r\n");
            break;
        default:break;
    }

    can_nm_autosar.state.last_nm_state = can_nm_autosar.state.nm_state;
    can_nm_autosar.state.nm_state = NM_MODE_NORMAL;
    can_nm_autosar.pdu_tx.enble = 1 ;
    return 0;
}

/*****************************************************************************
 *Function   :can_nm_as_switch_in_ready_sleep
 *Description:切换到预睡眠状态
 *Notes      :
 * @param[in]           unsigned port       端口号
 * @return              unsigned time_ms    事件时间
 ****************************************************************************/
int can_nm_as_switch_in_ready_sleep(unsigned char port,unsigned time_ms)
{
    switch(can_nm_autosar.state.nm_state)
    {
        case NM_MODE_REPEAT_MSG:
            can_nm_autosar.state.nm_state_switch = NM_SWITCH_NORMAL_FROM_RM;
            Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH! GO TO READY SLEEP STATE  FROM REPEAT MESSAGE \r\n");
            break;
        case NM_MODE_NORMAL:
            Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH!GO TO READY SLEEP STATE FROM NORMAL\r\n");
            break;
        default:break;
    }

    can_nm_autosar.state.last_nm_state = can_nm_autosar.state.nm_state;
    can_nm_autosar.state.nm_state = NM_MODE_READY_SLEEP;
    can_nm_autosar.state.wakeup_source = NM_WAKEUP_SRC_DEFAULT; //When you leave work mode, clear the wake reasonT;离开工作模式时，清除唤醒原因
    can_nm_autosar.pdu_tx.enble = 0 ;//
    can_nm_autosar.pdu_tx.timeout = 0;

    return 0;
}

/*****************************************************************************
 *Function   :can_nm_as_switch_in_pre_sleep
 *Description:切换到准备睡眠状态
 *Notes      :
 * @param[in]           unsigned port       端口号
 * @return              unsigned time_ms    事件时间
 ****************************************************************************/
int can_nm_as_switch_in_pre_sleep(unsigned char port,unsigned time_ms)
{

    Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH! GO TO  PREPARE SLEEP STATE  FROM READY SLEEP\r\n");
    can_nm_autosar.state.rx_nm_pdus_flag = false;
    can_nm_autosar.state.last_nm_state = can_nm_autosar.state.nm_state;
    can_nm_autosar.state.nm_state = NM_MODE_PRE_SLEEP;
    //can_nm_autosar.state.AWB = NM_WAKEUP_PASSIVE;
    can_nm_autosar.state.wakeup_source = NM_WAKEUP_SRC_DEFAULT; //When you leave work mode, clear the wake reasonT;离开工作模式时，清除唤醒原因
    can_nm_autosar.timer.nm_timer = 0;
    can_nm_autosar.timer.waitbussleep_timer = T_WAIT_BUS_SLEEP + time_ms;//Turn on the sleep timer
    can_nm_autosar.pdu_tx.enble = 0;// The pre-sleep state stops sending PDU.0;休眠前状态停止发送PDU。
    can_nm_autosar.pdu_tx.timeout = 0;
    can_nm_autosar.pdu_tx.cnt = 0;

    nm_can_state_set(port, 0);
    return 0;
}

/*****************************************************************************
 *Function   :can_nm_as_switch_in_bus_sleep
 *Description:切换到睡眠状态
 *Notes      :
 * @param[in]           unsigned port       端口号
 * @return              unsigned time_ms    事件时间
 ****************************************************************************/
int can_nm_as_switch_in_bus_sleep(unsigned char port)
{

    Debug_Printf(PRINT_LEVEL_LOG, "STATE SWITCH! GO TO  BUS SLEEP STATE  FROM PREPARE SLEEP\r\n");
    can_nm_autosar.state.last_nm_state = can_nm_autosar.state.nm_state;
    can_nm_autosar.state.nm_state = NM_MODE_BUS_SLEEP;
    can_nm_autosar.state.AWB = NM_WAKEUP_PASSIVE;
    can_nm_autosar.state.wakeup_source = NM_WAKEUP_SRC_DEFAULT; //When you leave work mode, clear the wake reasonT;离开工作模式时，清除唤醒原因
    can_D_stop(port);

    app_send_once = false;  //下次进入到重复模式时，第一帧NM发出后，开启20ms内发送第一帧应用报文
    return 0;
}

/*****************************************************************************
 *Function   :can_nm_as_bus_sleep_mode
 *Description:睡眠状态
 *Notes      :
 * @param[in]           unsigned port       端口号
 * @return              unsigned time_ms    事件时间
 ****************************************************************************/
extern int sys_start_time;
//static int wakeup = 0;
int can_nm_as_bus_sleep_mode(unsigned char port,unsigned  time_ms)
{
    int ret = -1;
    static bool flag = false;    //无效唤醒标志
    static unsigned tmp_time = 0;

    if(port < CAN_PORT_MAX)
    {/*Clear and maintain resolution condition flags that are not in the state*/
     //该状态下，标志重置
        //can_nm_autosar.state.rx_uds_flag = false; //Throw away all UDS diagnostic markers
        can_nm_autosar.state.request_nm_repeat_msg_flag = false;

        if(can_nm_autosar.state.can_rx_err != false)
        {/****/
            can_nm_autosar.state.can_rx_err = false;
            can_D_Init(port);  //can port switch to normal mode!
            ret = 1;
            flag = false;
            return ret;
        }

        if(can_nm_autosar.state.local_wakeup_source)
        {
//            Debug_Printf(PRINT_LEVEL_LOG,"[on wake up] time : %d\r\n", time_ms);
            can_D_Init(port);  //can port switch to normal mode!
            can_nm_as_switch_in_rm_immediate(port,time_ms);
            ret = 0;
        }
        else if(can_nm_autosar.state.rx_nm_pdus_flag != false)
        {
            can_D_Init(port);  //can port switch to normal mode!  //kcy edit 20240823 网管唤醒can恢复
            //Debug_Printf(PRINT_LEVEL_LOG,"[valid nm wake up] time : %d\r\n", time_ms);
            can_nm_autosar.state.wakeup_source = NM_WAKEUP_SRC_WakedUpByNetwork;
//            can_nm_autosar.state.rx_nm_pdus_flag = false;  //kcy edit 20240821
            can_nm_as_switch_in_repeat_msg(port,time_ms);
//            Debug_Printf(PRINT_LEVEL_LOG,"[valid nm wake up] time : %d\r\n", time_msec());
            ret = 0;
        }

    }

    return ret;
}

/*****************************************************************************
 *Function   :can_nm_as_bus_sleep_mode
 *Description:重复状态
 *Notes      :
 * @param[in]           unsigned port       端口号
 * @return              unsigned time_ms    事件时间
 ****************************************************************************/
//static bool once_flag = false;
int can_nm_as_repeat_msg_mode(unsigned char port,unsigned  time_ms)
{
    int ret = -1;

    if(port < CAN_PORT_MAX)
    {
        can_nm_autosar.state.rx_rmb_flag = false;
//        can_nm_autosar.state.rx_nm_pdus_flag = false; //kcy edit 20240821
        can_nm_as_uds_event(time_ms);

        /*kcy add 20240612*/
        if(!can_nm_autosar.state.local_wakeup_source)
        {
            NOT_NET_REQ = 1;
//            if(!app_send_once)
//            {
//            	app_send_once = true;
//                can_sendd_scan_reset(); //在成功发送出第一帧网络管理报文后，
//                						//节点应发送出应用报文的最大时间间隔
//            }
        }
        if(!app_send_once && NOT_NET_REQ != 2)
        {
        	app_send_once = true;
            can_sendd_scan_reset(); //在成功发送出第一帧网络管理报文后，
            						//节点应发送出应用报文的最大时间间隔
        }

        if(time_leftms(can_nm_autosar.timer.repeat_timer) == 0)  //保持一段时间 T_REPEAT_MESSAGE
        {//The T_REPEAT_MESSAG timer overflows, leaving the REPEAT MESSAGE state
            can_nm_autosar.timer.repeat_timer = 0;

            if(can_nm_autosar.state.local_wakeup_source || DiagFlag /* || GetBlueState */)
            {
                can_nm_as_switch_in_normal(port,time_ms);
                NOT_NET_REQ = 2;/*kcy add 20240612*/
                ret = 1;
            }
            else
            {
            	//can_nm_autosar.timer.nm_timer = time_ms + T_NM_TIMEOUT; //kcy add 10240822，进入ready，重启2.5s定时器  //kcy edit 20240823 nm报文只有接收或发送时才能更新
                can_nm_as_switch_in_ready_sleep(port,time_ms);
                ret = 1;
            }
        }

        //(捷途)只有发送或接收nm报文时才更新nm定时器
    }

    return ret;
}

/*****************************************************************************
 *Function   :can_nm_as_repeat_msg_immediate_mode
 *Description:立即重复状态
 *Notes      :
 * @param[in]           unsigned port       端口号
 *                      unsigned time_ms    事件时间
 *                      unsigned char event 事件
 * @return
 ****************************************************************************/
int can_nm_as_repeat_msg_immediate_mode(unsigned char port,unsigned  time_ms,unsigned char event)
{
    int ret = -1;

    if(!event)
    {
        can_nm_autosar.state.rx_rmb_flag = false;
//        can_nm_autosar.state.rx_nm_pdus_flag = false; //kcy edit 20240821
        can_nm_as_uds_event(time_ms);
    }
    else
    {
        /*kcy add 20240612*/
        if(!can_nm_autosar.state.local_wakeup_source)
        {
            NOT_NET_REQ = 1;
        }
        else
        {
            NOT_NET_REQ = 2;
        }

        if(!app_send_once)
        {
        	app_send_once = true;
            can_sendd_scan_reset(); //在成功发送出第一帧网络管理报文后，
            						//节点应发送出应用报文的最大时间间隔
        }

        if(can_nm_autosar.pdu_tx.cnt >= 0)
        {
            can_nm_autosar.pdu_tx.cnt --;
            //Debug_Printf(PRINT_LEVEL_LOG,"can_nm_autosar.pdu_tx.cnt = %d\r\n", can_nm_autosar.pdu_tx.cnt);
            if(can_nm_autosar.pdu_tx.cnt <= 0)
            {
                can_nm_as_switch_in_repeat_msg(port,time_ms);
            }
        }
    }

    return ret;
}

/*****************************************************************************
 *Function   :can_nm_as_normal_mode
 *Description:正常状态
 *Notes      :
 * @param[in]           unsigned port       端口号
 *                      unsigned time_ms    事件时间
 * @return
 ****************************************************************************/
int can_nm_as_normal_mode(unsigned char port,unsigned  time_ms)
{
    int ret = -1;

//	can_nm_autosar.state.rx_nm_pdus_flag = false; //kcy edit 20240821
	can_nm_as_uds_event(time_ms);

	if(can_nm_autosar.state.request_nm_repeat_msg_flag)
	{
		can_nm_autosar.state.request_nm_repeat_msg_flag = false;
		/*request_nm_repeat_msg has higher priority than rx_rmb */
		can_nm_as_switch_in_rm_immediate(port,time_ms);

		ret = 0;

	}
	else if(can_nm_autosar.state.rx_rmb_flag)   //捷途不支持
	{
		can_nm_autosar.state.rx_rmb_flag = false;
		 can_nm_as_switch_in_repeat_msg(port,time_ms);
		 ret = 0;
	}
	else if(can_nm_autosar.state.local_wakeup_source == 0 && DiagFlag == 0/* && GetBlueState */)
	{
		can_nm_as_switch_in_ready_sleep(port,time_ms);
		ret = 1;
	}

	if(time_leftms(can_nm_autosar.timer.nm_timer) == 0)
	{
		can_nm_autosar.timer.nm_timer = time_ms + T_NM_TIMEOUT;
	}

    return ret;
}

/*****************************************************************************
 *Function   :can_nm_as_ready_sleep_mode
 *Description:预睡眠状态
 *Notes      :
 * @param[in]           unsigned port       端口号
 *                      unsigned time_ms    事件时间
 * @return
 ****************************************************************************/
int can_nm_as_ready_sleep_mode(unsigned char port,unsigned  time_ms)
{
    int ret = -1;
    static bool flag_2s = 1, flag_1s = 0;
    {
    	//Debug_Printf(PRINT_LEVEL_LOG,"can_nm_as_ready_sleep_mode in time = %d\r\n", time_ms);

        if(can_nm_autosar.state.request_nm_repeat_msg_flag)
        {
            can_nm_autosar.state.request_nm_repeat_msg_flag = false;
            /*request_nm_repeat_msg has higher priority than rx_rmb */
            can_nm_as_switch_in_rm_immediate(port,time_ms);
            ret = 0;
        }
        else if(can_nm_autosar.state.local_wakeup_source != 0 || DiagFlag != 0)
        {
            can_nm_as_switch_in_normal(port,time_ms);
            ret = 0;
        }
    	else if(can_nm_autosar.state.rx_rmb_flag)   //捷途不支持
    	{
    		can_nm_autosar.state.rx_rmb_flag = false;
    		 can_nm_as_switch_in_repeat_msg(port,time_ms);
    		 ret = 0;
    	}
        else if((time_leftms(can_nm_autosar.timer.nm_timer) == 0)
            && (time_leftms(can_nm_autosar.timer.uds_timer) == 0))
        {
        	//Debug_Printf(PRINT_LEVEL_LOG,"can_nm_as_ready_sleep_mode out time = %d\r\n", time_msec());
            can_nm_as_switch_in_pre_sleep(port,time_ms);
            ret = 1;
            flag_2s = 1;
            flag_1s = 0;
        }
    }

    return ret;
}

/*****************************************************************************
 *Function   :can_nm_as_pre_sleep_mode
 *Description:准备睡眠状态
 *Notes      :
 * @param[in]           unsigned port       端口号
 *                      unsigned time_ms    事件时间
 * @return
 ****************************************************************************/
int can_nm_as_pre_sleep_mode(unsigned char port,unsigned  time_ms)
{
    int ret = -1;
    static bool flag_2s = 1, flag_1s = 0;

	if(can_nm_autosar.state.local_wakeup_source != 0 || DiagFlag != 0)
	{
		can_nm_as_switch_in_rm_immediate(port,time_ms);
		ret = 0;
	}
	else if(can_nm_autosar.state.rx_nm_pdus_flag != false)
	{
		can_nm_autosar.state.wakeup_source = NM_WAKEUP_SRC_WakedUpByNetwork;
//		can_nm_autosar.state.rx_nm_pdus_flag = false; //kcy edit 20240821
		can_nm_as_switch_in_repeat_msg(port,time_ms);
		ret = 0;
	}
	else if(time_leftms(can_nm_autosar.timer.waitbussleep_timer) == 0 )//&& can_nm_autosar.state.during_uds_flag == false)   //每次操作后，定时器都再当前时间加固定参数；
	{                                                                    //当作比较时，定时器的数减去当前的时间，未超时则大于0， 超时则小于0（转换成等于0）
		can_nm_autosar.timer.waitbussleep_timer = 0;

		can_nm_as_switch_in_bus_sleep(port);
		ret = 1;
	}

    return ret;
}

/*
整个休眠操作实际上有 4s 的延时处理
1、准备休眠--->预休眠，此处需要 nm 超时（2s）同时 uds 超时（5s）
2、预休眠  --->休眠  ，此处需要 waitbussleep_timer 超时（2s)
*/
/*****************************************************************************
 *Function   :can_nm_autosar_main
 *Description:网络管理状态机处理
 *Notes      :
 * @param[in]           unsigned port       端口号
 *                      unsigned char state 状态
 * @return
 ****************************************************************************/
int can_nm_autosar_main(unsigned char port,unsigned char state)
{
    unsigned tiem_ms = time_msec();
    static int autosar_state_temp=NM_MODE_NONE;
    int ret = -1;
    static unsigned timer = 0;

    switch(can_nm_autosar.state.nm_state)
    {
        case NM_MODE_NONE:

        break;
        case NM_MODE_BUS_SLEEP:
          if(autosar_state_temp != NM_MODE_BUS_SLEEP)
          {
            Debug_Printf(PRINT_LEVEL_DEBUG,"NM_MODE_BUS_SLEEP:tiem_ms = %d\r\n", tiem_ms);
            autosar_state_temp=NM_MODE_BUS_SLEEP;
          }

            ret = can_nm_as_bus_sleep_mode(port,tiem_ms);
        break;
        case NM_MODE_PRE_SLEEP:  //准备休眠，休眠前操作（休眠第二步）
          if(autosar_state_temp != NM_MODE_PRE_SLEEP)
          {
             Debug_Printf(PRINT_LEVEL_DEBUG,"NM_MODE_PRE_SLEEP: tiem_ms = %d\r\n", tiem_ms);
             autosar_state_temp=NM_MODE_PRE_SLEEP;
          }

            ret = can_nm_as_pre_sleep_mode(port,tiem_ms);
        break;
        case NM_MODE_REPEAT_MSG:  //（正常）重复消息
        if(autosar_state_temp != NM_MODE_REPEAT_MSG)
          {
             Debug_Printf(PRINT_LEVEL_DEBUG,"NM_MODE_REPEAT_MSG: tiem_ms = %d\r\n", tiem_ms);
             autosar_state_temp=NM_MODE_REPEAT_MSG;
          }


            ret = can_nm_as_repeat_msg_mode(port,tiem_ms);
        break;
        case NM_MODE_REPEAT_MSG_IMMEDIATE:  //立即（快速）重复消息
        if(autosar_state_temp != NM_MODE_REPEAT_MSG_IMMEDIATE)
          {
             Debug_Printf(PRINT_LEVEL_DEBUG,"NM_MODE_REPEAT_MSG_IMMEDIATE: tiem_ms = %d\r\n", tiem_ms);
             autosar_state_temp=NM_MODE_REPEAT_MSG_IMMEDIATE;
          }


            ret = can_nm_as_repeat_msg_immediate_mode(port,tiem_ms,1);
        break;
        case NM_MODE_NORMAL:
        //Debug_Printf(PRINT_LEVEL_LOG,"NM_MODE_NORMAL: tiem_ms = %d\r\n", tiem_ms);
        if(autosar_state_temp != NM_MODE_NORMAL)
          {
             Debug_Printf(PRINT_LEVEL_DEBUG,"NM_MODE_NORMAL: tiem_ms = %d\r\n", tiem_ms);
             autosar_state_temp=NM_MODE_NORMAL;
          }

            ret = can_nm_as_normal_mode(port,tiem_ms);
        break;
        case NM_MODE_READY_SLEEP:  //准备休眠（休眠第一步）
            if(autosar_state_temp != NM_MODE_READY_SLEEP)
          {
             Debug_Printf(PRINT_LEVEL_DEBUG,"NM_MODE_READY_SLEEP: tiem_ms = %d\r\n", tiem_ms);
             autosar_state_temp=NM_MODE_READY_SLEEP;
          }

            ret = can_nm_as_ready_sleep_mode(port,tiem_ms);
        break;
        default : break;
    }

    if(0 != can_nm_autosar.pdu_tx.enble)
    {
        if(!ret)
        {//frist tx nm pdu
        	if(/*wakeup <= 1 && */!can_nm_autosar.state.local_wakeup_source)
        	{
        		timer = can_nm_autosar.pdu_tx.timeout + tiem_ms;
             	can_nm_as_pdu_tx(port,state);
        	}
        }
        else if((0 != can_nm_autosar.pdu_tx.timeout) && (time_leftms(timer) == 0))
        {
            if(can_nm_autosar.state.nm_state ==  8 && (can_nm_autosar.pdu_tx.cnt == 11))// || can_nm_autosar.pdu_tx.cnt == 0))
            {

            }
            else
            {
              ret = can_nm_as_pdu_tx(port,state);
            }

			timer = can_nm_autosar.pdu_tx.timeout + tiem_ms;
			can_nm_autosar.timer.nm_timer = tiem_ms + T_NM_TIMEOUT;
        }
    }

    return ret;
}

//如此睡眠，请注意是否参考
extern uint8_t StayInBattery;
extern uint8_t g_can_rec;
extern bool BatUpFlag;
static int can_nm_delay_pm_sleep()
{
    unsigned tiem_ms = time_msec();
    static unsigned timer = 0;
    static int bus_sleep = 0;


    if(StayInBattery == 1)
    {
    	static int sleep_cnt1 = 0;
		sleep_cnt1 ++;
		if(sleep_cnt1 % 500 == 0 && sleep_cnt1 != 0)
		{
			timer = 0;
			bus_sleep = 0;
			Debug_Printf(PRINT_LEVEL_LOG,"Collision, emergency power supply!!!\r\n");
		}

    	return 1;
    }

    uint8_t wakeSource = ((wakeup_source_mask_cycle & ON_WAKEUP_EVENT) ? 1 : 0);
    if(!wakeSource)
    {
        if(timer == 0)
        {
            timer = tiem_ms + 60000;
            bus_sleep = time_msec();
        }

//        if(can_nm_autosar.state.last_nm_state == NM_MODE_PRE_SLEEP)
        if(1)
        {
        	static int sleep_cnt = 0;
        	sleep_cnt ++;
        	if(sleep_cnt % 50 == 0 && sleep_cnt != 0 && BatUpFlag)
        	{
        		Debug_Printf(PRINT_LEVEL_LOG,"not wake up, go to sleep (%d). \r\n", (time_msec() - bus_sleep) / 1000);
        		sleep_cnt = 0;
        	}
        	if(g_can_rec)
        	    {
        	    	sleep_cnt = 0;
        	    	timer = tiem_ms + 60000;
					bus_sleep = time_msec();
        	    	g_can_rec = 0;
        	}
        }

        if(time_leftms(timer) == 0)
        {
            return 0;
        }
    }
    else
    {
        timer = 0;
        bus_sleep = 0;
    }

    return 1;
}

TickType_t xLastWakeTime;
extern uint8_t wakeup_source_mask_cycle;

extern uint8_t bt_moudle_ota, tt_moudle_ota;
extern int uds_7D0_timeout,uds_750_cnt, uds_7D0_cnt;
void CAN_NM_task(void* pvParameters)
{
    Debug_Printf(PRINT_LEVEL_LOG,"CANFD_Task 3----->CAN_NM_task running. \r\n");
//    can_nm_autosar_init();
    //vTaskDelay(1000UL);

    while(1)
    {
        if (PamBuffer.BootValid == 0x01 || PamBuffer.BootValid == 0x02)//写boot期间
        {
            vTaskDelay(20UL);
            continue;
        }
        
        //新增加on线唤醒功能：
//        can_nm_as_wakeup_event_callback(WAKEUP_SRC_ON, (wakeup_source_mask_cycle >  1 ? 1 : 0));

//        can_nm_autosar_main(0, 0);
        if(!can_nm_delay_pm_sleep() && (Get_VIN_VOL() > MAIN_POWER_FAILURE) && (tt_moudle_ota != 1) && (bt_moudle_ota != 1))
        {
            /*
             * 休眠时，清除本次ECALL触发存储状态（flash）
             */
    		Debug_Printf(PRINT_LEVEL_LOG,"\ngo to sleep, ECALL triggers end recording .\r\n");
    		PamBuffer.bat_param_mon = 0x00;

        	 Debug_Printf(PRINT_LEVEL_LOG,"uds_7D0_timeout %d, uds_750_cnt %d, uds_7D0_cnt %d, PamBuffer.bat_param_mon %d.\r\n", uds_7D0_timeout,uds_750_cnt, uds_7D0_cnt, PamBuffer.bat_param_mon);
             m_log("uds_7D0_timeout %d, uds_750_cnt %d, uds_7D0_cnt %d, PamBuffer.bat_param_mon %d.\r\n", uds_7D0_timeout,uds_750_cnt, uds_7D0_cnt, PamBuffer.bat_param_mon);
     		write_param();
            all_pow_close();  //睡眠操作
        }
        vTaskDelay(20UL);
    }
}




//用于 shell 命令查询状态
void shcmd_autosarinfo()
{

    Debug_Printf(PRINT_LEVEL_LOG, "wakeup_source: %d \n", can_nm_autosar.state.wakeup_source);

    Debug_Printf(PRINT_LEVEL_LOG, "remainwakeup_source: %d\n", can_nm_autosar.state.remainwakeup_source);
    Debug_Printf(PRINT_LEVEL_LOG, "local_wakeup_source: %d\n", can_nm_autosar.state.local_wakeup_source);
    Debug_Printf(PRINT_LEVEL_LOG, "can_nm_autosar.state.wakeup_source: %d\n", can_nm_autosar.state.wakeup_source);

}
