
#include <string.h>
#include <global.h>
#include "../interface/adc/adc_interface.h"
#include "adc.h"
#include "candbc_set.h"


uint32_t adc_out[8] = {0};



#define VIN_COMPENSATION  1000  // 电压补偿(mv)

uint32_t Get_ADC_VOL()
{
    Debug_Printf(PRINT_LEVEL_LOG,"V3V3_ADC   :%5d	%dmv\r\n",V3V3_ADC, V3V3_ADC_VOL);
    Debug_Printf(PRINT_LEVEL_LOG,"V4V_ADC    :%5d 	%dmv\r\n",V4V_ADC, V4V_ADC_VOL);
    Debug_Printf(PRINT_LEVEL_LOG,"VCC_ADC    :%5d 	%dmv\r\n",VCC_ADC, VCC_ADC_VOL);
    Debug_Printf(PRINT_LEVEL_LOG,"BAT_TEMP   :%5d 	%dmv\r\n",BAT_TEMP, BAT_TEMP_VOL);
    Debug_Printf(PRINT_LEVEL_LOG,"BAT_VOL    :%5d 	%dmv\r\n",BAT_VOL, BAT_ADC_VOL);
    Debug_Printf(PRINT_LEVEL_LOG,"GPS_ADC    :%5d 	%dmv\r\n",GPS_ADC, GPS_ADC_VOL);
    Debug_Printf(PRINT_LEVEL_LOG,"TT_ANT_ADC :%5d 	%dmv\r\n",TT_ANT_ADC, TT_ANT_ADC_VOL);
    Debug_Printf(PRINT_LEVEL_LOG,"VIN_ADC    :%5d 	%dmv\r\n",VIN_ADC, VIN_ADC_VOL);
    return 1;
}

uint32_t Get_BAT_VOL()
{
    return BAT_ADC_VOL*2;//读取的电压值为分压后的
}

uint32_t Get_VIN_VOL()
{
    //return VIN_ADC*113/13*19.19/9.19;//10k电阻公式
    //return VIN_ADC*113/13;//0欧电阻公式
//	if(VIN_ADC_VOL < 100)
//		return (VIN_ADC_VOL)*11;
//	else
//    	return (VIN_ADC_VOL)*11 + VIN_COMPENSATION;
	uint32_t vin = VIN_ADC_VOL*812/62;
if(vin < 6000)
{
	vin += 1000;
}
else if(vin < 12000)
{
	vin += 900;
}
else if(vin < 20000)
{
	vin += 800;
}
else
{
	vin += 700;
}
	return vin;
}
uint32_t Get_BAT_Resistance()
{
    return 10000*BAT_TEMP_VOL/(3300-BAT_TEMP_VOL);
}
BAT_STATUS Get_BAT_status()
{
    uint32_t BAT_R = Get_BAT_Resistance();
    if(BAT_R > 1000000)//开路电阻接近无穷大
    {
//    	UpdateSboxStatus(SBOX_ST_BAT, 2);
        return BAK_OPEN;
    }
    else
    {
        if((Get_BAT_VOL() < 100) && (BAT_R < 900))
        {
            return BAK_SHORT;
        }
        else
        {
//        	UpdateSboxStatus(SBOX_ST_BAT, 0);
            return BAK_NORMAL;
        }
    }
}

GNSS_ANT_STATUS check_gps_ant()
{
    if(GPS_ADC_VOL < 50)
    {
//	      UpdateSboxStatus(SBOX_ST_GPSANT, 2);
        return GNSS_ANT_STATUS_OPEN;
    }
    else if((1600 >= GPS_ADC_VOL) && (GPS_ADC_VOL >= 50))
    {
//	      UpdateSboxStatus(SBOX_ST_GPSANT, 0);
        return GNSS_ANT_STATUS_OK;
    }
    else if(GPS_ADC_VOL > 1600)
    {
//	      UpdateSboxStatus(SBOX_ST_GPSANT, 1);
        return GNSS_ANT_STATUS_SHORT;
    }
    else
    {
        return GNSS_ANT_STATUS_UNKNOW;
    }
	return GNSS_ANT_STATUS_UNKNOW;
}

TT_ANT_STATUS check_TT_ant()
{
    if(TT_ANT_ADC_VOL < 50)
    {
//	      UpdateSboxStatus(SBOX_ST_TTANT, 2);
        return TT_ANT_STATUS_OPEN;
    }
    else if((TT_ANT_ADC_VOL >= 50) && (TT_ANT_ADC_VOL <= 1600))
    {
//	      UpdateSboxStatus(SBOX_ST_TTANT, 0);
        return TT_ANT_STATUS_OK;
    }
    else if (TT_ANT_ADC_VOL >= 1600)
    {
//	      UpdateSboxStatus(SBOX_ST_TTANT, 1);
        return TT_ANT_STATUS_SHORT;
    }
    else
    {
        return TT_ANT_STATUS_UNKNOW;
    }
	return TT_ANT_STATUS_UNKNOW;
}

VIN_POWER_STATUS check_vin_power_status()
{
	if((Get_VIN_VOL() >= 7000) && (Get_VIN_VOL() <= 18000))
	{
		return VIN_POWER_STATUS_NORMAL;
	}
	else if((Get_VIN_VOL() > 18000) && (Get_VIN_VOL() <= 26000))
	{
		return VIN_POWER_STATUS_HIGH_LV1;
	}
	else if(Get_VIN_VOL() > 26000)
	{
		return VIN_POWER_STATUS_HIGH_LV2;
	}
	else if((Get_VIN_VOL() >= 6500) && (Get_VIN_VOL() < 7000) )
	{
		return VIN_POWER_STATUS_LOW_LV1;
	}
	else if((Get_VIN_VOL() > 3000) && (Get_VIN_VOL() < 6500) )
	{
		return VIN_POWER_STATUS_LOW_LV2;
	}
	else if(Get_VIN_VOL() <= 3000)
	{
		return VIN_POWER_STATUS_LV2;
	}
}

VIN_STATUS check_vin_status()
{
    if((Get_VIN_VOL() > 9000) && (Get_VIN_VOL() < 16000))
    {
        return VIN_STATUS_OK;
    }
    else
    {
        return VIN_STATUS_ERROR;
    }
}


void adc_run()
{
    adc_run_interface(adc_out);
}

void adc_init()
{
    adc_init_interface();
}
