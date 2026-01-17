#ifndef POWER_MW_H_
#define POWER_MW_H_

#include <stdbool.h>


#define CAN_WAKEUP_EVENT (1 << 0)
#define BT_WAKEUP_EVENT  (1 << 1)
#define ON_WAKEUP_EVENT  (1 << 2)
#define ACC_WAKEUP_EVENT (1 << 3)

typedef enum
{
	BT_RST,
	BT_PWR_EN,
	BT_PCM_TTL_EN,
	CAN_STB_1042,
	CAN_EN_1043,
	CAN_WAKE_1043,
	PWR_MODE,
	V3V3_EN,
	V1V8_EN,
	HM1310_UART_EN,
	AP_WAKEUP_BB,
	AP_SLEEP_BB,
	SCM_ON,       //TT_PWR_KEY
	RESET_SCM,     //TT_RESET
	HL1310_USB_BOOT,
	GPS_PWR_EN,
	GPS_ANT_PWR_EN,
	RESET_GPS,
	VIN_ADC_EN,
	V4V_EN,
	BAT_ADC_EN,
	BAT_K,
	VBAT_ON,
	CHARGE_EN,
	WDI_EN,
	WDI,
	TT_ANT_PWR_EN,

    
}MCU_DEVICE;

typedef enum
{
    OFF = 0,
    low = 0,
    ON = 1,
    high = 1
}POWER_STATE;


extern void PowerInit(void);
extern void ADC_EN();
extern void BATTemperature_refresh();
extern int getBATTemperature();
extern void TT_init();
extern void sys_reset(void);
extern void PowerDown(void);
extern void MODULEPowerDown(void);
extern void PowerCtrlX(MCU_DEVICE device,POWER_STATE state);
void bt_reset_4();
void bt_reset_3();
void bt_reset_2();
void bt_reset_1();
extern void on_line_check();
extern void charge(bool state);
extern void getwakeup();
#endif /* POWER_MW_H_ */
