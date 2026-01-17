/****************************************************************************
* Project               :   HseLib_Template_Rtd300
* Filename              :   HseCfg_KeyList_Template.h
* Origin Date           :   Jan 4, 2024
* Version               :   X.X.X
* Compiler              :   
* Target                :   
* Notes                 : 
* Author                :   nxf55009
*
*   (c) Copyright 2020 NXP Semiconductors
*   All Rights Reserved.
*
*   NXP Confidential. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly
*   accepting such terms or by downloading, installing, activating and/or otherwise
*   using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to be
*   bound by the applicable license terms, then you may not retain, install,
*   activate or otherwise use the software.
*************** INTERFACE CHANGE LIST ****************************************/
/*************** HEADER REVISION LOG *****************************************
*      Date          Version     Author         Description 
*  Jan 4, 2024			1.0		nxf55009 
*
*****************************************************************************/
/** @file 
 *  @brief This module : HseCfg_KeyList_Template.h
 * 
 *  This is the header file for the definition :
 */
#ifndef CONFIG_INC_HSECFG_KEYLIST_TEMPLATE_H_
#define CONFIG_INC_HSECFG_KEYLIST_TEMPLATE_H_

#ifdef __cplusplus
extern "C"{
#endif



#include "hse_interface.h"
#include <HseMid_KeyMgmt_ConfigKey.h>
#include <HseCfg_KeyVal_Template.h>

/*
    Key type                                                Description                                     Key catalog

    HSE_KEY_TYPE_AES                                        AES key                                         NVM & RAM
    HSE_KEY_TYPE_SHE                                AES key used with SHE specific services                 NVM & RAM
    HSE_KEY_TYPE_HMAC                                       HMAC key                                        NVM & RAM
    HSE_KEY_TYPE_RSA_PAIR                           RSA key pair (public & private) NVM only                NVM only
    HSE_KEY_TYPE_RSA_PUB                                RSA public key NVM & RAM                            NVM & RAM
    HSE_KEY_TYPE_RSA_PUB_EXT R         RSA public key, stored in application NVM & NVM & RAM                NVM & RAM
    HSE_KEY_TYPE_ECC_PAIR                       ECC key pair (public & private) NVM & RAM                   NVM & RAM
    HSE_KEY_TYPE_ECC_PUB                                ECC public key NVM & RAM                            NVM & RAM
    HSE_KEY_TYPE_ECC_PUB_EXT                ECC public key, stored in application NVM & NVM & RAM           NVM & RAM
    HSE_KEY_TYPE_DH_PAIR(removed in 0.2.40.0)       DH key pair (public & private) NVM & RAM                NVM & RAM
    HSE_KEY_TYPE_DH_PUB (removed in 0.2.40.0)               DH public key NVM & RAM                         NVM & RAM
    HSE_KEY_TYPE_SHARED_SECRET          Shared secret, can be used to derive a secret key RAM only          RAM only
*/


#define GET_GROUP_ID_FROM_PREV(PREV_GROUP)                           ( PREV_GROUP + 1u)

/* ---------------------------------------------- DEFINE NVM KEY CATALOG START ------------------------------------------------ */

#define CATALOG_NVM_CFG \
{\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_ANY,   HSE_KEY_TYPE_SHE,            3U,          HSE_KEY128_BITS , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_CUST,  HSE_KEY_TYPE_AES,            4U,          HSE_KEY128_BITS , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_CUST,  HSE_KEY_TYPE_AES,            3U,          HSE_KEY256_BITS , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_CUST,  HSE_KEY_TYPE_HMAC,           2U,          HSE_KEY1024_BITS, {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_CUST,  HSE_KEY_TYPE_RSA_PAIR,       3U,          HSE_KEY4096_BITS, {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_CUST,  HSE_KEY_TYPE_RSA_PUB,        2U,          HSE_KEY4096_BITS, {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_CUST,  HSE_KEY_TYPE_RSA_PUB_EXT,    2U,          HSE_KEY4096_BITS, {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_CUST,  HSE_KEY_TYPE_ECC_PAIR,       2U,          HSE_KEY521_BITS , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_CUST,  HSE_KEY_TYPE_ECC_PUB,        2U,          HSE_KEY521_BITS , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_CUST,  HSE_KEY_TYPE_ECC_PUB_EXT,    2U,          HSE_KEY521_BITS , {0} },\
    { 0U             , 0U               ,   0U                      ,    0U,         0U               , {0} },\
}

/* ----------------------------------------------- DEFINE NVM KEY CATALOG END ------------------------------------------------- */


/* --------------------------------------------------- define NVM key group -------------------------------------------------- */

#define NVM_ANY_SHE_AES128_GROUP                                     (0u)
#define NVM_CUST_AES128_GROUP                                        ( GET_GROUP_ID_FROM_PREV(NVM_ANY_SHE_AES128_GROUP) )
#define NVM_CUST_AES256_GROUP                                        ( GET_GROUP_ID_FROM_PREV(NVM_CUST_AES128_GROUP) )
#define NVM_CUST_HMAC1024_GROUP                                      ( GET_GROUP_ID_FROM_PREV(NVM_CUST_AES256_GROUP) )

#define NVM_CUST_RSA4096_PAIR_GROUP                                  ( GET_GROUP_ID_FROM_PREV(NVM_CUST_HMAC1024_GROUP) )
#define NVM_CUST_RSA4096_PUB_GROUP                                   ( GET_GROUP_ID_FROM_PREV(NVM_CUST_RSA4096_PAIR_GROUP) )
#define NVM_CUST_RSA4096_PUBEXT_GROUP                                ( GET_GROUP_ID_FROM_PREV(NVM_CUST_RSA4096_PUB_GROUP) )

#define NVM_CUST_ECC521_PAIR_GROUP                                   ( GET_GROUP_ID_FROM_PREV(NVM_CUST_RSA4096_PUBEXT_GROUP) )
#define NVM_CUST_ECC521_PUB_GROUP                                    ( GET_GROUP_ID_FROM_PREV(NVM_CUST_ECC521_PAIR_GROUP) )
#define NVM_CUST_ECC521_PUBEXT_GROUP                                 ( GET_GROUP_ID_FROM_PREV(NVM_CUST_ECC521_PUB_GROUP) )



/* --------------------------------------------------- define NVM key group -------------------------------------------------- */


/* ----------------------------------------------------- define NVM key ------------------------------------------------------ */

/* ----------------------- define NVM CUST key  ---------------------- */

/* NVM_ANY_SHE_AES128_GROUP 0*/
#define NVM_CUST_SHE_AES128_KEY_0                    GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_ANY_SHE_AES128_GROUP , 0)
#define NVM_CUST_SHE_AES128_KEY_1                    GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_ANY_SHE_AES128_GROUP , 1)

/* NVM_CUST_AES128_GROUP 1 */
#define NVM_CUST_AES128_KEY_0                        GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_AES128_GROUP, 0)
#define NVM_CUST_AES128_KEY_1                        GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_AES128_GROUP, 1)
#define NVM_CUST_AES128_KEY_2                        GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_AES128_GROUP, 2)

/* NVM_CUST_AES256_GROUP 2 */
#define NVM_CUST_AES256_KEY_0                        GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_AES256_GROUP, 0)
#define NVM_CUST_AES256_KEY_1                        GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_AES256_GROUP, 1)
#define NVM_CUST_AES256_KEY_2                        GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_AES256_GROUP, 2)

/* NVM_CUST_HMAC1024_GROUP 3 */
#define NVM_CUST_HMAC_KEY512_0                       GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_HMAC1024_GROUP, 0)
#define NVM_CUST_HMAC_KEY512_1                       GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_HMAC1024_GROUP, 1)

/* NVM_CUST_RSA4096_PAIR_GROUP 4 */
#define NVM_CUST_RSA2048_PAIR_KEY_0                  GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_RSA4096_PAIR_GROUP, 0)
#define NVM_CUST_RSA2048_PAIR_KEY_1                  GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_RSA4096_PAIR_GROUP, 1)


/* NVM_CUST_RSA4096_PUB_GROUP 5 */
#define NVM_CUST_RSA2048_PUB_KEY_0                   GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_RSA4096_PUB_GROUP, 0)
#define NVM_CUST_RSA2048_PUB_KEY_1                   GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_RSA4096_PUB_GROUP, 1)

/* NVM_CUST_RSA4096_PUB_GROUP 6 */
#define NVM_CUST_RSA2048_PUBEXT_KEY_0                GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_RSA4096_PUBEXT_GROUP, 0)


/* NVM_CUST_ECC521_PAIR_GROUP 7 */
#define NVM_CUST_ECC256_PAIR_KEY_0                   GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_ECC521_PAIR_GROUP, 0)
#define NVM_CUST_ECC256_PAIR_KEY_1                   GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_ECC521_PAIR_GROUP, 1)


/* NVM_CUST_ECC521_PUB_GROUP 8 */
#define NVM_CUST_ECC256_PUB_KEY_0                    GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_ECC521_PUB_GROUP, 0)
#define NVM_CUST_ECC256_PUB_KEY_1                    GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_ECC521_PUB_GROUP, 1)

/* NVM_CUST_ECC521_PUB_EXT_GROUP 9 */
#define NVM_CUST_ECC256_PUB_EXT_KEY_0                GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_NVM, NVM_CUST_ECC521_PUBEXT_GROUP, 0)

/* ----------------------- define NVM CUST key  ---------------------- */



/* ------------------------------------------------- DEFINE NVM KEY END --------  ------------------------------------------ */



/* ---------------------------------------------- DEFINE RAM KEY CATALOG START ---------------------------------------------- */

#define CATALOG_RAM_CFG \
{\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_ANY,   HSE_KEY_TYPE_SHE,            3U,         HSE_KEY128_BITS  , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_ANY,   HSE_KEY_TYPE_AES,            4U,         HSE_KEY128_BITS  , {0} },\
    { HSE_MU0_MASK,    HSE_KEY_OWNER_ANY,   HSE_KEY_TYPE_AES,            3U,         HSE_KEY256_BITS  , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_ANY,   HSE_KEY_TYPE_HMAC,           2U,         HSE_KEY1024_BITS , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_ANY,   HSE_KEY_TYPE_RSA_PUB,        2U,         HSE_KEY4096_BITS , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_ANY,   HSE_KEY_TYPE_RSA_PUB_EXT,    2U,         HSE_KEY4096_BITS , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_ANY,   HSE_KEY_TYPE_ECC_PAIR,       2U,         HSE_KEY521_BITS  , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_ANY,   HSE_KEY_TYPE_ECC_PUB,        2U,         HSE_KEY521_BITS  , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_ANY,   HSE_KEY_TYPE_ECC_PUB_EXT,    2U,         HSE_KEY521_BITS  , {0} },\
    { HSE_ALL_MU_MASK, HSE_KEY_OWNER_ANY,   HSE_KEY_TYPE_SHARED_SECRET,  2U,         HSE_KEY2048_BITS , {0} },\
    { 0U             , 0U               ,   0U                        ,  0U,         0U               , {0} },\
}

/* ----------------------------------------------- DEFINE RAM KEY CATALOG END ------------------------------------------------ */

/* ------------------------------------------------- define RAM key group --------------------------------------------------- */

#define RAM_ANY_SHE_AES128_GROUP                                     (0u)
#define RAM_ANY_AES128_GROUP                                         ( GET_GROUP_ID_FROM_PREV(RAM_ANY_SHE_AES128_GROUP) )
#define RAM_ANY_AES256_GROUP                                         ( GET_GROUP_ID_FROM_PREV(RAM_ANY_AES128_GROUP) )
#define RAM_ANY_HMAC1024_GROUP                                       ( GET_GROUP_ID_FROM_PREV(RAM_ANY_AES256_GROUP) )
/*
 RSA key pair is NVM only!
*/
#define RAM_ANY_RSA4096_PUB_GROUP                                    ( GET_GROUP_ID_FROM_PREV(RAM_ANY_HMAC1024_GROUP) )
#define RAM_ANY_RSA4096_PUBEXT_GROUP                                 ( GET_GROUP_ID_FROM_PREV(RAM_ANY_RSA4096_PUB_GROUP) )

#define RAM_ANY_ECC521_PAIR_GROUP                                    ( GET_GROUP_ID_FROM_PREV(RAM_ANY_RSA4096_PUBEXT_GROUP) )
#define RAM_ANY_ECC521_PUB_GROUP                                     ( GET_GROUP_ID_FROM_PREV(RAM_ANY_ECC521_PAIR_GROUP) )
#define RAM_ANY_ECC521_PUBEXT_GROUP                                  ( GET_GROUP_ID_FROM_PREV(RAM_ANY_ECC521_PUB_GROUP) )

#define RAM_ANY_SHARED_SECRET_2048_GROUP                             ( GET_GROUP_ID_FROM_PREV(RAM_ANY_ECC521_PUBEXT_GROUP) )

/* --------------------------------------------------- define RAM key group -------------------------------------------------- */


/* ----------------------------------------------------- define RAM key ------------------------------------------------------ */

/* RAM_ANY_SHE_AES128_GROUP 0*/
#define RAM_ANY_SHE_AES128_KEY_0                    GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_SHE_AES128_GROUP , 0)
#define RAM_ANY_SHE_AES128_KEY_1                    GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_SHE_AES128_GROUP , 1)

/* RAM_ANY_AES128_GROUP 1 */
#define RAM_ANY_AES128_KEY_0                        GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_AES128_GROUP, 0)
#define RAM_ANY_AES128_KEY_1                        GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_AES128_GROUP, 1)
#define RAM_ANY_AES128_KEY_2                        GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_AES128_GROUP, 2)

/* RAM_ANY_AES256_GROUP 2 */
#define RAM_ANY_AES256_KEY_0                        GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_AES256_GROUP, 0)
#define RAM_ANY_AES256_KEY_1                        GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_AES256_GROUP, 1)
#define RAM_ANY_AES256_KEY_2                        GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_AES256_GROUP, 2)

/* RAM_ANY_HMAC1024_GROUP 3 */
#define RAM_ANY_HMAC_KEY512_0                       GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_HMAC1024_GROUP, 0)
#define RAM_ANY_HMAC_KEY512_1                       GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_HMAC1024_GROUP, 1)

/* RAM_ANY_RSA4096_PAIR_GROUP 4 */
#define RAM_ANY_RSA2048_PAIR_KEY_0                  GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_RSA4096_PAIR_GROUP, 0)
#define RAM_ANY_RSA2048_PAIR_KEY_1                  GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_RSA4096_PAIR_GROUP, 1)


/* RAM_ANY_RSA4096_PUB_GROUP 5 */
#define RAM_ANY_RSA2048_PUB_KEY_0                   GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_RSA4096_PUB_GROUP, 0)
#define RAM_ANY_RSA2048_PUB_KEY_1                   GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_RSA4096_PUB_GROUP, 1)

/* RAM_ANY_RSA4096_PUB_GROUP 6 */
#define RAM_ANY_RSA2048_PUBEXT_KEY_0                GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_RSA4096_PUBEXT_GROUP, 0)


/* RAM_ANY_ECC521_PAIR_GROUP 7 */
#define RAM_ANY_ECC256_PAIR_KEY_0                   GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_ECC521_PAIR_GROUP, 0)
#define RAM_ANY_ECC256_PAIR_KEY_1                   GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_ECC521_PAIR_GROUP, 1)


/* RAM_ANY_ECC521_PUB_GROUP 8 */
#define RAM_ANY_ECC256_PUB_KEY_0                    GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_ECC521_PUB_GROUP, 0)
#define RAM_ANY_ECC256_PUB_KEY_1                    GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_ECC521_PUB_GROUP, 1)

/* RAM_ANY_ECC521_PUB_EXT_GROUP 9 */
#define RAM_ANY_ECC256_PUB_EXT_KEY_0                GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_ECC521_PUBEXT_GROUP, 0)


/* RAM_ANY_SHARED_SECRET_2048_GROUP 12 */
#define RAM_ANY_SHARED_SECRET_2048_KEY_0            GET_KEY_HANDLE(HSE_KEY_CATALOG_ID_RAM, RAM_ANY_SHARED_SECRET_2048_GROUP, 0)

/* --------------------------------------------------- DEFINE NVM KEY END -------------------------------------------------- */




extern const hseKeyGroupCfgEntry_t  gHseKeyCfg_NvmCatalog[];
extern const hseKeyGroupCfgEntry_t  gHseKeyCfg_RamCatalog[];

extern const hseMid_ConfigKeyElem_t gHseKeyCfg_NvmKeyList[];
extern const uint16_t               gHseKeyCfg_NvmKeyListSize;

extern const hseMid_ConfigKeyElem_t gHseKeyCfg_RamKeyList[];
extern const uint16_t               gHseKeyCfg_RamKeyListSize;


#ifdef __cplusplus
}
#endif

#endif /* CONFIG_INC_HSECFG_KEYLIST_TEMPLATE_H_ */
/** @} */
