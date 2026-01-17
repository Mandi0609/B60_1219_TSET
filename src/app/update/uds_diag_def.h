/****************************************************************
file:         uds_diag_def.h
description:  the source file of uds diagnose item definition
date:         2024-07-02 16:59:00 
author        liuzhongwen
****************************************************************/
#include "uds_diag.h"
#include "uds_did.h"
#include "uds_diag_item_def.h"


DIAG_DID_TABLE_BEGIN()

/****** SYSTEM DID START ******/
DIAG_DID_ATTR("boot soft",           DID_BOOT_SOFT,            DIAG_DATA_STRING,       10,
            uds_did_get_btl_soft, NULL)

DIAG_DID_ATTR("app softfinger",      DID_APP_SOFT_FINGER,      DIAG_DATA_STRING,       9,
             uds_did_get_app_soft_finger, uds_did_set_app_soft_finger)

DIAG_DID_ATTR("part sn",             DID_PART_SN,              DIAG_DATA_STRING,       9,
            uds_did_get_part_sn, NULL)

DIAG_DID_ATTR("ecu soft ver",        DID_ECU_SOFT_VER,         DIAG_DATA_STRING,       9,
            uds_did_get_ecu_soft_ver, NULL)

DIAG_DID_ATTR("ecu hard ver",        DID_ECU_HARD_VER,         DIAG_DATA_STRING,       9,
            uds_did_get_ecu_hard_ver, NULL)

// DIAG_DID_ATTR("soft part sn",        DID_SOFT_PART_SN,         DIAG_DATA_STRING,       16,
//             uds_did_get_soft_part_sn, NULL)

// DIAG_DID_ATTR("back soft ver",       DID_BACK_SOFT_VER,        DIAG_DATA_STRING,       24,
//             uds_did_get_back_soft_ver, NULL)

DIAG_DID_ATTR("supplier code",       DID_SUPPLY_CODE,          DIAG_DATA_STRING,       10,
            uds_did_get_supplier_code, NULL)

DIAG_DID_ATTR("ecu sn",              DID_ECU_SN,               DIAG_DATA_STRING,       16,
            uds_did_get_ecu_sn, NULL)

DIAG_DID_ATTR("vin",                 DID_VIN,                  DIAG_DATA_STRING,       17,
            uds_did_get_vin, uds_did_set_vin)

DIAG_DID_ATTR("ecu name",            DID_ECU_NAME,             DIAG_DATA_STRING,       9,
            uds_did_get_ecu_name, NULL)

DIAG_DID_ATTR("VehiConfig",            DID_VEHI_CONFIG,             DIAG_DATA_UCHAR,       24,
            uds_did_get_VehicleConfiguration, uds_did_set_VehicleConfiguration)

// DIAG_DID_ATTR("run part",            DID_CURRENT_PART,         DIAG_DATA_UCHAR,        1,
//             uds_did_get_current_part, NULL)

// DIAG_DID_ATTR("update cnt",          DID_UPDATE_TRIED_CNT,     DIAG_DATA_STRING,       4,
//             uds_did_get_update_tried_cnt, NULL)

// DIAG_DID_ATTR("dependecy cnt",       DID_DEPENDECY_CHECK_CNT,  DIAG_DATA_STRING,       4,
//             uds_did_get_dependecy_check_cnt, NULL)

// DIAG_DID_ATTR("public key",          DID_PUBLIC_KEY_STATUS,    DIAG_DATA_UCHAR,        1,
// 			uds_did_get_publid_key_status, NULL)

// DIAG_DID_ATTR("app hash256",         DID_APP_HASH256,          DIAG_DATA_STRING,       32,
// 		    uds_did_get_app_hash256, NULL)
/****** SYSTEM DID END ******/


/****** ECU DID START ******/
DIAG_DID_ATTR("pow vol",        DID_POW_VOLTAGE,        DIAG_DATA_UCHAR,        1,
			uds_did_get_pow_voltage, NULL)

DIAG_DID_ATTR("bat vol",        DID_BAT_VOLTAGE,        DIAG_DATA_UCHAR,        1,
			uds_did_get_bat_voltage, NULL)

DIAG_DID_ATTR("sbox clock",        DID_CLOCK,        	DIAG_DATA_UCHAR,        6,
			uds_did_get_sbox_clock, NULL)

DIAG_DID_ATTR("gps ant",        DID_GPS_ANT,            DIAG_DATA_UCHAR,        1,
			uds_did_get_gps_ant, NULL)

DIAG_DID_ATTR("tt ant",         DID_TT_ANT,             DIAG_DATA_UCHAR,        1,
			uds_did_get_tt_ant, NULL)

DIAG_DID_ATTR("gnss st",         DID_GNSS_STATUS,             DIAG_DATA_UCHAR,        1,
			uds_did_get_gnss_st, NULL)

DIAG_DID_ATTR("bt status",      DID_BT_STATUS,          DIAG_DATA_UCHAR,        1,
			uds_did_get_bt_module_status, NULL)

DIAG_DID_ATTR("tt status",      DID_TT_STATUS,          DIAG_DATA_UCHAR,        1,
			uds_did_get_tt_module_status, NULL)

DIAG_DID_ATTR("message cnt",    DID_MESSAGE_CNT,        DIAG_DATA_UCHAR,        2,
			uds_did_get_message_cnt, uds_did_set_message_cnt)

DIAG_DID_ATTR("msd cnt",        DID_MSD_CNT,            DIAG_DATA_UCHAR,        2,
			uds_did_get_msd_cnt, uds_did_set_msd_cnt)

DIAG_DID_ATTR("tsp status",     DID_TSP_STATUS,         DIAG_DATA_UCHAR,        1,
			uds_did_get_tsp_status, NULL)

DIAG_DID_ATTR("sim status",     DID_SIM_STATUS,         DIAG_DATA_UCHAR,        1,
			uds_did_get_sim_status, NULL)

DIAG_DID_ATTR("bt mac",         DID_BT_MAC,             DIAG_DATA_STRING,       16,
			uds_did_get_bt_mac, NULL)

DIAG_DID_ATTR("tt sw",          DID_TT_SW,              DIAG_DATA_STRING,       16,
			uds_did_get_tt_sw, NULL)

DIAG_DID_ATTR("tt hw",          DID_TT_HW,          	DIAG_DATA_STRING,       16,
			uds_did_get_tt_hw, NULL)

DIAG_DID_ATTR("bt sw",          DID_BT_SW,              DIAG_DATA_STRING,       16,
			uds_did_get_bt_sw, NULL)

DIAG_DID_ATTR("imsi",           DID_IMSI,               DIAG_DATA_STRING,       16,
			uds_did_get_imsi, NULL)

// DIAG_DID_ATTR("imei",           DID_IMEI,               DIAG_DATA_STRING,       16,
// 			uds_did_get_imei, NULL)

DIAG_DID_ATTR("iccid",          DID_ICCID,              DIAG_DATA_STRING,       20,
            uds_did_get_iccid, NULL)

DIAG_DID_ATTR("SBOX ICC connect status",          DID_ICC_CONST,              DIAG_DATA_UCHAR,       1,
            uds_did_get_icc_connect_status, NULL)

DIAG_DID_ATTR("Call Center",          DID_CALL_CEN,              DIAG_DATA_STRING,       16,
            uds_did_get_call_center, uds_did_set_call_center)

DIAG_DID_ATTR("SMS forwarding platform",         DID_SMS_FORWARD,              DIAG_DATA_STRING,       16,
            uds_did_get_SMS_forward_platform, uds_did_set_SMS_forward_platform)

DIAG_DID_ATTR("SBOX BT connect status",         DID_BT_CONST,              DIAG_DATA_UCHAR,       1,
            uds_did_get_SMS_BT_connect_status, NULL)

DIAG_DID_ATTR("EMMC Status",         DID_EMMC_ST,              DIAG_DATA_UCHAR,       1,
            uds_did_get_SMS_EMMC_Status, NULL)

DIAG_DID_ATTR("sbox hw",        DID_SBOX_HW,            DIAG_DATA_STRING,       16,
			uds_did_get_sboxhw, NULL)

DIAG_DID_ATTR("sbox sw",        DID_SBOX_SW,            DIAG_DATA_STRING,       16,
			uds_did_get_sboxsw, NULL)

/****** ECU DID END ******/

DIAG_DID_TABLE_END()


/****** DIAG START ******/
DIAG_TABLE_BEGIN()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_TIEM_TTMOUDLE)
DIAG_ITEM_DTC(DTC_TTMOUDLE)
DIAG_ITEM_NAME("TTMOUDLE")
DIAG_ITEM_FUN(uds_diag_dev_ttmoudle)
DIAG_ITEM_THSD(60)
DIAG_FREEZE_BEGIN()
DIAG_DID(DID_ICCID)
DIAG_DID(DID_POW_VOLTAGE)
DIAG_DID(DID_CLOCK)
DIAG_DID(DID_TT_STATUS)
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_TIEM_BTMOUDLE)
DIAG_ITEM_DTC(DTC_BTMOUDLE)
DIAG_ITEM_NAME("BTMOUDLE")
DIAG_ITEM_FUN(uds_diag_dev_btmoudle)
DIAG_ITEM_THSD(60)
DIAG_FREEZE_BEGIN()
DIAG_DID(DID_POW_VOLTAGE)
DIAG_DID(DID_CLOCK)
DIAG_DID(DID_BT_STATUS)
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_TIEM_FLASH)
DIAG_ITEM_DTC(DTC_FLASH)
DIAG_ITEM_NAME("FLASH")
DIAG_ITEM_FUN(uds_diag_dev_flash)
DIAG_ITEM_THSD(120)
DIAG_FREEZE_BEGIN()
DIAG_DID(DID_POW_VOLTAGE)
DIAG_DID(DID_CLOCK)
DIAG_DID(DID_EMMC_ST)
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_ITEM_GPSANT)
DIAG_ITEM_DTC(DTC_GPSANT)
DIAG_ITEM_NAME("GPSANT")
DIAG_ITEM_FUN(uds_diag_dev_gpsant)
DIAG_ITEM_THSD(10)
DIAG_FREEZE_BEGIN()
DIAG_DID(DID_POW_VOLTAGE)
DIAG_DID(DID_CLOCK)
DIAG_DID(DID_TT_STATUS)
DIAG_DID(DID_GPS_ANT)
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_ITEM_GPSMOUDLE)
DIAG_ITEM_DTC(DTC_GPSMOUDLE)
DIAG_ITEM_NAME("GPSMOUDLE")
DIAG_ITEM_FUN(uds_diag_dev_gpsmoudle)
DIAG_ITEM_THSD(60)
DIAG_FREEZE_BEGIN()
DIAG_DID(DID_POW_VOLTAGE)
DIAG_DID(DID_CLOCK)
DIAG_DID(DID_GNSS_STATUS)
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_ITEM_TTANT)
DIAG_ITEM_DTC(DTC_TTANT)
DIAG_ITEM_NAME("TTANT")
DIAG_ITEM_FUN(uds_diag_dev_ttant)
DIAG_ITEM_THSD(10)
DIAG_FREEZE_BEGIN()
DIAG_DID(DID_POW_VOLTAGE)
DIAG_DID(DID_CLOCK)
DIAG_DID(DID_TT_STATUS)
DIAG_DID(DID_TT_ANT)
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_ITEM_SIM)
DIAG_ITEM_DTC(DTC_SIM)
DIAG_ITEM_NAME("SIM")
DIAG_ITEM_FUN(uds_diag_dev_sim)
DIAG_ITEM_THSD(120)
DIAG_FREEZE_BEGIN()
DIAG_DID(DID_ICCID)
DIAG_DID(DID_POW_VOLTAGE)
DIAG_DID(DID_CLOCK)
DIAG_DID(DID_SIM_STATUS)
DIAG_FREEZE_END()
DIAG_ITEM_END()

// DIAG_ITEM_BEGIN()
// DIAG_ITEM_ID(DIAG_ITEM_NETREG)
// DIAG_ITEM_DTC(DTC_NETREG)
// DIAG_ITEM_NAME("NETREG")
// DIAG_ITEM_FUN(uds_diag_dev_netreg)
// DIAG_ITEM_THSD(1)
// DIAG_FREEZE_BEGIN()
// DIAG_FREEZE_END()
// DIAG_ITEM_END()

// DIAG_ITEM_BEGIN()
// DIAG_ITEM_ID(DIAG_ITEM_BTCONNECT)
// DIAG_ITEM_DTC(DTC_BTCONNECT)
// DIAG_ITEM_NAME("BTCONNECT")
// DIAG_ITEM_FUN(uds_diag_dev_btconnect)
// DIAG_ITEM_THSD(1)
// DIAG_FREEZE_BEGIN()
// DIAG_FREEZE_END()
// DIAG_ITEM_END()

// DIAG_ITEM_BEGIN()
// DIAG_ITEM_ID(DIAG_ITEM_MSDSEND)
// DIAG_ITEM_DTC(DTC_MSDSEND)
// DIAG_ITEM_NAME("MSDSEND")
// DIAG_ITEM_FUN(uds_diag_dev_msdsend)
// DIAG_ITEM_THSD(1)
// DIAG_FREEZE_BEGIN()
// DIAG_FREEZE_END()
// DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_ITEM_HIGHTVOL)
DIAG_ITEM_DTC(DTC_POWHIGH)
DIAG_ITEM_NAME("POWHIGH")
DIAG_ITEM_FUN(uds_diag_dev_powhigh)
DIAG_ITEM_THSD(10)
DIAG_FREEZE_BEGIN()
DIAG_DID(DID_POW_VOLTAGE)
DIAG_DID(DID_CLOCK)
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_ITEM_LOWVOL)
DIAG_ITEM_DTC(DTC_POWLOW)
DIAG_ITEM_NAME("POWLOW")
DIAG_ITEM_FUN(uds_diag_dev_powlow)
DIAG_ITEM_THSD(10)
DIAG_FREEZE_BEGIN()
DIAG_DID(DID_POW_VOLTAGE)
DIAG_DID(DID_CLOCK)
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_ITEM_BAT)
DIAG_ITEM_DTC(DTC_BAT)
DIAG_ITEM_NAME("BAT")
DIAG_ITEM_FUN(uds_diag_dev_bat)
DIAG_ITEM_THSD(10)
DIAG_FREEZE_BEGIN()
DIAG_DID(DID_POW_VOLTAGE)
DIAG_DID(DID_CLOCK)
DIAG_DID(DID_BAT_VOLTAGE)
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_ITEM_ETH_PORT)
DIAG_ITEM_DTC(DTC_ETH_PORT)
DIAG_ITEM_NAME("ETH PORT")
DIAG_ITEM_FUN(uds_diag_dev_eth_port)
DIAG_ITEM_THSD(180)
DIAG_FREEZE_BEGIN()
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_ITEM_CGWLOST)
DIAG_ITEM_DTC(DTC_CGWLOST)
DIAG_ITEM_NAME("CGWLOST")
DIAG_ITEM_FUN(uds_diag_dev_cgw)
DIAG_ITEM_THSD(10)
DIAG_FREEZE_BEGIN()
DIAG_FREEZE_END()
DIAG_ITEM_END()

// DIAG_ITEM_BEGIN()
// DIAG_ITEM_ID(DIAG_ITEM_ACULOST)
// DIAG_ITEM_DTC(DTC_ACULOST)
// DIAG_ITEM_NAME("ACULOST")
// DIAG_ITEM_FUN(uds_diag_dev_acunode)
// DIAG_ITEM_THSD(1)
// DIAG_FREEZE_BEGIN()
// DIAG_FREEZE_END()
// DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_ITEM_ICCLOST)
DIAG_ITEM_DTC(DTC_ICCLOST)
DIAG_ITEM_NAME("ICCLOST")
DIAG_ITEM_FUN(uds_diag_dev_iccnode)
DIAG_ITEM_THSD(180)
DIAG_FREEZE_BEGIN()
DIAG_DID(DID_POW_VOLTAGE)
DIAG_DID(DID_CLOCK)
DIAG_DID(DID_ICC_CONST)
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_ITEM_TBOXLOST)
DIAG_ITEM_DTC(DTC_TBOXLOST)
DIAG_ITEM_NAME("TBOXLOST")
DIAG_ITEM_FUN(uds_diag_dev_tboxnode)
DIAG_ITEM_THSD(10)
DIAG_FREEZE_BEGIN()
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_ITEM_BEGIN()
DIAG_ITEM_ID(DIAG_ITEM_BUSOFF)
DIAG_ITEM_DTC(DTC_BUSOFF)
DIAG_ITEM_NAME("BUSOFF")
DIAG_ITEM_FUN(uds_diag_dev_busoff)
DIAG_ITEM_THSD(5)
DIAG_FREEZE_BEGIN()
DIAG_FREEZE_END()
DIAG_ITEM_END()

DIAG_TABLE_END()

/****** DIAG END ******/

