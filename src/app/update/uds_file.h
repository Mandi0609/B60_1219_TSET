#ifndef __UDS_FILE__
#define __UDS_FILE__

#include "stdio.h"
#include <stdint.h>

#define    maxNumberOfBlockLength     (2 * 1024)

//#define EFLASH_DRIVER_PATH          COM_APP_PKG_DIR"/eflash_driver.zip"
//#define EFLASH_APP_PATH             COM_APP_PKG_DIR"/eflash_app.zip"
//#define EFLASH_RSA_PRIVATE_KEY_PATH "/usrdata/rsa_private_key.pem"
////#define EFLASH_RSA_PUBLIC_KEY_PATH  "/usrdata/rsa_public_key.pem"
//#define EFLASH_RSA_PUBLIC_KEY_PATH  "/oemapp/eflash_rsa_public_key.pem"
//#define EFLASH_RSA_SIGN_PATH        "/usrdata/sign"

typedef enum
{

    TransferStart = 0,
    TransferEnd,

} TRANSFERDATASTATUS;

typedef struct
{

    uint32_t  ProgrammemoryAddress;
    uint32_t  ProgrammemorySize;
    uint32_t  ErasememoryAddress;
    uint32_t  ErasememorySize;
    uint8_t   blockSequenceCounter;
    TRANSFERDATASTATUS TransferStatus;
    //uint8_t   data[4 * 1024];
    uint32_t  datasize;

} TRANSFERDATACOFIG;


extern TRANSFERDATACOFIG TransferDataConfig;

//int uds_save_pkg_file(unsigned char *data,unsigned int len);
//int uds_pkg_upgrade(void);
//int uds_delete_file(const char *path);
////int uds_file_write(const char *path, unsigned char *data, unsigned int len, mode_t mode);
//
//int uds_EVP_DigestSignAlgorithm(char *pkey_file, char *in_file, char *out_file);
//int uds_EVP_DigestVerifyAlgorithm(char *pkey_file, char *in_file, char *out_file);

#endif
