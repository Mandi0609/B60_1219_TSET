#include "global.h"
#include "sbox_driver.h"
#include "stdlib.h"
#include "HseTest.h"

Hse_Ip_MuStateType HseIp_aMuState[HSE_NUM_OF_MU_INSTANCES];

 /* use DTCM */
uint8_t __attribute__((section(".dtcm_bss"))) gKeyContainer[ 1056 ];

uint8_t __attribute__((section(".dtcm_bss"))) gKeyVal[3][512];
uint32_t __attribute__((section(".dtcm_bss")))gKeyValLen[3]  ;

uint8_t __attribute__((section(".dtcm_bss"))) gAuthTag[2][512];
uint32_t __attribute__((section(".dtcm_bss")))gAuthTagLen[2] ;

hseKeyInfo_t __attribute__((section(".dtcm_bss")))gUseCaseKeyInfo;


/* import sym key */

static const hseKeyInfo_t gsSymKeyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_AES,
            .keyBitLen          = HSE_KEY128_BITS ,
            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_DECRYPT | HSE_KF_USAGE_SIGN | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.aesBlockModeMask      = 0
        };

static hseMid_ImportKeyVal_t gsSymKeyImportVal =
{
    .sym.pKey           = gKeyVal[2],
};
/* import sym key */

/* import rsa key */

static const hseKeyInfo_t gsRsaKeyInfo            =
        {
            .keyType            = HSE_KEY_TYPE_RSA_PUB,
            .keyBitLen          = HSE_KEY2048_BITS ,
            .keyFlags           = (HSE_KF_USAGE_ENCRYPT | HSE_KF_USAGE_VERIFY | HSE_KF_ACCESS_EXPORTABLE),
            .smrFlags           = 0,
            .keyCounter         = 0,
            .specific.pubExponentSize          = 3 ,
        };


static const hseMid_ImportKeyVal_t gsRsaKeyImportVal =
{
    .rsa         =
    {
        .pMod               = gKeyVal[0],
        .pPub               = gKeyVal[1],
        .pPriv              = gKeyVal[2],
    },
};
/* import rsa key */

static hseFrm_KeyCipher_t gsImportCipher =
{
    .keyHandle          = IMPORT_PROVISION_CIPHER_KEY,
    .cipherScheme.symCipher.cipherAlgo = HSE_CIPHER_ALGO_AES,
    .cipherScheme.symCipher.cipherBlockMode = HSE_CIPHER_BLOCK_MODE_CBC,
    .cipherScheme.symCipher.pIV = (HOST_ADDR) gIv128_0,
    .cipherScheme.symCipher.ivLength = (uint32_t) BITS_TO_BYTES(128),
};

static hseFrm_KeyAuth_t gsImportAuth =
{
    .authKeyHandle      = IMPORT_PROVISION_AUTH_KEY,
    .authScheme.macScheme.macAlgo = HSE_MAC_ALGO_CMAC,
    .authScheme.macScheme.sch.cmac.cipherAlgo = HSE_CIPHER_ALGO_AES,
    .pKeyContainer      = gKeyContainer,
    .keyContainerLen    = KEY_CONTAINER_SIZE,
    .pAuth[0]           = gAuthTag[0],
    .pAuth[1]           = gAuthTag[1],
    .pAuthLen[0]        = (uint16_t *) &gAuthTagLen[0],
    .pAuthLen[1]        = (uint16_t *) &gAuthTagLen[1],
};


hseSrvResponse_t HseUsecase_KeyMgmt_ImportKey(void)
{

    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    _TRY_START;

    /*--- import sym key ---*/

	MEMCPY( (uint8_t*)gsSymKeyImportVal.sym.pKey, gAes128Key_0, BITS_TO_BYTES(128) );
	/* set auth tag output size */
	*(gsImportAuth.pAuthLen[0]) = sizeof(gAuthTag[0]);
	*(gsImportAuth.pAuthLen[1]) = sizeof(gAuthTag[1]);
	MEMSET( gKeyContainer, 0, KEY_CONTAINER_SIZE );

	hseSrvResponse = HseMid_KeyMgmt_FormatKeyCipherAndAuth(
			IMPORT_FORMAT_CIPHER_KEY,
			IMPORT_FORMAT_AUTH_KEY,
			(hseKeyInfo_t *)&gsSymKeyInfo,
			&gsSymKeyImportVal,
			(hseKeyFormat_t*)NULL,
			&gsImportCipher,
			&gsImportAuth
			);
	_THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

	hseSrvResponse = HseMid_KeyMgmt_ImportKey
			(
				IMPORT_SYM_KEY,
				(hseKeyInfo_t *)&gsSymKeyInfo,
				(hseMid_ImportKeyVal_t*)&gsSymKeyImportVal,
				(hseKeyFormat_t*)NULL,
				(hseFrm_KeyCipher_t*) &gsImportCipher,
				(hseFrm_KeyAuth_t*) &gsImportAuth,
				false, true
			);
	_THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

	/*--- import sym key ---*/


    /*--- import rsa key ---*/

    MEMCPY( (uint8_t*)gsRsaKeyImportVal.rsa.pMod, gRsa2048KeyMod_0, gRsa2048KeyModLen_0 );
    MEMCPY( (uint8_t*)gsRsaKeyImportVal.rsa.pPub, gRsa2048KeyPub_0, gRsa2048KeyPubLen_0 );
    /* set auth tag output size */
    *(gsImportAuth.pAuthLen[0]) = sizeof(gAuthTag[0]);
    *(gsImportAuth.pAuthLen[1]) = sizeof(gAuthTag[1]);
    MEMSET( gKeyContainer, 0, KEY_CONTAINER_SIZE );

        /*
           only RSA/ECC priv key and sym key ( pKey[2] ) can be imported with encrypted
           public keys can be imported in plain, must authenticated.
        */
    hseSrvResponse = HseMid_KeyMgmt_FormatKeyCipherAndAuth(
            IMPORT_FORMAT_CIPHER_KEY,
            IMPORT_FORMAT_AUTH_KEY,
            (hseKeyInfo_t *)&gsRsaKeyInfo,
            (hseMid_ImportKeyVal_t*)&gsRsaKeyImportVal,
            (hseKeyFormat_t*)NULL,
            (hseFrm_KeyCipher_t*)NULL,
            &gsImportAuth
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_KeyMgmt_ImportKey
            (
                IMPORT_RSA_KEY,
                (hseKeyInfo_t*)&gsRsaKeyInfo,
                (hseMid_ImportKeyVal_t*)&gsRsaKeyImportVal,
                (hseKeyFormat_t*) NULL,
                (hseFrm_KeyCipher_t*) NULL,
                (hseFrm_KeyAuth_t*) &gsImportAuth,
                false, true
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );


    _TRY_END;

    return hseSrvResponse;
}

/*
 * export key
 */

///* export sym key */
//
//#define EXPORT_SYM_KEY (RAM_ANY_AES128_KEY_0)
//
//static const hseMid_ExportKeyVal_t gsSymExportKeyVal =
//{
//    .sym.pKey           = gKeyVal[0],
//
//};
//
//static const hseMid_ExportKeyLen_t gsSymExportKeyLen =
//{
//    .sym.pKeyLen        = (uint16_t *) &gKeyValLen[0],
//};
//
///* export sym key */

/* export rsa key */
static const hseMid_ExportKeyVal_t gsRsaExportKeyVal =
{
    .rsa.pMod           = gKeyVal[0],
    .rsa.pPub           = gKeyVal[1],
};

static const hseMid_ExportKeyLen_t gsRsaExportKeyLen =
{
    .rsa.pModLen        = (uint16_t *) &gKeyValLen[0],
    .rsa.pPubLen        = (uint16_t *) &gKeyValLen[1],
};
/* export rsa key */

static const hseFrm_KeyCipher_t gsExportCipher =
{
    .keyHandle          = EXPORT_PROVISION_CIPHER_KEY,
    .cipherScheme.symCipher.cipherAlgo = HSE_CIPHER_ALGO_AES,
    .cipherScheme.symCipher.cipherBlockMode = HSE_CIPHER_BLOCK_MODE_CBC,
    .cipherScheme.symCipher.pIV = (HOST_ADDR) gIv128_0,
    .cipherScheme.symCipher.ivLength = (uint32_t) BITS_TO_BYTES(128),
};

static const hseFrm_KeyAuth_t gsExportAuth =
{
    .authKeyHandle      = EXPORT_PROVISION_AUTH_KEY,
    .authScheme.macScheme.macAlgo = HSE_MAC_ALGO_CMAC,
    .authScheme.macScheme.sch.cmac.cipherAlgo = HSE_CIPHER_ALGO_AES,
    .pKeyContainer      = gKeyContainer,
    .keyContainerLen    = KEY_CONTAINER_SIZE,
    .pAuth[0]           = gAuthTag[0],
    .pAuth[1]           = gAuthTag[1],
    .pAuthLen[0]        = (uint16_t *) &gAuthTagLen[0],
    .pAuthLen[1]        = (uint16_t *) &gAuthTagLen[1],
};

#ifndef EXPORT_TEXT
hseSrvResponse_t HseUsecase_KeyMgmt_ExportKey(void)
{

    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    _TRY_START;

    /*--- export rsa pub key ---*/

    /* set export key output len */
    hseSrvResponse = HseMid_KeyMgmt_GetKeyInfo( EXPORT_RSA_KEY , &gUseCaseKeyInfo );
    *(gsRsaExportKeyLen.rsa.pModLen) = BITS_TO_BYTES(gUseCaseKeyInfo.keyBitLen);
    *(gsRsaExportKeyLen.rsa.pPubLen) = (gUseCaseKeyInfo.specific.pubExponentSize);
    /* set auth tag output size */
    *(gsExportAuth.pAuthLen[0]) = sizeof(gAuthTag[0]);
    *(gsExportAuth.pAuthLen[1]) = sizeof(gAuthTag[1]);
    MEMSET( gKeyContainer, 0, KEY_CONTAINER_SIZE );

    hseSrvResponse = HseMid_KeyMgmt_ExportKey(
        EXPORT_RSA_KEY,
        (hseKeyInfo_t *) &gUseCaseKeyInfo,
        (hseMid_ExportKeyVal_t*)&gsRsaExportKeyVal,
        (hseMid_ExportKeyLen_t*) &gsRsaExportKeyLen,
        (hseKeyFormat_t*) NULL,
        (hseFrm_KeyCipher_t *) NULL,
        (hseFrm_KeyAuth_t *) NULL
        );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /*--- export rsa pub key ---*/

    _TRY_END;

    return hseSrvResponse;
}
#else
hseSrvResponse_t HseUsecase_KeyMgmt_ExportKey(void)
{

    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    _TRY_START;
    /*--- export sym pub key ---*/

    /* set export key output len */
    hseSrvResponse = HseMid_KeyMgmt_GetKeyInfo( EXPORT_SYM_KEY , &gUseCaseKeyInfo );
    *(gsSymExportKeyLen.sym.pKeyLen) = BITS_TO_BYTES(gUseCaseKeyInfo.keyBitLen);

    /* set auth tag output size */
    *(gsExportAuth.pAuthLen[0]) = sizeof(gAuthTag[0]);
    *(gsExportAuth.pAuthLen[1]) = sizeof(gAuthTag[1]);
    MEMSET( gKeyContainer, 0, KEY_CONTAINER_SIZE );

    hseSrvResponse = HseMid_KeyMgmt_ExportKey
            (
                EXPORT_SYM_KEY,
                (hseKeyInfo_t *)&gUseCaseKeyInfo,
                (hseMid_ExportKeyVal_t*)&gsSymExportKeyVal,
                (hseMid_ExportKeyLen_t*)&gsSymExportKeyLen,
                (hseKeyFormat_t*)NULL,
                (hseFrm_KeyCipher_t*)&gsExportCipher,
                (hseFrm_KeyAuth_t*)&gsExportAuth
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_KeyMgmt_GetPlainSymKey
            (
                EXPORT_FORMAT_CIPHER_KEY,
                EXPORT_FORMAT_AUTH_KEY,
                (hseKeyInfo_t *) &gUseCaseKeyInfo,
                (hseMid_ExportKeyVal_t*)&gsSymExportKeyVal,
                (hseFrm_KeyCipher_t*)&gsExportCipher,
                (hseFrm_KeyAuth_t*)&gsExportAuth
            );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /*--- export sym pub key ---*/


    /*--- export rsa pub key ---*/

    /* set export key output len */
    hseSrvResponse = HseMid_KeyMgmt_GetKeyInfo( EXPORT_RSA_KEY , &gUseCaseKeyInfo );
    *(gsRsaExportKeyLen.rsa.pModLen) = BITS_TO_BYTES(gUseCaseKeyInfo.keyBitLen);
    *(gsRsaExportKeyLen.rsa.pPubLen) = (gUseCaseKeyInfo.specific.pubExponentSize);
    /* set auth tag output size */
    *(gsExportAuth.pAuthLen[0]) = sizeof(gAuthTag[0]);
    *(gsExportAuth.pAuthLen[1]) = sizeof(gAuthTag[1]);
    MEMSET( gKeyContainer, 0, KEY_CONTAINER_SIZE );

    hseSrvResponse = HseMid_KeyMgmt_ExportKey(
        EXPORT_RSA_KEY,
        (hseKeyInfo_t *) &gUseCaseKeyInfo,
        (hseMid_ExportKeyVal_t*)&gsRsaExportKeyVal,
        (hseMid_ExportKeyLen_t*) &gsRsaExportKeyLen,
        (hseKeyFormat_t*) NULL,
        (hseFrm_KeyCipher_t *) NULL,
        (hseFrm_KeyAuth_t *) NULL
        );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /*--- export rsa pub key ---*/

    _TRY_END;

    return hseSrvResponse;
}
#endif

/*
 * rsa
 */
/********************************************/
/*
 INPUT: The length of the salt in bytes. It must fulfill one of the
    following conditions:
    0 <= saltLength <= 62 if the key length is 128 bytes and
    SHA-512 is used as hash algorithm;
    0 <= saltLength <= hashLength otherwise, where hashLength
    denotes the output length of the chosen hash algorithm.
 */
hseSrvResponse_t HseUsecase_Crypto_Sign(void)
{
    hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseAuthScheme_t authSch ;

    _TRY_START;

    /* HSE_SIGN_RSASSA_PSS */
    gAuthTagLen[0] = ARRAY_SIZE(gAuthTag[0]);
    gAuthTagLen[1] = ARRAY_SIZE(gAuthTag[1]);
    MEMSET( gAuthTag[0] , 0, gAuthTagLen[0] );
    MEMSET( gAuthTag[1] , 0, gAuthTagLen[1] );

	HseMid_Crypto_FillSignAuthScheme
	(
		&authSch,
		HSE_SIGN_RSASSA_PSS,
		HSE_HASH_ALGO_SHA2_256,
		RSA_SALT_LEN,
		false,
		0, NULL
	);

    hseSrvResponse = HseMid_Crypto_Auth(
                                    RSA_GEN_KEY,
									&authSch,
                                    HSE_AUTH_DIR_GENERATE,
									gPlainText128Len_0, (const uint8_t*)gPlainText128_0,
									&(gAuthTagLen[0]), gAuthTag[0],
									&(gAuthTagLen[1]), gAuthTag[1],
                                    NULL,
                                    NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_Crypto_Auth(
                                    RSA_VER_KEY,
                                    &authSch,
                                    HSE_AUTH_DIR_VERIFY,
									gPlainText128Len_0, (const uint8_t*)gPlainText128_0,
									&(gAuthTagLen[0]), gAuthTag[0],
									&(gAuthTagLen[1]), gAuthTag[1],
                                    NULL,
                                    NULL
                                  );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    /* HSE_SIGN_RSASSA_PSS */

    _TRY_END;

    return hseSrvResponse;
}

/********************************************/

/*
 * aes cmac
 */
hseSrvResponse_t HseUsecase_Crypto_Mac(void)
{
	hseSrvResponse_t hseSrvResponse = 0xFFFFFFFF;

    hseAuthScheme_t authSch ;

    _TRY_START;
    /* HSE_MAC_ALGO_CMAC */
    gAuthTagLen[0] = ARRAY_SIZE(gAuthTag[0]);
    MEMSET( gAuthTag[0] , 0, gAuthTagLen[0] );

    HseMid_Crypto_FillMacAuthScheme
	(
       &authSch,
       HSE_MAC_ALGO_CMAC,
       0,
       0, NULL
	);

    hseSrvResponse = HseMid_Crypto_Auth(
                                   AES_GEN_KEY,
									&authSch,
                                   HSE_AUTH_DIR_GENERATE,
								   gPlainText128Len_0, (const uint8_t*)gPlainText128_0,
                                   &(gAuthTagLen[0]), gAuthTag[0],
                                   NULL, NULL,
                                   NULL,
                                   NULL
                                 );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );

    hseSrvResponse = HseMid_Crypto_Auth(
                                   AES_VER_KEY,
                                   &authSch,
                                   HSE_AUTH_DIR_VERIFY,
								   gPlainText128Len_0, (const uint8_t*)gPlainText128_0,
                                   &(gAuthTagLen[0]), gAuthTag[0],
                                   NULL, NULL,
                                   NULL,
                                   NULL
                                 );
    _THROW_DIFF( HSE_SRV_RSP_OK , hseSrvResponse );
    /* HSE_MAC_ALGO_CMAC */

//	Debug_Printf(PRINT_LEVEL_LOG,"hseSrvResponse = %x\r\n", hseSrvResponse);
//
//	Debug_Printf(PRINT_LEVEL_LOG,"cmac : ");
//	for(uint8_t i = 0; i < 16; i++)
//	{
//		Debug_Printf(PRINT_LEVEL_LOG,"%x ", gAuthTag[0][i]);
//	}
//	Debug_Printf(PRINT_LEVEL_LOG,"\r\n");

    _TRY_END;

    return hseSrvResponse;
}

/*
 * hash
 */
extern int FLASH_READ(unsigned int addr, unsigned int len, unsigned char* rx_buf);
hseSrvResponse_t HseUsecase_Crypto_HashStreamExample(void)
{
    hseSrvResponse_t srvResponse = HSE_SRV_RSP_GENERAL_ERROR;

    hsePort_HseReqParam_t hseReqParam ;

    HsePort_FillHseReqParam
    (
        &hseReqParam ,
		HSE_PORT_REQ_TYPE_SYNC,
		0,
		100000,
        NULL,
        NULL
    );

    hseFrm_SrvParam_t* pSrvParam = NULL;
    pSrvParam = (hseFrm_SrvParam_t*)malloc(sizeof(hseFrm_SrvParam_t));

	pSrvParam->accessMode = HSE_ACCESS_MODE_START;
	pSrvParam->streamId = 0;
	pSrvParam->sgtOption = HSE_SGT_OPTION_NONE;
	srvResponse = HseFrm_Crypto_Hash(
								HSE_HASH_ALGO_SHA2_256,
								0, NULL,
								0, NULL,
								pSrvParam,
								&hseReqParam
							 );

//	int len = 0x4a1aa;
	int len = 0x1001;
	int Len = len / 1024;
	int LenLeft = len % 1024;
	uint8_t tmp_data[1024] = {0};
	for(int i = 0; i < Len; i++)
	{
		FLASH_READ(0x00500000 + i*1024, 1024, tmp_data);
		pSrvParam->accessMode = HSE_ACCESS_MODE_UPDATE;
		pSrvParam->streamId = 0;
		pSrvParam->sgtOption = HSE_SGT_OPTION_NONE;
		srvResponse = HseFrm_Crypto_Hash(
									HSE_HASH_ALGO_SHA2_256,
									1024, tmp_data,
									&(HASH_OUT_LEN[0]) , HASH_OUT[0],
									pSrvParam,
									&hseReqParam
								 );

//		Debug_Printf(PRINT_LEVEL_LOG,"update[%d] srvResponse = %x\r\n",i ,srvResponse);
		memset(tmp_data, 0, 1024);
	}

	FLASH_READ(0x00500000 + Len*1024, LenLeft, tmp_data);
	pSrvParam->accessMode = HSE_ACCESS_MODE_FINISH;
	pSrvParam->streamId = 0;
	pSrvParam->sgtOption = HSE_SGT_OPTION_NONE;
	srvResponse = HseFrm_Crypto_Hash(
								HSE_HASH_ALGO_SHA2_256,
								LenLeft, tmp_data,
								&(HASH_OUT_LEN[0]) , HASH_OUT[0],
								pSrvParam,
								&hseReqParam
							 );


//	Debug_Printf(PRINT_LEVEL_LOG,"finish srvResponse = %x\r\n", srvResponse);

//	Debug_Printf(PRINT_LEVEL_LOG,"hash : ");
//	for(uint8_t i = 0; i < 32; i++)
//		Debug_Printf(PRINT_LEVEL_LOG,"%x ",HASH_OUT[0][i]);
//	Debug_Printf(PRINT_LEVEL_LOG,"\r\n");

    free(pSrvParam);
    return srvResponse;
}

uint8_t HseInitFlag = 0;
void hse_init()
{
    /* Write your code here */

	while ( FALSE == HSE_CheckStatus(HSE_STATUS_INIT_OK) )
	{
		;
	}

    /* register api for service and fls */
    HsePort_ConfigHseIf( (hsePort_HseIf_t*)&gsHseIfCfg );
    HsePort_ConfigFlsIf( (hsePort_FlsIf_t*)&gsFlsIfCfg );
    HsePort_ConfigMutexIf( (hsePort_MutexIf_t*)&gsMutexIfCfg[0] );

//    OsIf_Init(NULL);
//    C40_Ip_Init(&C40_Ip_InitCfg);

    if(Hse_Ip_Init(0, &HseIp_aMuState[0]) == HSE_IP_STATUS_SUCCESS)
    {
    	Debug_Printf(PRINT_LEVEL_LOG,"[hse_init] hse init ok.\r\n");
    }

    HseInitFlag = 1;
}

void hse_demo()
{
    volatile hseSrvResponse_t hseSrvResponse = 0xffffffff;
    (void) hseSrvResponse;

    static uint8_t gEraseFlag = 1;
    if( 1 == gEraseFlag )
    {
        /* erase secure NVM, all keys and smr will be erased */
        HseFrm_Admin_EraseNvm();
        gEraseFlag = 0 ;
    }

    /* Check if NVM and RAM keys already formatted */
    /* format NVM and RAM key catalog */

    if (FALSE == HSE_CheckStatus(HSE_STATUS_INSTALL_OK) )
    {
        /*
         the HSE LIB midware Attr will copy the input/output data in/out to the non-cacheable ram,
         so the address of SetAttr/GetAttr function don't need to put in non-cacheable ram,
         but the other service still need put the temp var/data address in the non-cacheable ram
        */
        hseMid_Attr_t tmpAttrVal = {0};

        /* set the NVM key store attr, the NVM will import to ram */
        tmpAttrVal.publishNvmKeystoreRamToFlash_RAM_RW = HSE_CFG_YES ;

        hseSrvResponse = HseMid_Admin_SetAttr( HSE_ENABLE_PUBLISH_KEY_STORE_RAM_TO_FLASH_ATTR_ID,  sizeof(tmpAttrVal.publishNvmKeystoreRamToFlash_RAM_RW), &tmpAttrVal, NULL );

        hseSrvResponse = HseFrm_Key_FormatCatalogs( gHseKeyCfg_NvmCatalog, gHseKeyCfg_RamCatalog );

        hseSrvResponse = HseMid_KeyMgmt_ConfigKeyList( gHseKeyCfg_NvmKeyList , gHseKeyCfg_NvmKeyListSize , false , true );

        /* Application requests the firmware to write the NVM keys from RAM mirrored keystore into the data flash */
        hseSrvResponse = HseFrm_Admin_PublishNvmKeyStoreRamToFlash();

    }

//    hseSrvResponse = HseMid_KeyMgmt_ConfigKeyList(gHseKeyCfg_RamKeyList, gHseKeyCfg_RamKeyListSize, false, true);

    hseSrvResponse = HseUsecase_KeyMgmt_ImportKey();

    hseSrvResponse = HseUsecase_KeyMgmt_ExportKey();

//    hseSrvResponse = HseUsecase_KeyMgmt_ExportKey();

//    hseSrvResponse = HseUsecase_Crypto_Mac();

//    hseSrvResponse = HseUsecase_Crypto_HashAsync();

//    hseSrvResponse = HseUsecase_Crypto_HashStreamExample();

//    hseSrvResponse = HseUsecase_Crypto_RsaCipher();

//    hseSrvResponse = HseUsecase_Crypto_Sign();
}

void HseRand()
{
	volatile hseSrvResponse_t hseSrvResponse = 0xffffffff;

	uint8_t SMR_AUTH_TAG[16] = {0x00};
	uint32_t rngSize = 16;
	hseSrvResponse = HseFrm_Random_GetRngNum(&SMR_AUTH_TAG[0] , rngSize, HSE_RNG_CLASS_DRG3 );
//	Debug_Printf(PRINT_LEVEL_LOG,"hseSrvResponse = %x\r\n", hseSrvResponse);

	Debug_Printf(PRINT_LEVEL_LOG,"rand : ");
	for(uint8_t i = 0; i < 16; i++)
	{
		Debug_Printf(PRINT_LEVEL_LOG,"%x ", SMR_AUTH_TAG[i]);
	}
	Debug_Printf(PRINT_LEVEL_LOG,"\r\n");

	if(hseSrvResponse == HSE_SRV_RSP_OK)
		Debug_Printf(PRINT_LEVEL_LOG,"RAND TEST OK!!!\r\n");
}

hsePort_HseReqParam_t hseReqParam ;
uint8_t HseHashMode = HSE_ACCESS_MODE_FINISH;

hseSrvResponse_t HseHashStart()
{
    hseSrvResponse_t srvResponse = HSE_SRV_RSP_GENERAL_ERROR;

    HsePort_FillHseReqParam
    (
        &hseReqParam ,
    	HSE_PORT_REQ_TYPE_SYNC,
    	0,
    	100000,
        NULL,
        NULL
    );

    hseFrm_SrvParam_t* pSrvParam = NULL;
    pSrvParam = (hseFrm_SrvParam_t*)malloc(sizeof(hseFrm_SrvParam_t));

	pSrvParam->accessMode = HSE_ACCESS_MODE_START;
	pSrvParam->streamId = 0;
	pSrvParam->sgtOption = HSE_SGT_OPTION_NONE;
	srvResponse = HseFrm_Crypto_Hash(
								HSE_HASH_ALGO_SHA2_256,
								0, NULL,
								0, NULL,
								pSrvParam,
								&hseReqParam
							 );

	HseHashMode = HSE_ACCESS_MODE_START;

    free(pSrvParam);
    return srvResponse;
}

hseSrvResponse_t HseHashUpdate(uint8_t *data, uint32_t len)
{
    hseSrvResponse_t srvResponse = HSE_SRV_RSP_GENERAL_ERROR;

//    HsePort_FillHseReqParam
//    (
//        &hseReqParam ,
//    	HSE_PORT_REQ_TYPE_SYNC,
//    	0,
//    	100000,
//        NULL,
//        NULL
//    );

    hseFrm_SrvParam_t* pSrvParam = NULL;
    pSrvParam = (hseFrm_SrvParam_t*)malloc(sizeof(hseFrm_SrvParam_t));

	pSrvParam->accessMode = HSE_ACCESS_MODE_UPDATE;
	pSrvParam->streamId = 0;
	pSrvParam->sgtOption = HSE_SGT_OPTION_NONE;
	srvResponse = HseFrm_Crypto_Hash(
								HSE_HASH_ALGO_SHA2_256,
								len, data,
								&(HASH_OUT_LEN[0]) , HASH_OUT[0],
								pSrvParam,
								&hseReqParam
							 );

	HseHashMode = HSE_ACCESS_MODE_UPDATE;

    free(pSrvParam);
    return srvResponse;
}

hseSrvResponse_t HseHashFinish(uint8_t *data, uint32_t len)
{
    hseSrvResponse_t srvResponse = HSE_SRV_RSP_GENERAL_ERROR;

//    HsePort_FillHseReqParam
//    (
//        &hseReqParam ,
//    	HSE_PORT_REQ_TYPE_SYNC,
//    	0,
//    	100000,
//        NULL,
//        NULL
//    );

    hseFrm_SrvParam_t* pSrvParam = NULL;
    pSrvParam = (hseFrm_SrvParam_t*)malloc(sizeof(hseFrm_SrvParam_t));

	pSrvParam->accessMode = HSE_ACCESS_MODE_FINISH;
	pSrvParam->streamId = 0;
	pSrvParam->sgtOption = HSE_SGT_OPTION_NONE;
	srvResponse = HseFrm_Crypto_Hash(
								HSE_HASH_ALGO_SHA2_256,
								len, data,
								&(HASH_OUT_LEN[0]) , HASH_OUT[0],
								pSrvParam,
								&hseReqParam
							 );

	HseHashMode = HSE_ACCESS_MODE_FINISH;

//	Debug_Printf(PRINT_LEVEL_LOG,"finsh hash : \r\n");
//	for(uint8_t i = 0; i< 32; i++)
//	{
//		Debug_Printf(PRINT_LEVEL_LOG,"%02x ", HASH_OUT[0][i]);
//	}
//	Debug_Printf(PRINT_LEVEL_LOG,"\r\n");

    free(pSrvParam);
    return srvResponse;
}
