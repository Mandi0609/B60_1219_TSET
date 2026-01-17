/*************************************************************************
 * Copyright (c) 2004 - 2022 by INTEST, All Rights Reserved.
 * FilePath   : app/extend/uds/server/uds_sec_access.c
 * Date       : 2024-07-02 16:59:00
 * Author     :
 * Description:
*************************************************************************/
#include "global.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
//#include "timer.h"
#include "uds_server.h"
//#include "cfg_api.h"
#include "../midware/hse/HseTest.h"
#include "./uds_access/aes.h"
#include "./uds_access/aes_crypto.h"
#include "./uds_access/sha2.h"

#define RequestSeed_Secrity_Level1          0x01
#define RequestSeed_Secrity_Level2          0x03
#define RequestSeed_Secrity_Level3          0x11
#define SeedKey_Secrity_Level1              0x02
#define SeedKey_Secrity_Level2              0x04
#define SeedKey_Secrity_Level3              0x12

//UDS 算法因子：0xF5 47 C6 1E 8D 2E 2C 86 6F 50 99 63 D7 AD 82 63
//B41V: 0x0c, 0xDF, 0x89, 0x8c, 0xb7, 0x26, 0x0F, 0xb8, 0x5b, 0x00, 0xcF, 0xD2, 0x55, 0x03, 0xEc, 0x9c
//B60VS: 0x67, 0x09, 0x3d, 0x36, 0x7a, 0xef, 0xfc, 0x9c, 0x0b, 0x10, 0x66, 0xcb, 0xc4, 0x3a, 0xe0, 0x6d
//BOOT 算法因子：0x37, 0xA6, 0x3C, 0x88, 0x7A, 0x43, 0x15, 0xD1, 0xEE, 0x67, 0x9D A3 FA E4 93 61
//B41V: 0X0F, 0x9E, 0x79, 0xAE, 0x13, 0x6F, 0xBD, 0xC6, 0x7F, 0x0B, 0x5c, 0xf6, 0xb3, 0x05, 0x3e, 0x41
//b60vs: 0x2c, 0xfd, 0xaf, 0xd4, 0x1b, 0x2e, 0xca, 0x20, 0x08, 0x17, 0x64, 0x84, 0xcf, 0x08, 0xe8, 0x56
unsigned char uds_key_factor[16] = {0x67, 0x09, 0x3d, 0x36, 0x7a, 0xef, 0xfc, 0x9c, 0x0b, 0x10, 0x66, 0xcb, 0xc4, 0x3a, 0xe0, 0x6d};//临时使用
unsigned char boot_key_factor[16] = {0x2c, 0xfd, 0xaf, 0xd4, 0x1b, 0x2e, 0xca, 0x20, 0x08, 0x17, 0x64, 0x84, 0xcf, 0x08, 0xe8, 0x56};//临时使用
//unsigned char  uds_key_factor[16] = {0x0C, 0xDF, 0x89, 0x8C, 0xB7, 0x26, 0x0F, 0xB8, 0x5B, 0x00, 0xCF, 0xD2, 0x55, 0x03, 0xEC, 0x9C};
//unsigned char boot_key_factor[16] = {0x0F, 0x9E, 0x79, 0xAE, 0x13, 0x6F, 0xBD, 0xC6, 0x7F, 0x0B, 0x5C, 0xF6, 0xB3, 0x05, 0x3E, 0x41};

__attribute__((section(".dtcm_bss")))uint8_t tmep_seed[16] = {0};   //勿动

//security access parameter configuration
typedef enum   //SecrityAccess status : seed or key
{
    SECRITY_ACCESS_STATUS_IDLE= 0,
    SECRITY_ACCESS_STATUS_REQUEST_SEED,
    SECRITY_ACCESS_STATUS_SEND_KEY,
}eSECRITY_ACCESS_STATUS;

#define  SECRITY_ACESS_FIRST_ACSESS_TIME       900//from power on to first acess mintime
#define  SECRITY_ACCESS_FAIL_INTERVAL_TIME     10//serityAccess fail time interval:s
#define  MAX_SECRITY_ACCESS_FAIL_COUNTER1      3//max fail counter
#define  MAX_SECRITY_ACCESS_FAIL_COUNTER3      3//max fail counter

static uint32_t SecrityAccessFailCounter1;

static uint32_t SecrityAccessFailCounter3;
static eSECRITY_ACCESS_STATUS eSecrityAcessStatusLevel1 = SECRITY_ACCESS_STATUS_IDLE;
static eSECRITY_ACCESS_STATUS eSecrityAcessStatusLevel3 = SECRITY_ACCESS_STATUS_IDLE;

extern uint8_t HseInitFlag;

int function_sha256(unsigned char *in, size_t len, unsigned char *out)
{
	SHA256_CTX ctx;

	SHA256_Init(&ctx);

	SHA256_Update(&ctx, in, len);

	SHA256_Final(out, &ctx);

	return 0;
}

void mk_print(unsigned char *buf, int len)
{
	int i;

	for (i=0; i<len; i++)
	{
		printf("%02x ", buf[i]);
		if ((i != 0) && (i % 31 == 0))
		{
			printf("\n");
		}
	} 
	printf("\n");
}

int uds_check_key(int seed, unsigned char *key_factor, unsigned char *resp_key)
{
	//char seed[4] = {0x68, 0x16, 0xB4, 0xD5};
	unsigned char buf[128] = {0}, in[128] = {0}, key_k[16] = {0}, key[16] = {0};
	int len = 16, calc_seed;

	function_sha256((unsigned char *)&seed, 4, buf);
	//mk_print(buf, 32);
    // Debug_Printf(PRINT_LEVEL_LOG,"uds_check_key 1", buf, 32);
	memcpy(in, buf, 32);
	memcpy(in + 32, key_factor, 16);

	function_sha256(in, 48, buf);
	//mk_print(buf, 32);
    // Debug_Printf(PRINT_LEVEL_LOG,"uds_check_key 2", buf, 32);

	memcpy(key_k, buf, 16);

	memset(buf, 0, sizeof(buf));
	len = 128;
	if (aes_decrypt_ecb(key_k, 16, resp_key, 16, buf, &len) != 0)
	{
		Debug_Printf(PRINT_LEVEL_LOG,"aes dec fail\n");
		return -2;
	}
	//Debug_Printf(PRINT_LEVEL_LOG,"len %d\n", len);
	//mk_print(buf, len);
    // Debug_Printf(PRINT_LEVEL_LOG,"uds_check_key 3", buf, len);

    //if (len != 4)
    //{
        //printf("The length of the wrong\n");
        //return 2;
    //}
    calc_seed = buf[0] + (buf[1] << 8) + (buf[2] << 16) + (buf[3] << 24);

    if (calc_seed != seed)
    {
        Debug_Printf(PRINT_LEVEL_LOG,"calc_seed: 0x%x, seed: 0x%x\n", calc_seed, seed);
        return 1;
    }

	return 0;
}

uint64_t time_msec64()
{
    return xTaskGetTickCount() / 1 ;
}

uint8_t uds_27_seed_flag = 0;
void init_SecrityAccessFailCounter(void)
{
    unsigned int len = 0;
	
    //cfg_get_para(CFG_ITEM_ACCESS_FAIL_COUNT, (unsigned char *)&SecrityAccessFailCounter1, (unsigned int *)&len);

    if( SecrityAccessFailCounter1 >=  MAX_SECRITY_ACCESS_FAIL_COUNTER1 )
    {
        SecrityAccessFailCounter1 = MAX_SECRITY_ACCESS_FAIL_COUNTER1;
    }
    else
    {
        SecrityAccessFailCounter1 = 0;
    }
}

uint32_t tmp_seed = 0;
int UDS_SRV_SecrityAcess(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len)
{
    uint8_t i = 0;
    static uint8_t flag1 = 0,flag3 = 0,counter = 0,SecrityAcessSuccessful1 = 0;
    static uint64_t time1 = 0;
    static uint32_t seed;
    unsigned char key1[16] = {0};
    static uint64_t  current_time = 0;
    static uint32_t isinit = 0;

    if (pdu_dlc < 2)
    {
        return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
    }

    if( !isinit )
    {
        init_SecrityAccessFailCounter();
        isinit = 1;
    }

    current_time = time_msec64() / 1000;

    if( SecurityAccess_LEVEL0 == Get_SecurityAccess() )
    {
        SecrityAcessSuccessful1 = 0;
    }

    switch (pdu_data[1] & suppressPosRspMsgIndicationBitMask)
    {
        case RequestSeed_Secrity_Level1:
        case RequestSeed_Secrity_Level3:

            if (pdu_dlc != 2)
            {
                return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
            }

            if ((pdu_data[1] == RequestSeed_Secrity_Level3) && (Get_Session_Current() != SESSION_TYPE_PROGRAM))
            {
                return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFunctionNotSupportedInActiveSession);             
            }

            if((current_time < 10) && (SecrityAccessFailCounter1 == MAX_SECRITY_ACCESS_FAIL_COUNTER1))
            {
                return uds_negative_response(res, res_len, pdu_data[0],NRC_RequiredTimeDelayNotExpired);
            }

            /*只要进行种子请求，错误计数加1*/
            if(eSecrityAcessStatusLevel1 == SECRITY_ACCESS_STATUS_REQUEST_SEED)
            {
                if(SecrityAccessFailCounter1 < MAX_SECRITY_ACCESS_FAIL_COUNTER1)
                {
                    SecrityAccessFailCounter1++;
                }
            }
            eSecrityAcessStatusLevel1 = SECRITY_ACCESS_STATUS_REQUEST_SEED;

            if(SecrityAccessFailCounter1 == MAX_SECRITY_ACCESS_FAIL_COUNTER1)
            {
                if(current_time < (time1 + SECRITY_ACCESS_FAIL_INTERVAL_TIME))/*错误计数达到3，在第4次访问时，并且离上一次访问时间不到10秒*/
                {
                    return uds_negative_response(res, res_len, pdu_data[0], NRC_RequiredTimeDelayNotExpired);
                }
                else
                {
                    SecrityAccessFailCounter1--;
                }
            }
            time1 = current_time;
            // if(0 == flag1)
            {
                srand(current_time + (counter++));
                if(0 == SecrityAcessSuccessful1)/*如果未经过等级1安全访问*/
                {
                    seed = rand();
//                    m_log("seed = %x\r\n", seed);
                    tmp_seed = seed;
                    uds_27_seed_flag = 1;
                    // Debug_Printf(PRINT_LEVEL_LOG,"key = %X\r\n", seed);
                    flag1 = 1;
                }
                else/*如果经过了等级1安全访问，回数据0*/
                {
                    seed = 0;
                    SecrityAccessFailCounter1 = 0; //认证错误计数清零
                }
            }

            res[i++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
            res[i++] =  pdu_data[1];
            res[i++] = (uint8_t)(seed);
            res[i++] = (uint8_t)(seed >> 8);
            res[i++] = (uint8_t)(seed >> 16);
            res[i++] = (uint8_t)(seed >> 24);
            //Debug_Printf(PRINT_LEVEL_LOG,"key = %X\r\n", seed);
            break;

        case RequestSeed_Secrity_Level2:
            return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFuncationNotSupported);

        case SeedKey_Secrity_Level1:
            if (pdu_dlc != 18)
            {
                return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
            }

            if(flag1 == 0)
            {
                if(SecrityAccessFailCounter1 < MAX_SECRITY_ACCESS_FAIL_COUNTER1)
                {
                    SecrityAccessFailCounter1++;
                }               
                return uds_negative_response(res, res_len, pdu_data[0], NRC_RequstSequenceError);
            }
            else
            {
                flag1 = 0;/*防止未经过请求就下发key*/
            }

            eSecrityAcessStatusLevel1 = SECRITY_ACCESS_STATUS_SEND_KEY;
            //key1 = (pdu_data[2] << 24) + (pdu_data[3] << 16) + (pdu_data[4] << 8) + pdu_data[5];
            memcpy(key1, pdu_data+2, 16);
            if (uds_check_key(seed, uds_key_factor, key1) == 0)
            {
                res[i++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
                res[i++] =  pdu_data[1];

                if ((pdu_data[1] & suppressPosRspMsgIndicationBitMask) == SeedKey_Secrity_Level1)
                {
                    Set_SecurityAccess_LEVEL1();
                }
                SecrityAccessFailCounter1 = 0;/*正确后错误计数清0*/
                SecrityAcessSuccessful1 = 1;    /*正确标志置1*/ 
                time1 = 0;/*防止此次通过访问后，下次再请求时，如果间隔时间小于10，不给错误计数减1*/
            }
            else
            {
                if(SecrityAccessFailCounter1 < MAX_SECRITY_ACCESS_FAIL_COUNTER1)
                {
                    SecrityAccessFailCounter1++;
                }
                if(SecrityAccessFailCounter1 == MAX_SECRITY_ACCESS_FAIL_COUNTER1)
                {
                    return uds_negative_response(res, res_len, pdu_data[0], NRC_ExceedNumberOfAttempts);
                }
                else
                {
                    return uds_negative_response(res, res_len, pdu_data[0], NRC_InvalidKey);
                }
  
            	time1 = current_time;
                return -1;
            }
            break;

        case SeedKey_Secrity_Level2:
            return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFuncationNotSupported);

        case SeedKey_Secrity_Level3:
            if (pdu_dlc != 18)
            {
                return uds_negative_response(res, res_len, pdu_data[0], NRC_IncorrectMessageLengthOrInvailFormat);
            }
            if (Get_Session_Current() != SESSION_TYPE_PROGRAM)
            {
                return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFunctionNotSupportedInActiveSession);             
            }
            if(flag1 == 0)
            {
                if(SecrityAccessFailCounter3 < MAX_SECRITY_ACCESS_FAIL_COUNTER3)
                {
                    SecrityAccessFailCounter3++;
                }                
                return uds_negative_response(res, res_len, pdu_data[0], NRC_RequstSequenceError);
            }
            else
            {
                flag1 = 0;/*防止未经过请求就下发key*/
            }
            eSecrityAcessStatusLevel3 = SECRITY_ACCESS_STATUS_SEND_KEY;

            memcpy(key1, pdu_data+2, 16);
            if (uds_check_key(seed, boot_key_factor, key1) == 0)
            {
                res[i++] =  pdu_data[0] + POS_RESPOND_SID_MASK ;
                res[i++] =  pdu_data[1];

                if ((pdu_data[1] & suppressPosRspMsgIndicationBitMask)== SeedKey_Secrity_Level3)
                {
                    Set_SecurityAccess_LEVEL2();
                }
                 SecrityAccessFailCounter3 = 0;/*正确后错误计数清0*/
            }
            else
            {
         
                if(SecrityAccessFailCounter3 < MAX_SECRITY_ACCESS_FAIL_COUNTER3)
                {
                    SecrityAccessFailCounter3++;
                }
                
                if(SecrityAccessFailCounter3 == MAX_SECRITY_ACCESS_FAIL_COUNTER3)
                {
                    return uds_negative_response(res, res_len, pdu_data[0], NRC_ExceedNumberOfAttempts);
                }
                else
                {
                    return uds_negative_response(res, res_len, pdu_data[0], NRC_InvalidKey);
                }
  
                return -1;
            }

            break;

        default:
            return uds_negative_response(res, res_len, pdu_data[0], NRC_SubFuncationNotSupported);
    }

    if (pdu_data[1] & suppressPosRspMsgIndicationBit)
    {
        return -1;
    }

    return i;
}

