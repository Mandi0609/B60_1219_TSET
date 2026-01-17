#ifndef CANDBC_H_
#define CANDBC_H_

#include <stdint.h>
#include "global.h"

int32_t Set_SBox_CANID_0x5AB(void);
int32_t Set_SBox_CANID_0x548(void);
int32_t Set_SBox_CANID_Test(void);
int32_t Send_SBox_CANID_0x547(void);
int32_t Set_SBox_CANID_0x5C3(ECALL_STATE_t ecallState);
void Send_SBox_CANID_0x54E_MAC(uint8_t mode);
void Send_SBox_CANID_0x54E_VIN(uint8_t mode);
void UpdateSboxStatus(SBOX_ST st, short val);
short GetSboxStatus(SBOX_ST st);

#endif // !CANDBC_H_