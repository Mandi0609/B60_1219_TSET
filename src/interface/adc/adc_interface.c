
#include <string.h>
#include "sbox_driver.h"


#include <global.h>
#include "./adc_interface.h"




//volatile uint16 data;
//volatile boolean notif_triggered = FALSE;

extern uint32_t adc_out[8];

//void Adc0EndOfChainNotif()
//{
////		TT_ANT_ADC = Adc_Sar_Ip_GetConvData(ADCHWUNIT_1_INSTANCE, TT_ANT_ADC_CH);
//}

void AdcEndOfChainNotif(void)
{
	/* 中断函数触发标志位置1 */
//    notif_triggered = TRUE;
    /* 获取ADC数据 */
	VIN_ADC = Adc_Sar_Ip_GetConvData(ADCHWUNIT_0_INSTANCE, VIN_ADC_CH);
	VCC_ADC = Adc_Sar_Ip_GetConvData(ADCHWUNIT_0_INSTANCE, VCC_ADC_CH);
	V4V_ADC = Adc_Sar_Ip_GetConvData(ADCHWUNIT_0_INSTANCE, V4V_ADC_CH);
	V3V3_ADC = Adc_Sar_Ip_GetConvData(ADCHWUNIT_0_INSTANCE, V3V3_ADC_CH);
	BAT_VOL = Adc_Sar_Ip_GetConvData(ADCHWUNIT_0_INSTANCE, BAT_VOL_CH);
	BAT_TEMP = Adc_Sar_Ip_GetConvData(ADCHWUNIT_0_INSTANCE, BAT_TEMP_CH);
	GPS_ADC = Adc_Sar_Ip_GetConvData(ADCHWUNIT_0_INSTANCE, GPS_ADC_CH);
	TT_ANT_ADC = Adc_Sar_Ip_GetConvData(ADCHWUNIT_0_INSTANCE, TT_ANT_ADC_CH);

}
extern uint8_t g_sleep_flag;
void adc_run_interface(uint32_t* adc_out)
{
	if(1 == g_sleep_flag)
	{
		return;
	}
//	notif_triggered = FALSE;
	/* 软件启动注入转换 */
	Adc_Sar_Ip_StartConversion(ADCHWUNIT_0_INSTANCE, ADC_SAR_IP_CONV_CHAIN_INJECTED);
//	Adc_Sar_Ip_StartConversion(ADCHWUNIT_1_INSTANCE, ADC_SAR_IP_CONV_CHAIN_INJECTED);
//	printf("inject conversion result = %d\r\n", data);
//	    printf("inject conversion voltage = %ldmV\r\n", (uint32_t)(data *3300 / 16384));

}



/*****************************************************************************
 *Function   :Init ADC
 *Description:初始化ADC
 *Notes      :
 * @param       none
 * @return      none
 *****************************************************************************/
void adc_init_interface(void)
{
	StatusType status;
	uint8 Index;
	/* 初始化ADC */
	    status = (StatusType) Adc_Sar_Ip_Init(ADCHWUNIT_0_INSTANCE, &AdcHwUnit_0);
	    while (status != E_OK);

//	    status = (StatusType) Adc_Sar_Ip_Init(ADCHWUNIT_1_INSTANCE, &AdcHwUnit_1);
//	    	    while (status != E_OK);

	/* 校准ADC */
	for(Index = 0; Index <= 5; Index++)
	{
		status = (StatusType) Adc_Sar_Ip_DoCalibration(ADCHWUNIT_0_INSTANCE);
		if(status == E_OK)
		{
			break;
		}
	}

//	for(Index = 0; Index <= 5; Index++)
//		{
//			status = (StatusType) Adc_Sar_Ip_DoCalibration(ADCHWUNIT_1_INSTANCE);
//			if(status == E_OK)
//			{
//				break;
//			}
//		}
	/* 使能ADC中断回调函数 */
	Adc_Sar_Ip_EnableNotifications(ADCHWUNIT_0_INSTANCE, ADC_SAR_IP_NOTIF_FLAG_INJECTED_ENDCHAIN);
//	Adc_Sar_Ip_EnableNotifications(ADCHWUNIT_1_INSTANCE, ADC_SAR_IP_NOTIF_FLAG_INJECTED_ENDCHAIN);
}
