#ifndef GPIO_INTERFACE_H_
#define GPIO_INTERFACE_H_

#include "../midware/pm/power.h"
#include "Siul2_Port_Ip.h"
#include "Siul2_Dio_Ip.h"

extern void write_gpio_output(Siul2_Dio_Ip_GpioType * const base, Siul2_Dio_Ip_PinsChannelType pin, POWER_STATE value);
extern bool read_gpio(Siul2_Dio_Ip_GpioType * const base, Siul2_Dio_Ip_PinsChannelType pin);
extern void toggle_gpio_output(Siul2_Dio_Ip_GpioType * const base, Siul2_Dio_Ip_PinsChannelType pin);

#endif /* GPIO_INTERFACE_H_ */
