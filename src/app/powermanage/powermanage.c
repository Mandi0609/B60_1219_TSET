#include "global.h"
#include "timers.h"
#include "semphr.h"
#include "Power_Ip.h"
#include "Clock_Ip.h"
//#include "Power_Ip_BOARD_InitPeripherals_PBcfg.h"
#include "Wkpu_Ip.h"
#include "../midware/pm/power.h"
#include "candbc_set.h"

extern int WriteIntWorkFlash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);
#include "../midware/flash/flash.h"
extern Param_Info PamBuffer;
extern uint32_t Get_VIN_VOL();
extern uint32_t Get_BAT_VOL();
extern xSemaphoreHandle NOT_VIN_SLEEP_SEM;
extern void BAT_POWER_CLOSE();
//
#define WKUP_USE_FAST (0U)
#define WKPU_INST      				0U   /*!< WKPU instance used - 0                */


void FastWkup_Config(void)
{
#if WKUP_USE_FAST
	IP_DCM_GPR->DCMRWF5 = (uint32_t )VectorTable |  /* Vector table address for Fast Standby Exit */
					   	   0x00000001UL;             /* Enable Fast Standby Exit */
	IP_DCM_GPR->DCMRWF2 |= 0x00000040UL |  /* Bypass SIRC trimming on standby exit */
	                    DCM_GPR_DCMRWF2_PMC_TRIM_RGM_DCF_BYP_STDBY_EXT_MASK |  /* bypass the PMC trimming and RGM DCF loading on standby exit */
						DCM_GPR_DCMRWF2_FIRC_TRIM_BYP_STDBY_EXT_MASK |  /* Bypass FIRC trimming on standby exit */
						DCM_GPR_DCMRWF2_DCM_SCAN_BYP_STDBY_EXT_MASK;  /* bypass the DCM scanning on standby exit */
#else
	IP_DCM_GPR->DCMRWF5 = 0x00000000UL;  /* Enable normal Standby Exit */
#endif


#if (1 == RTC_WAKEUP)
	/* RTC configuration */
	Rtc_Ip_Init(RTC_INST, &RTC_0_InitConfig_PB);
	Rtc_Ip_StartTimer(RTC_INST, RTC_TRIGGER_LPCMP_TIME*3);
#endif

#if (1 == RTI_WAKEUP)
	/* RTI configuration */
	Pit_Ip_Init(0, &PIT_0_InitConfig_PB);
	Pit_Ip_InitChannel(0, &PIT_0_ChannelConfig_PB[0]);
	Pit_Ip_EnableChannelInterrupt(0, 4);
	Pit_Ip_StartChannel(0, 4, RTC_TRIGGER_LPCMP_TIME*5);
#endif

#if (1 == SWT_WAKEUP)

	/*初始化SWT */
	Swt_Ip_Init(0, &Swt_Ip_1_Cfg0);
//	Swt_Ip_StartTimer(0);
#endif

//	/* WKPU configuration */
//	Wkpu_Ip_Init(WKPU_INST, &Wkpu_Ip_Config_PB_BOARD_InitPeripherals);
//
//	for(int i = 0; i < 7; i++)
//	{
//		Wkpu_Ip_EnableInterrupt(WKPU_INST, Wkpu_Ip_ChannelConfig_PB_BOARD_InitPeripherals[i].hwChannel);
//	}
}

static void EntryStandby(void)
{

//    /* Switch to FIRC clock */
//    Clock_Ip_Init(&Clock_Ip_aClockConfig[1]);
//    while(CLOCK_IP_SUCCESS == CLOCK_IP_ERROR);
//
//
//    /* 使能standby sirc */
//    Clock_Ip_EnableSircInStandby();
//
//    /* STANDBY IO configurations */
//    /* standby 期间维持引脚配置 */
//    IP_DCM_GPR->DCMRWF1 &= ~DCM_GPR_DCMRWF1_STANDBY_IO_CONFIG_MASK;
//
////    IP_SIUL2->MSCR[196] |=  (1<<21);        //保持lpuart15 tx 输出高电平
////    IP_SIUL2-> GPDO196 = 1;
//
//    FastWkup_Config();
//
//    /* Enter Standby Mode */
//    Power_Ip_SetMode(&Power_Ip_aModeConfigPB[1]);




	/* 切换系统时钟到低功耗时钟 FIRC/SIRC clock */
		Clock_Ip_Init(&Clock_Ip_aClockConfig[1]);

		/* WKPU模块配置唤醒源，使能中断 */
		Wkpu_Ip_Init(WKPU_INST, &Wkpu_Ip_Config_PB);
		/* 使能唤醒中断 */
		Wkpu_Ip_EnableInterrupt(WKPU_INST, Wkpu_Ip_ChannelConfig_PB[0].hwChannel);
		Wkpu_Ip_EnableInterrupt(WKPU_INST, Wkpu_Ip_ChannelConfig_PB[1].hwChannel);
		Wkpu_Ip_EnableInterrupt(WKPU_INST, Wkpu_Ip_ChannelConfig_PB[2].hwChannel);
		Wkpu_Ip_EnableInterrupt(WKPU_INST, Wkpu_Ip_ChannelConfig_PB[3].hwChannel);
		Wkpu_Ip_EnableInterrupt(WKPU_INST, Wkpu_Ip_ChannelConfig_PB[4].hwChannel);
		Wkpu_Ip_EnableInterrupt(WKPU_INST, Wkpu_Ip_ChannelConfig_PB[5].hwChannel);
		Wkpu_Ip_EnableInterrupt(WKPU_INST, Wkpu_Ip_ChannelConfig_PB[6].hwChannel);
		/* MCU 切换到低功耗模式*/
		Power_Ip_SetMode(&Power_Ip_aModeConfigPB[1]);

}
 /*****************************************************************************
 *Function   :       POWER_sleep_mode
 *Description:       进入低功耗模式
 *****************************************************************************/
void POWER_sleep_mode()
{
	PowerCtrlX(CAN_STB_1042, 1);
	PowerCtrlX(CAN_STB_1042, 0);
//    Debug_Printf(PRINT_LEVEL_LOG,"not recv 0x510 (8s), now sleep!!!\r\n",pcTaskGetName(NULL));
//    PowerDown();
//    BAT_POWER_CLOSE();

    //进入StandyBy模式
	EntryStandby();
                
}

 /*****************************************************************************
 *Function   :       POWER_CLOSE_handler
 *Description:       关闭电池
 *****************************************************************************/
TimerHandle_t POWER_CLOSE_timer;
void POWER_CLOSE_handler(TimerHandle_t pxTimer)
{
    Debug_Printf(PRINT_LEVEL_LOG,"now all power close!!!\r\n");
    BAT_POWER_CLOSE();
    //xSemaphoreGive(NOT_VIN_SLEEP_SEM);
}
 /*****************************************************************************
 *Function   :       Modules_POWER_CLOSE_handler
 *Description:       再次检测主电，关闭模块供电
 *****************************************************************************/
void Modules_POWER_CLOSE_handler(TimerHandle_t pxTimer)
{
//    uint32_t vol = Get_VIN_VOL()/1000;
    if(Get_VIN_VOL() <= MAIN_POWER_FAILURE && Get_BAT_VOL() > 10)
    {
        Debug_Printf(PRINT_LEVEL_LOG,"not VIN, now Modules power close!!!\r\n");

        MODULEPowerDown();
//        PowerDown();

        POWER_CLOSE_timer = xTimerCreate("POWER_CLOSE", pdMS_TO_TICKS(12000), pdFALSE, (void*)5, POWER_CLOSE_handler);
        if (POWER_CLOSE_timer != NULL)
        {
            xTimerStart(POWER_CLOSE_timer, 0);    // 启动定时器
        }
    }
    else
    {
        xSemaphoreGive(NOT_VIN_SLEEP_SEM);
    }
}
 /*****************************************************************************
 *Function   :       POWER_close_mode
 *Description:       进入关机模式
 *****************************************************************************/
void POWER_close_mode()
{
    Debug_Printf(PRINT_LEVEL_LOG, "now!Enter power down save\r\n");
    write_param();

    POWER_CLOSE_timer = xTimerCreate("POWER_CLOSE", pdMS_TO_TICKS(3000), pdFALSE, (void*)5, Modules_POWER_CLOSE_handler);
    if (POWER_CLOSE_timer != NULL)
    {
        xTimerStart(POWER_CLOSE_timer, 0);    // 启动定时器
    }
}
