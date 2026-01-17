#ifndef ADC_MW_H_
#define ADC_MW_H_

extern void adc_init();
extern void adc_run();
extern uint32_t Get_ADC_VOL();
extern uint32_t Get_BAT_VOL();
extern uint32_t Get_VIN_VOL();
extern uint32_t Get_BAT_Resistance();
extern BAT_STATUS Get_BAT_status();
extern VIN_STATUS check_vin_status();
extern GNSS_ANT_STATUS check_gps_ant();
extern TT_ANT_STATUS check_TT_ant();
extern  VIN_POWER_STATUS check_vin_power_status();

#define ADC_VREF_VOL (3300U)
#define ADC_CONVER    (1<<14)

#define VIN_ADC_VOL      	(VIN_ADC*ADC_VREF_VOL/ADC_CONVER)
#define VCC_ADC_VOL       	(VCC_ADC*ADC_VREF_VOL/ADC_CONVER)
#define V4V_ADC_VOL			(V4V_ADC*ADC_VREF_VOL/ADC_CONVER)
#define V3V3_ADC_VOL		(V3V3_ADC*ADC_VREF_VOL/ADC_CONVER)
#define BAT_ADC_VOL			(BAT_VOL*ADC_VREF_VOL/ADC_CONVER)
#define BAT_TEMP_VOL		(BAT_TEMP*ADC_VREF_VOL/ADC_CONVER)
#define GPS_ADC_VOL			(GPS_ADC*ADC_VREF_VOL/ADC_CONVER)
#define TT_ANT_ADC_VOL		(TT_ANT_ADC*ADC_VREF_VOL/ADC_CONVER)


#endif /* ADC_MW_H_ */
