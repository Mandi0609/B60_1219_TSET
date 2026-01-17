/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_ecu_flt.c
 * Date       : 2022-08-04 23:47:55 
 * Author     : 
 * Description: 
*************************************************************************/
/*
 * uds_ecu_flt.c
 *
 *  Created on: 2020/10/20
 *      Author: zuohao
 */

#include <stdint.h>
#include <string.h>
#include "global.h"
#include "candbc_set.h"
#include "../midware/can/can.h"

extern unsigned char on_statue_check(void);
extern char get_can_busoff_flag(int port);
extern DBC_DATA  dbcdata;

typedef struct
{
    unsigned id;
    unsigned istmo; //0:init,1:normal,2:timeout
    unsigned tmotime;
    uint64_t rcvtime;
    char name[16];
} uds_node_lose_t;

static uint64_t curtime64 = 0;

static uds_node_lose_t uds_node_tbl[ECU_NODE_ID_MAX] = {
        { ECU_NODE_ID_CGW,     0, 5000, 0,  "CGW"},
        // { ECU_NODE_ID_ACU,     0,  500, 0,  "ACU"   },
//        { ECU_NODE_ID_ICC,     0, 5000, 0,  "ICC"   },
		{ ECU_NODE_ID_TBOX,    0, 5000, 0,  "TBOX"  },
};

//return 1:lose,0:normal
int uds_ecu_flt_get(int id)
{
    if (id >= ECU_NODE_ID_MAX)
        return 1;

    return (uds_node_tbl[id].istmo==2?1:0);
}

uint32_t uds_ecu_get_VehicleSpeed(void)
{
	if(!dbcdata.VehicleSpeed.SpeedValid)
	{
		return dbcdata.VehicleSpeed.Speed;
	}

    return 10;  //速度无效情况下防误刷写
}

uint8_t uds_ecu_get_Voltage(void)
{
    return ((uint8_t)GetSboxStatus(SBOX_ST_VIN));
}

uint8_t uds_ecu_get_PRNDGearAct(void)
{
    return dbcdata.PRNDGearAct;
}

uint8_t uds_ecu_get_CrashOutputSts(void)
{
	return dbcdata.CrashOutputSts;
}

/*************************************************************************
 * function:    ecu_id_rcvtime_update
 * description:  
 * param:       (unsigned) id 
 * param:       (uint64_t) time64 
 * return:      (void)
*************************************************************************/
static void ecu_id_rcvtime_update(unsigned id, uint64_t time64)
{
    for (int i = 0; i < ECU_NODE_ID_MAX; i++)
    {
        if (id == uds_node_tbl[i].id)
        {
            uds_node_tbl[i].rcvtime = time64;
            break;
        }
    }
}

/*************************************************************************
 * function:    ecu_id_tmo_chk
 * description:  
 * param:       (uint64_t) time64 
 * return:      (void)
*************************************************************************/
extern uint32_t Get_VIN_VOL();
void ecu_id_tmo_chk(uint64_t time64)
{
    unsigned ret = 0, volt;
    unsigned onst = 0;
    unsigned voltg = 0;
    int canbusof;

    onst = on_statue_check();
    voltg = Get_VIN_VOL();
    canbusof = get_can_busoff_flag(0);

//    //INFOR("The onst = %u, voltg = %u, canbusof = %u", onst, voltg, canbusof);
    ret |= (!onst ? 1 << 0 : 0);
    ret |= (voltg < 9000 ? 1 << 1 : (voltg > 16000 ? 1 << 2 : 0));
    ret |= (canbusof ? 1 << 3 : 0);

    for (int i = 0; i < ECU_NODE_ID_MAX; i++)
    {
        if (ret)
        {
            uds_node_tbl[i].istmo = 0;
        }
        else if (time64 > (uds_node_tbl[i].rcvtime + uds_node_tbl[i].tmotime))
        {
            uds_node_tbl[i].istmo = 2;
        }
        else
        {
            uds_node_tbl[i].istmo = 1;
        }
    }
}


/*************************************************************************
 * function:    cancb_ecu_lose
 * description:  
 * return:      (void)
*************************************************************************/
void cancb_ecu_lose(unsigned id, uint64_t time64)
{
	ecu_id_rcvtime_update(id, time64);
//	ecu_id_tmo_chk(time64);
}


