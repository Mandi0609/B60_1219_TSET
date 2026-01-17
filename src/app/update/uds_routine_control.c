/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved. 
 * FilePath   : app/extend/uds/server/uds_routine_control.c
 * Date       : 2024-07-02 16:59:00  
 * Author     : 
 * Description: 
*************************************************************************/
#include "uds_server.h"
#include "uds_file.h"
#include "uds_define.h"
#include "global.h"
#include "uds_eflash.h"
#include "../../midware/cfg/cfg_api.h"
#include "../../midware/cfg/cfg_para.h"
#include "../../midware/flash/flash.h"
#include "../../midware/exflash/exflash.h"
#include "sbox_driver.h"
#include "../midware/hse/HseTest.h"



Boot_Info BootBuffer;
extern uint8_t AllIsOk_GoToUpdateBoot;
extern void copytoboot(int update_retry);

/* RoutineControl Type */
#define StartRoutine      0x01
#define Requestrunresult  0x03

/* RoutineIdentifier */
#define   CheckRoutine                     0x0202

#define   CheckProgrammingPreconditions    0x0203  //编程条件检�??
#define   EraseMemory                      0xFF00  //擦除存储�??
#define   CheckProgrammingDependencies     0xFF01  //编程依赖关系检�??


extern uint8_t uds_ecu_get_Voltage(void);
extern uint8_t uds_ecu_get_PRNDGearAct(void);

int UDS_SRV_RoutineControl(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint8_t i;
    uint32_t funvalue = 0;
    int m = 0;

    uint8_t memoryAddressLength = 0, memorySizeLength = 0;

    if (pdu_dlc < 4)
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }
    else
    {

        if (pdu_data[1] == StartRoutine)
        {
            funvalue = (pdu_data[2] << 8) + pdu_data[3];

            if ((funvalue != CheckProgrammingPreconditions) && (Get_SecurityAccess() == 0))
            {
                return uds_negative_response(res, res_len, pdu_data[0], NRC_SecurityAccessDenied);
            }
            
//            Debug_Printf(PRINT_LEVEL_LOG, "funvalue: 0x%x\r\n", funvalue);
            switch (funvalue)
            {
                case CheckRoutine:
                    res[m++] = pdu_data[0] + POS_RESPOND_SID_MASK;
                    res[m++] = pdu_data[1];
                    res[m++] = pdu_data[2];
                    res[m++] = pdu_data[3];

                    res[m++] = 0x00;

                    // Flash_SE(0x10000000);//为了维持boot

                    // uint8_t data[8] = {0xA5,0x01,0x00,0x00,0x00,0x00,0x00,0x00};
                    // Flash_WriteBufferDirect(data, 0x10000000, 8);

                    char backsoft[24] = {0};                                  //
                    memcpy(backsoft, ECU_SVER, strlen(ECU_SVER));
                    for(uint8_t i = strlen(ECU_SVER); i < 24; i++)
                    {
                        backsoft[i] = 0x20;
                    }
                    cfg_set_para(CFG_ITEM_BACKSOFT, backsoft, 24);

                    uds_eflash_set_opt_st(EFLASH_C_CHECKPRO, 1);
                    uds_eflash_set_opt_st(EFLASH_REQ_TRANSFER, 0);

                    return m;
                    break;
                case CheckProgrammingPreconditions:
                    if (pdu_dlc != 4)
                    {
                        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
                    }

                    res[m++] = pdu_data[0] + POS_RESPOND_SID_MASK;
                    res[m++] = pdu_data[1];
                    res[m++] = pdu_data[2];
                    res[m++] = pdu_data[3];

                    uds_eflash_set_opt_st(EFLASH_C_CHECKPRO, 1);
                    uds_eflash_set_opt_st(EFLASH_REQ_TRANSFER, 0);

                    
                    BackUp_Info data1 = {0xA5};//app备份还原标志
                    BackUp_write(&data1);


                    AUTO_PART_Info data2 = {0x01};                     
                    AutoPart_write(&data2);

                    if(1 == uds_eflash_get_opt_st(EFLASH_C_ERASERMEMORY))
                    {
                        return uds_negative_response(res, res_len, pdu_data[0], NRC_ServiceNotSupportedInActiveSession);
                    }

                    return m;
                    break;
               case EraseMemory:
                //    if (uds_eflash_get_opt_st(EFLASH_ERASEMEMORY) == 0)
                //     {
                //        return uds_negative_response(res, res_len, pdu_data[0], NRC_GeneralProgrammingFailure);
                //     }
                //      else
                //     {
                //         uds_eflash_set_opt_st(EFLASH_C_ERASERMEMORY, 1);
                //         memoryAddressLength = pdu_data[4] & 0x0f;
                //         memorySizeLength = (pdu_data[4] >> 4) & 0x0f;
                //         for (i = 0; i < memoryAddressLength; i++)
                //         {
                //            TransferDataConfig.ErasememoryAddress = (TransferDataConfig.ErasememoryAddress << (i * 8));
                //            TransferDataConfig.ErasememoryAddress |= pdu_data[5 + i];
                //         }
                //         for (i = 0; i < memorySizeLength; i++)
                //         {
                //            TransferDataConfig.ErasememorySize = (TransferDataConfig.ErasememorySize << (i * 8));
                //            TransferDataConfig.ErasememorySize |= pdu_data[5 + memoryAddressLength + i];
                //         }

                //         res[m++] = pdu_data[0] + POS_RESPOND_SID_MASK;
                //         res[m++] = pdu_data[1];
                //         res[m++] = pdu_data[2];
                //         res[m++] = pdu_data[3];
                //         res[m++] = 0;
                //         return m;
                //     }
                //     break;
               case CheckProgrammingDependencies:
                //    res[m++] = pdu_data[0] + POS_RESPOND_SID_MASK;
                //    res[m++] = pdu_data[1];
                //    res[m++] = pdu_data[2];
                //    res[m++] = pdu_data[3];
                //    if ((uds_eflash_get_opt_st(EFLASH_ERASEMEMORY) == 1) && (uds_eflash_get_opt_st(EFLASH_C_APP) == 1))
                //    {
                //        uds_eflash_set_opt_st(EFLASH_C_DEP, 1);
                //        res[m++] = 0;
                //    }
                //    else
                //    {
                //        res[m++] = 1;
                //    }
                //     return m;
                //     break;
                    return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFuncationNotSupported);
                default:
                    return uds_negative_response(res, res_len, pdu_data[0], NRC_RequestOutOfRange);
            }

        }
        else if(pdu_data[1] == Requestrunresult)
        {
            funvalue = (pdu_data[2] << 8) + pdu_data[3];

            if ((funvalue != CheckProgrammingPreconditions) && (Get_SecurityAccess() == 0))
            {
                return uds_negative_response(res, res_len, pdu_data[0], NRC_SecurityAccessDenied);
            }

           Debug_Printf(PRINT_LEVEL_LOG, "funvalue: 0x%x", funvalue);

        
		}
        else
        {
            return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFuncationNotSupported);
        }
    }
    return m;
}
