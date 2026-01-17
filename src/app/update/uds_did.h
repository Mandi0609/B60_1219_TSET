#ifndef __UDS_DID_H__
#define __UDS_DID_H__


int uds_diag_dev_sim(void);

/****** SYSTEM DID START ******/
int uds_did_get_btl_soft(unsigned char *did, unsigned int len);
int uds_did_get_app_soft_finger(unsigned char *did, unsigned int len);
int uds_did_set_app_soft_finger(unsigned char *did, unsigned int len);
int uds_did_get_part_sn(unsigned char *did, unsigned int len);
int uds_did_get_ecu_soft_ver(unsigned char *did, unsigned int len);
int uds_did_get_ecu_hard_ver(unsigned char *did, unsigned int len);
int uds_did_get_soft_part_sn(unsigned char *did, unsigned int len);
int uds_did_get_back_soft_ver(unsigned char *did, unsigned int len);
int uds_did_get_supplier_code(unsigned char *did, unsigned int len);
int uds_did_get_ecu_sn(unsigned char *did, unsigned int len);
int uds_did_get_vin(unsigned char *did, unsigned int len);
int uds_did_set_vin(unsigned char *did, unsigned int len);
int uds_did_get_ecu_name(unsigned char *did, unsigned int len);
int uds_did_get_current_part(unsigned char *did, unsigned int len);
int uds_did_get_update_tried_cnt(unsigned char *did, unsigned int len);
// int uds_did_get_dependecy_check_cnt(unsigned char *did, unsigned int len);
int uds_did_get_publid_key_status(unsigned char *did, unsigned int len);
int uds_did_get_app_hash256(unsigned char *did, unsigned int len);
int uds_did_get_VehicleConfiguration(unsigned char *did, unsigned int len);
int uds_did_set_VehicleConfiguration(unsigned char *did, unsigned int len);
/****** SYSTEM DID END ******/


/****** ECU DID START ******/
int uds_did_get_pow_voltage(unsigned char *did, unsigned int len);
int uds_did_get_bat_voltage(unsigned char *did, unsigned int len);
int uds_did_get_gps_ant(unsigned char *did, unsigned int len);
int uds_did_get_tt_ant(unsigned char *did, unsigned int len);
int uds_did_get_bt_module_status(unsigned char *did, unsigned int len);
int uds_did_get_tt_module_status(unsigned char *did, unsigned int len);
int uds_did_get_message_cnt(unsigned char *did, unsigned int len);
int uds_did_set_message_cnt(unsigned char *did, unsigned int len);
int uds_did_get_msd_cnt(unsigned char *did, unsigned int len);
int uds_did_set_msd_cnt(unsigned char *did, unsigned int len);
int uds_did_get_tsp_status(unsigned char *did, unsigned int len);
int uds_did_get_sim_status(unsigned char *did, unsigned int len);
int uds_did_get_bt_mac(unsigned char *did, unsigned int len);
int uds_did_get_tt_sw(unsigned char *did, unsigned int len);
int uds_did_get_tt_hw(unsigned char *did, unsigned int len);
int uds_did_get_bt_sw(unsigned char *did, unsigned int len);
int uds_did_get_imsi(unsigned char *did, unsigned int len);
int uds_did_get_imei(unsigned char *did, unsigned int len);
int uds_did_get_iccid(unsigned char *did, unsigned int len);
int uds_did_get_sboxhw(unsigned char *did, unsigned int len);
int uds_did_get_sboxsw(unsigned char *did, unsigned int len);
int uds_did_get_icc_connect_status(unsigned char *did, unsigned int len);
int uds_did_get_call_center(unsigned char *did, unsigned int len);
int uds_did_set_call_center(unsigned char *did, unsigned int len);
int uds_did_get_SMS_forward_platform(unsigned char *did, unsigned int len);
int uds_did_set_SMS_forward_platform(unsigned char *did, unsigned int len);
int uds_did_get_SMS_BT_connect_status(unsigned char *did, unsigned int len);
int uds_did_get_SMS_EMMC_Status(unsigned char *did, unsigned int len);
int uds_did_get_gnss_st(unsigned char *did, unsigned int len);
int uds_did_get_sbox_clock(unsigned char *did, unsigned int len);
/****** ECU DID SEND ******/


//#define SUPPLYNAME   		"1000GN"          SN:703002735AA
//typedef enum{
//	DOOR_UNLOCK = 0,
//	DOOR_LOCK,
//	TRUNK_UNLOCK,
//	TRUNK_LOCK,
//	WINDOW_OPEN,
//	WINDOW_CLOSE,
//	CAR_FIND_MODE1,
//	CAR_FIND_MODE2,
//	AIR_CONDITIONER_OPEN,
//	AIR_CONDITIONER_CLOSE,
//	ENGINE_OPEN,
//	ENGINE_CLOSE,
//	REMOTE_CTRL_INS_MAX
//}REMOTE_CTRL_INS;
//
//enum uds_gpsant_status
//{
//  ANT_VOID     = 0,
//  ANT_SHORT    = 1,
//  ANT_OPEN     = 2,
//  ANT_NORMAL   = 3
//};
//
//enum uds_module_status
//{
//  MODULE_NORMAL    = 0,
//  MODULE_ERROR     = 1
//};
//
//enum uds_gpsfix_status
//{
//  GPS_FIXED        = 0,
//  GPS_NOTFIXED     = 1
//};
//
//enum uds_emmc_status
//{
//  EMMC_RECORDING    = 10,
//  EMMC_IDLE         = 11,
//  EMMC_FULL         = 21,
//  EMMC_LOCKED       = 22,
//  EMMC_READ_ERROR   = 23,
//  EMMC_MISS         = 0XFF
//};
//
//enum uds_can_status
//{
//  CAN_BUSY           =0X00,
//  CAN_IDLE           =0X02,
//  CAN_ERROR_FRAME    =0X03,
//};
//
//enum uds_PLATFORM_status
//{
// PLATFORM_CONNECT         =0x00,
// PLATFORM_DISCONNECT      =0X01,
//};

#endif
