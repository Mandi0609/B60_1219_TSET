#ifndef APP_STCM_SREG_H_
#define APP_STCM_SREG_H_
#include "global.h"
typedef struct {
	uint8_t version;
	uint8_t cmd_type;
	uint8_t len;
	uint8_t padding;
	//uint8_t data[136];
	struct{
		uint8_t xmla[4];
		uint8_t xml_b1[4];
		uint8_t device[12];//IT-SBOX123456789
		uint8_t xml_b2[4];
		uint8_t imei1[15];
		uint8_t xml_b3[4];
		uint8_t imei2[15];
		uint8_t xml_b4[4];
		uint8_t imsi[15];
		uint8_t xml_b5[4];
		uint8_t version[8];
		uint8_t xml_a[5];
	}strdata;
} SCM_SREG;



int tt_sreg();
extern uint8_t sbox_cmgs_state;
#endif
