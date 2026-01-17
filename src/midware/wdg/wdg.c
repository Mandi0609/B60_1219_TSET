#include "wdg.h"
#include "Swt_Ip.h"
#include "Cache_Ip.h"

/* SWT instance used - 0 */
#define SWT_INST   	0U
/* 数据存放到standby */
/*__attribute__ ((section(".m_interrupt_code_ram"), aligned(32))) */volatile uint32_t BackUpData[4] = {0,1,2,3};

/**
* @brief        SwtCallbackNotif
* @details      callback
*/
void SwtCallbackNotif(void)
{
	/* 看门狗超时后记录重要数据 */
	BackUpData[0] = 0x1234;
	/* 本例程MPU定义standby ram区域为cache区域，
	 * 需调用该函数，将cache中的内容更新到真实的物理地址中 */
//	Cache_Ip_CleanByAddr(CACHE_IP_DATA, false, (const uint32)&BackUpData[0], 1);
}

void driverWDGInit(void)
{
	/*初始化SWT */
	    Swt_Ip_Init(SWT_INST, &Swt_Ip_Cfg0);
}

void driverWDGEnable(void)
{
	Swt_Ip_Init(SWT_INST, &Swt_Ip_Cfg0);
}
void driverWDGDisable(void)
{
	Swt_Ip_Deinit(SWT_INST);
}
void driverWDGFeed(void)
{
	/* 不喂狗进入中断备份数据 */
	        Swt_Ip_Service(SWT_INST);
}
