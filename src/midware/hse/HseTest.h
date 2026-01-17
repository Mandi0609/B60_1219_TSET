/*
 * HseTest.h
 *
 *  Created on: 2024年8月16日
 *      Author: Administrator
 */

#ifndef MIDWARE_HSE_HSETEST_H_
#define MIDWARE_HSE_HSETEST_H_

#include "Mcal.h"
#include "HseCfg_Porting_Template.h"
#include "Hse_Ip.h"
#include "Clock_Ip.h"
#include "IntCtrl_Ip.h"
#include "Osif.h"
#include "C40_Ip.h"

/*
 * 加密头文件
 */
#include "HseUsecase_Admin_Info.h"
#include "HseUsecase_Crypto_Aes.h"
#include "HseUsecase_Crypto_Mac.h"
#include "HseUsecase_Crypto_Hash.h"
#include "HseUsecase_Crypto_Sign.h"
#include "HseUsecase_Crypto_RsaCipher.h"
#include "HseUsecase_Crypto_Aead.h"
#include "HseUsecase_KeyMgmt_ExportKey.h"
#include "HseUsecase_KeyMgmt_ImportKey.h"
#include "HseMid_Admin_Attr.h"
#include "HseMid_KeyMgmt_ConfigKey.h"
#include "HseCfg_KeyVal_Template.h"
#include "HseCfg_KeyList_Template.h"
#include "HseMid_Crypto_Auth.h"
#include "HseFrm_Admin_EraseNvm.h"
#include "HseFrm_Admin_PublishNvmKeyStoreRamToFlash.h"
#include "HseFrm_Key_Format.h"
#include "HseFrm_Crypto_Mac.h"
#include "HseFrm_Random.h"
#include "HseMid_KeyMgmt_Utils.h"
#include "HseMid_KeyMgmt_ExportKey.h"
#include "HseFrm_Crypto_Hash.h"
#include "HseUsecase_GlobalVar.h"

extern uint8_t __attribute__((section(".dtcm_bss"))) gKeyContainer[1056];
extern uint8_t __attribute__((section(".dtcm_bss"))) gKeyVal[3][512];
extern uint32_t __attribute__((section(".dtcm_bss")))gKeyValLen[3]  ;
extern uint8_t __attribute__((section(".dtcm_bss"))) gAuthTag[2][512];
extern uint32_t __attribute__((section(".dtcm_bss")))gAuthTagLen[2] ;

#define HSE_NUM_OF_MU_INSTANCES 2

#define _TRY_START      \
do  \
{

#define _TRY_END        \
}while(0)


#define _THROW_DIFF( val , ret )    \
    if( val != ret )  \
    {   \
        ;    \
        break;\
    }

#define _THROW_EQUAL( val , ret )    \
    if( val == ret )  \
    {   \
        ;    \
        break;\
    }

/* keys for make key container  */
#define IMPORT_FORMAT_CIPHER_KEY   ( NVM_CUST_AES128_KEY_0 )
#define IMPORT_FORMAT_AUTH_KEY     ( NVM_CUST_AES128_KEY_0 )

/* keys for provision, decrypt/auth the import key inside of HSE */
#define IMPORT_PROVISION_CIPHER_KEY   ( NVM_CUST_AES128_KEY_2 )
#define IMPORT_PROVISION_AUTH_KEY     ( NVM_CUST_AES128_KEY_2 )

/* import sym key */
#define IMPORT_SYM_KEY (RAM_ANY_AES128_KEY_0)

#define IMPORT_RSA_KEY (RAM_ANY_RSA2048_PUB_KEY_0)

#define EXPORT_RSA_KEY (RAM_ANY_RSA2048_PUB_KEY_0)
/* keys for decrypt/auth from key container  */
#define EXPORT_FORMAT_CIPHER_KEY   ( NVM_CUST_AES128_KEY_0 )
#define EXPORT_FORMAT_AUTH_KEY     ( NVM_CUST_AES128_KEY_0 )

/* keys for provision, encrypt/auth the export key inside of HSE */
#define EXPORT_PROVISION_CIPHER_KEY   ( NVM_CUST_AES128_KEY_2 )
#define EXPORT_PROVISION_AUTH_KEY     ( NVM_CUST_AES128_KEY_2 )

#define RSA_GEN_KEY         (NVM_CUST_RSA2048_PAIR_KEY_0)
#define RSA_VER_KEY         (NVM_CUST_RSA2048_PAIR_KEY_0)

#define RSA_SALT_LEN        (16u)

#define MAX_REQS_FOR_FAST_CMAC      (50U)

#define AES_GEN_KEY         (NVM_CUST_AES128_KEY_0)
#define AES_VER_KEY         (NVM_CUST_AES128_KEY_0)

#define HASH_OUT       gKeyVal
#define HASH_OUT_LEN   gKeyValLen

hseSrvResponse_t HseUsecase_Crypto_Sign(void);
hseSrvResponse_t HseUsecase_Crypto_FastCmac(void);
hseSrvResponse_t HseUsecase_Crypto_HashStreamExample(void);
hseSrvResponse_t HseUsecase_Crypto_Mac(void);

hseSrvResponse_t HseHashStart();
hseSrvResponse_t HseHashUpdate(uint8_t *data, uint32_t len);
hseSrvResponse_t HseHashFinish(uint8_t *data, uint32_t len);
void hse_init();
void hse_demo();
void HseRand();

extern uint8_t HseHashMode;

#endif /* MIDWARE_HSE_HSETEST_H_ */
