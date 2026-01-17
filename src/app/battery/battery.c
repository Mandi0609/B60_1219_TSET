#include "battery.h"
#include "global.h"
#include "../midware/pm/power.h"
#include "../midware/rtc/rtc.h"
#include "../midware/pm/power.h"
#include "../midware/adc/adc.h"

extern int getBATTemperature();
extern int WriteIntWorkFlash(uint8_t* buf, unsigned int addr, unsigned int WriteNum);
#include "../midware/flash/flash.h"
extern Param_Info PamBuffer;


#define BAT_HEALTH_CHECK_TIME (7U) //电池健康检测天数间隔
//typedef enum
//{
//    BAT_CHARGE_OFF = 0,
//    BAT_CHARGE_ON_CHECK,
//    BAT_NORMAL_CHARGE,
//    BAT_SLOWLY_CHARGE,
//    BAT_HEALTH_CHECK,
//    BAT_CHEAK,
//    BAT_VOL_CHECK,
//    BAT_TIME_CHECK,
//	BAT_ERROR,
//}BAT_MANAGE_STATUS;



//static BAT_MANAGE_STATUS bat_status = BAT_CHEAK;
//static bool BAT_HEALTH = true;
//static uint8_t bat_charge_status = BAT_CHEAK;
 /*****************************************************************************
 *Function   :       BAT_POWER_OPEN
 *Description:       开启电池供能
 *****************************************************************************/
void BAT_POWER_OPEN()
{
    PowerCtrlX(VBAT_ON, ON);

//    PowerCtrlX(VBAT_ON, OFF);
}
 /*****************************************************************************
 *Function   :       BAT_POWER_CLOSE
 *Description:       关闭电池供能
 *****************************************************************************/
void BAT_POWER_CLOSE()
{
    PowerCtrlX(VBAT_ON, OFF);
}

//void SET_BAT_status(BAT_MANAGE_STATUS status)
//{
//	if(bat_status == BAT_ERROR)
//	{
//		return ;
//	}
//	bat_status = status;
//}
 /*****************************************************************************
 *Function   :       BAT_delay_ms
 *Description:       电池充电管理延时函数
 *****************************************************************************/
//extern bool NM_ON_FLAG;
//void BAT_delay_ms(uint32_t ms)
//{
//    while(1)
//    {
//        if((getBATTemperature() == -100) || (check_vin_status() == VIN_STATUS_ERROR) || (NM_ON_FLAG == 0))
//        {
//            charge(false);
//            bat_status = BAT_ERROR;
//            break;
//        }
//        sys_msleep(100);
//        if(ms <= 100)
//        {
//            break;
//        }
//        ms = ms - 100;
//    }
//}
 /*****************************************************************************
 *Function   :       BAT_check_charge_time
 *Description:       检查充电时间函数
 *****************************************************************************/
//void BAT_check_charge_time()
//{
//    static uint32_t charge_start_time = 0;
//    int normal_charge_flag = 1;
//    if(charge_start_time == 0)
//    {
//    	struct app_rtc_time tm;
//        rtc_time_get(&tm);
//        charge_start_time = Rtc_ConvertTimeDateToSeconds(&tm);
//    }
//    else
//    {
//        struct app_rtc_time tm = {0};
//        rtc_time_get(&tm);
//        uint32_t charge_time = Rtc_ConvertTimeDateToSeconds(&tm) - charge_start_time;
//
//        if(charge_time > (8 * 60 * 60))
//        {
//            normal_charge_flag = 0;
//        }
//        else
//        {
//            normal_charge_flag = 1;
//        }
//        //Debug_Printf(PRINT_LEVEL_LOG,"charge time:%ds\r\n",charge_time);
//    }
//    if(normal_charge_flag)
//    {
//    	SET_BAT_status(BAT_NORMAL_CHARGE);
//    }
//    else
//    {
//    	SET_BAT_status(BAT_SLOWLY_CHARGE);
//    }
//
//}
 /*****************************************************************************
 *Function   :       BAT_NormalChargeStrategy
 *Description:       电池正常充电
 *****************************************************************************/
//void BAT_NormalChargeStrategy()
//{
//    charge(true);
//    BAT_delay_ms(120000);
//    if((getBATTemperature() < 0) || (getBATTemperature() > 60))
//    {
//    	SET_BAT_status(BAT_CHARGE_OFF);
//    }
//    else
//    {
//    	SET_BAT_status(BAT_TIME_CHECK);
//    }
//}
 /*****************************************************************************
 *Function   :       BAT_SlowlyChargeStrategy
 *Description:       电池涓流充电
 *****************************************************************************/
//void BAT_SlowlyChargeStrategy()
//{
//    charge(true);
//    BAT_delay_ms(5000);
//    charge(false);
//    BAT_delay_ms(55000);
//    BAT_delay_ms(600000);//等待10分钟
//    if((getBATTemperature() < 0) || (getBATTemperature() > 60))
//    {
//    	SET_BAT_status(BAT_CHARGE_OFF);
//    }
//    else
//    {
//    	SET_BAT_status(BAT_HEALTH_CHECK);
//    }
//}
 /*****************************************************************************
 *Function   :       BAT_check
 *Description:       检查充电条件
 *****************************************************************************/
//void BAT_check()
//{
//    if((check_vin_status() == VIN_STATUS_OK) && (Get_BAT_status() == BAK_NORMAL))
//    {
//    	SET_BAT_status(BAT_CHARGE_ON_CHECK);
//    }
////    else
////    {
////        bat_status = BAT_CHARGE_OFF;
////    }
//
//}


 /*****************************************************************************
 *Function   :       BAT_cal_ri
 *Description:       计算电池内阻值
 *****************************************************************************/
//int BAT_cal_ri(uint32_t BAT_OPEN_vol, uint32_t BAT_CLOSE_vol)
//{
//    return (BAT_OPEN_vol - BAT_CLOSE_vol)*10/BAT_CLOSE_vol;
//}
 /*****************************************************************************
 *Function   :       BAT_discharge
 *Description:       电池0.5秒放电
 *****************************************************************************/
//void BAT_discharge()
//{
//    PowerCtrlX(BAT_K, 1);
//    BAT_delay_ms(500);
//    PowerCtrlX(BAT_K, 0);
//}

 /*****************************************************************************
 *Function   :       BAT_check_health
 *Description:       电池寿命检测
 *****************************************************************************/
//void BAT_check_health()
//{
//    int ri  = 0;
//    uint32_t BAT_OPEN_vol = 0;
//    uint32_t BAT_CLOSE_vol = 0;
//    BAT_OPEN_vol = Get_BAT_VOL();
//    BAT_discharge();
//    BAT_CLOSE_vol = Get_BAT_VOL();
//    ri = BAT_cal_ri(BAT_OPEN_vol, BAT_CLOSE_vol);
//
//    uint8_t ri_cnt = PamBuffer.bat_param.cnt;
//    if(ri_cnt >= 100)
//    {
//        ri_cnt = 10;
//    }
//    ri_cnt++;
//    memcpy(&PamBuffer.bat_param.ri[ri_cnt%10], &ri, sizeof(ri));
//    memcpy(&PamBuffer.bat_param.cnt, &ri_cnt, sizeof(ri_cnt));
//    write_param();
//
//
//}
 /*****************************************************************************
 *Function   :       BAT_check_health_time
 *Description:       电池检测天数间隔检查
 *****************************************************************************/
//void BAT_check_health_time()
//{
//    struct app_rtc_time tm = {0};
//    rtc_time_get(&tm);
//    if(PamBuffer.bat_param.year == 0)
//    {
//        memcpy(&PamBuffer.bat_param.year, &tm.tm_year, sizeof(tm.tm_year));
//        memcpy(&PamBuffer.bat_param.mon, &tm.tm_mon, sizeof(tm.tm_mon));
//        memcpy(&PamBuffer.bat_param.day, &tm.tm_mday, sizeof(tm.tm_mday));
//        write_param();
//    }
//    else
//    {
//        if(PamBuffer.bat_param.year <= tm.tm_year)
//        {
//            if(((((tm.tm_year - PamBuffer.bat_param.year) * 12) + tm.tm_mon - PamBuffer.bat_param.mon) * 30 + tm.tm_mday - PamBuffer.bat_param.day) >= BAT_HEALTH_CHECK_TIME)
//            {
//                memcpy(&PamBuffer.bat_param.year, &tm.tm_year, sizeof(tm.tm_year));
//                memcpy(&PamBuffer.bat_param.mon, &tm.tm_mon, sizeof(tm.tm_mon));
//                memcpy(&PamBuffer.bat_param.day, &tm.tm_mday, sizeof(tm.tm_mday));
//                write_param();
//                BAT_check_health();
//            }
//        }
//    }
//    SET_BAT_status(BAT_SLOWLY_CHARGE);
//}
 /*****************************************************************************
 *Function   :       BAT_check_vol
 *Description:       检查电池电压
 *****************************************************************************/
//void BAT_check_vol()
//{
//    if(Get_BAT_VOL() > 4020)
//    {
//    	SET_BAT_status(BAT_HEALTH_CHECK);
//    }
//    else
//    {
//    	SET_BAT_status(BAT_TIME_CHECK);
//    }
//
//}
 /*****************************************************************************
 *Function   :       BAT_charge_off
 *Description:       电池充电关闭
 *****************************************************************************/
//void BAT_charge_off()
//{
//    charge(false);
//    SET_BAT_status(BAT_CHEAK);
//}
 /*****************************************************************************
 *Function   :       BAT_charge_on
 *Description:       开启充电条件检查
 *****************************************************************************/
//void BAT_charge_on_check()
//{
//    if((getBATTemperature() < 0) || (getBATTemperature() > 50))
//    {
//        BAT_delay_ms(300000);//等待5分钟
//        //bat_status = BAT_CHEAK;
//    }
//    else
//    {
//    	SET_BAT_status(BAT_VOL_CHECK);
//    }
//}
//
//
//void BAT_error_check()
//{
//	charge(false);
//	if((Get_BAT_status() == BAK_NORMAL) && (check_vin_status() == VIN_STATUS_OK) && (NM_ON_FLAG == 1))
//	{
//		bat_status = BAT_CHEAK;
//	}
//	else
//	{
//		vTaskDelay(1000UL);
//	}
//}
//
//
//void BAT_charge_status_printf()
//{
//	if(bat_status == BAT_SLOWLY_CHARGE)
//	{
//		if(bat_charge_status != BAT_SLOWLY_CHARGE)
//		{
//			bat_charge_status = BAT_SLOWLY_CHARGE;
//			Debug_Printf(PRINT_LEVEL_DEBUG,"Trickle charge, vol:%dmv ,tmp:%d\r\n",Get_BAT_VOL(),getBATTemperature());
//		}
//	}
//	else if((bat_status == BAT_CHARGE_OFF) || (bat_status == BAT_ERROR))
//	{
//		if(bat_charge_status != BAT_CHARGE_OFF)
//		{
//			bat_charge_status = BAT_CHARGE_OFF;
//			Debug_Printf(PRINT_LEVEL_DEBUG,"stop charge, vol:%dmv ,tmp:%d\r\n",Get_BAT_VOL(),getBATTemperature());
//		}
//	}
//	else if(bat_status == BAT_NORMAL_CHARGE)
//	{
//		if(bat_charge_status != BAT_NORMAL_CHARGE)
//		{
//			bat_charge_status = BAT_NORMAL_CHARGE;
//			Debug_Printf(PRINT_LEVEL_DEBUG,"standard charge, vol:%dmv ,tmp:%d\r\n",Get_BAT_VOL(),getBATTemperature());
//		}
//	}
//
//}
 /*****************************************************************************
 *Function   :       BAT_chargedischargeStrategy
 *Description:       充电策略
 *****************************************************************************/
//void BAT_chargedischargeStrategy()
//{
//    switch (bat_status)
//    {
//        case BAT_CHEAK:
//            BAT_check();
//            break;
//        case BAT_HEALTH_CHECK:
//            BAT_check_health_time();
//            break;
//        case BAT_NORMAL_CHARGE:
//            BAT_NormalChargeStrategy();
//            break;
//        case BAT_SLOWLY_CHARGE:
//            BAT_SlowlyChargeStrategy();
//            break;
//        case BAT_VOL_CHECK:
//            BAT_check_vol();
//            break;
//        case BAT_TIME_CHECK:
//            BAT_check_charge_time();
//            break;
//        case BAT_CHARGE_OFF:
//            BAT_charge_off();
//            break;
//        case BAT_CHARGE_ON_CHECK:
//            BAT_charge_on_check();
//            break;
//        case BAT_ERROR:
//        	BAT_error_check();
//        default:
//            break;
//    }
//
//}
 /*****************************************************************************
 *Function   :       BAT_get_health
 *Description:       获取电池健康状态
 *****************************************************************************/
//bool BAT_get_health()
//{
//    if(PamBuffer.bat_param.cnt > 10)//前10次不计算健康状态
//    {
//        int bat_health_cnt = 0;
//        for(int i = 0; i < 10; i++)
//        {
//            if(PamBuffer.bat_param.ri[i] > 2)
//            {
//                bat_health_cnt++;
//            }
//        }
//        if(bat_health_cnt >= 8)
//        {
//            BAT_HEALTH = false;
//        }
//        else
//        {
//            BAT_HEALTH = true;
//        }
//    }
//    return BAT_HEALTH;
//}

