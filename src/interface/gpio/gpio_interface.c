//#include "../midware/pm/power.h"

#include "gpio_interface.h"
/*****************************************************************************
 *Function   :write_gpio_output
 *Description:写入GPIO的输出值
 *****************************************************************************/
void write_gpio_output(Siul2_Dio_Ip_GpioType * const base, Siul2_Dio_Ip_PinsChannelType pin, POWER_STATE value)
{
	Siul2_Dio_Ip_WritePin(base,  pin,  value);
}
/*****************************************************************************
 *Function   :read_gpio
 *Description:读取GPIO的值
 *****************************************************************************/
bool read_gpio(Siul2_Dio_Ip_GpioType * const base, Siul2_Dio_Ip_PinsChannelType pin)
{
    if(Siul2_Dio_Ip_ReadPin(base, pin))
    {
        return true;
    }
    else
    {
        return false;
    }
}
/*****************************************************************************
 *Function   :toggle_gpio_output
 *Description:翻转GPIO的输出值
 *****************************************************************************/
void toggle_gpio_output(Siul2_Dio_Ip_GpioType * const base, Siul2_Dio_Ip_PinsChannelType pin)
{
	Siul2_Dio_Ip_TogglePins(base, (1<<pin));
}
