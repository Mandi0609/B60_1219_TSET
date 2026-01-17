//#include <stdint.h>
//#include <stdio.h>
//#include <errno.h>
//#include <unistd.h>
//#include <fcntl.h>
//#include <sys/types.h>
//#include <sys/stat.h>
//#include <sys/mman.h>
//
#include "uds_file.h"
//#include "file.h"
//#include "dir.h"
//#include "upg.h"
//#include "error.h"
//#include "log.h"
//
//#include "openssl/err.h"
//#include "openssl/evp.h"
//#include "openssl/rsa.h"
//#include "openssl/bn.h"
//#include "openssl/engine.h"
//
//
TRANSFERDATACOFIG TransferDataConfig;
//
//int uds_delete_file(const char *path)
//{
//   int ret;
//   //int fd = -1;
//   if (0 == dir_exists(COM_APP_PKG_DIR))
//   {
//       ret = dir_make_path(COM_APP_PKG_DIR, S_IRUSR | S_IWUSR | S_IXUSR, false);
//       if (ret != 0)
//       {
//            ERROR("dir make failed ret=%d", ret);
//           return -1;
//       }
//   }
//   if (1 == file_exists(path))
//   {
//       file_delete(path);
//   }
//    return 0;
//}
//
//int uds_file_write(const char *path, unsigned char *data, unsigned int len, mode_t mode)
//{
//    int fd, ret ;
//
//    /* create file_path.new */
//    fd = open(path, O_WRONLY | O_APPEND | O_CREAT, mode);
//
//    if (fd < 0)
//    {
//        ERROR("unable to open file '%s' for writing", path);
//        return -1;
//    }
//
//    ret = dev_write(fd, data, len);
//    fsync(fd);
//    close(fd);
//    
//    return ret;
//}
//
//
//int uds_save_pkg_file(unsigned char *data,unsigned int len)
//{
//    int ret;
//    //int fd = -1;
//    if (0 == dir_exists(COM_APP_PKG_DIR))
//    {
//        ret = dir_make_path(COM_APP_PKG_DIR, S_IRUSR | S_IWUSR | S_IXUSR, false);
//        if (ret != 0)
//        {
//            return -1;
//        }
//    }
//    if (1 == file_exists(COM_APP_PKG_DIR"/"COM_PKG_FILE))
//    {
//        file_delete(COM_APP_PKG_DIR"/"COM_PKG_FILE);
//    }
//    /*
//    fd = file_create(path, 0644);
//    if (fd <= 0)
//    {
//        return -2;
//    }
//    */
//    ret = file_write_atomic(COM_APP_PKG_DIR"/"COM_PKG_FILE,data,len, S_IRUSR | S_IWUSR | S_IXUSR);
//    if (ret != 0)
//    {
//        return -3;
//    }
//    
//    return 0;
//}
//
//int uds_pkg_upgrade(void)
//{
//	//return upg_app_start(COM_APP_PKG_DIR"/"COM_PKG_FILE);
//    return upg_req(EFLASH_APP_PATH);
//}
//
//int uds_EVP_DigestSignAlgorithm(char *pkey_file, char *in_file, char *out_file) {
//  int ret = 0;
//  EVP_PKEY *pkey = NULL;
//  EVP_MD_CTX *md_ctx;
//  EVP_PKEY_CTX *pkey_ctx;
//
//  BIO *bio;
//  //FILE *in_fp = NULL, *out_fp = NULL;
//  FILE *out_fp = NULL;
//  int in_fd;
//  struct stat sta;
//  void *dat;
//  int sig_len;
//  //int inlen, outlen;
//  //unsigned char inbuf[1024];
//  unsigned char sig_buf[256];
//
//  md_ctx = EVP_MD_CTX_new();
//  if (md_ctx == NULL)
//  {
//      ERROR("EVP_MD_CTX_new is NULL");
//      return -1;
//  }
//
//  INFOR("Get PEM KEY\n");
//  bio = BIO_new(BIO_s_file());
//  BIO_read_filename(bio, pkey_file);
//  PEM_read_bio_PrivateKey(bio, &pkey, NULL, NULL);
//  if (pkey == NULL) {
//      ERROR("read prikey error \n");
//      ret = -1;
//      goto exit1;
//  }
//  INFOR("Get PEM KEY Done.\n");
//
//    if ((in_fd = open(in_file, O_RDONLY)) < 0)
//    {
//        ret = -6;
//        ERROR("Failed dst open file '%s': %s", in_file, ERRSTR);
//        goto exit1;
//    }
//
//    if (fstat(in_fd, &sta) < 0)
//    {
//        ret = -7;
//        ERROR("Failed dst get size of file '%s': %s", in_file, ERRSTR);
//        goto exit2;
//    }
//
//    if ((dat = mmap(NULL, sta.st_size, PROT_READ, MAP_PRIVATE, in_fd, 0)) == MAP_FAILED)
//    {
//        ret = -8;
//        ERROR("Failed dst map file '%s': %s", in_file, ERRSTR);
//        goto exit2;
//    }
//   //in_fp = fopen(in_file, "r");
//   out_fp = fopen(out_file, "wb");
//   
//   //inlen = fread(inbuf, 1, sizeof(inbuf), in_fp);
//   //if (inlen <= 0) {
//   ////    ret = -2;
//   //    goto exit2;
//   //}
//
//
//#if 0
//  EVP_MD_CTX_init(&md_ctx);
//
//  pkey = load_example_rsa_key();
//  if (pkey == NULL) {
//    goto out;
//  }
//
//  /* Test a simple AlgorithmIdentifier. */
//  if (!EVP_DigestSignInit(&md_ctx, &pkey_ctx, EVP_sha256(), NULL, pkey) |
//      !test_algorithm_roundtrip(&md_ctx, pkey)) {
//    fprintf(stderr, "RSA with SHA-256 failed\n");
//    goto out;
//  }
//
//  EVP_MD_CTX_cleanup(&md_ctx);
//#endif
//  EVP_MD_CTX_init(md_ctx);
//
//  /* Test RSA-PSS with custom parameters. */
//  if (!EVP_DigestSignInit(md_ctx, &pkey_ctx, EVP_sha256(), NULL, pkey) ||
//      !EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, RSA_PKCS1_PSS_PADDING) ||
//      !EVP_PKEY_CTX_set_rsa_mgf1_md(pkey_ctx, EVP_sha256())) {
//    ERROR("RSA-PSS failed\n");
//    ret = -3;
//    goto exit3;
//  }
//  EVP_DigestSignUpdate(md_ctx, dat, sta.st_size);
//  sig_len = sizeof(sig_buf);
//  ret = EVP_DigestSignFinal(md_ctx, sig_buf, &sig_len);
//
//   if (ret > 0) {
//       ret = fwrite(sig_buf, 1, sig_len, out_fp);
//       INFOR("Ok. ret %d\n", ret);
//       //fsync(fileno(out_fp));
//       if (ret != sig_len)
//        ret = -5;
//       else
//        ret = 0;
//   }
//   else {
//        ret = -4;
//       ERROR("Failed.\n");
//   }
//
//exit3:
//  munmap(dat, sta.st_size);
//
//  if (!ret) {
//    //BIO_print_errors_fp(stderr);
//  }
//
//  EVP_MD_CTX_free(md_ctx);
//  //EVP_MD_CTX_cleanup(&md_ctx);
//  if (pkey) {
//    EVP_PKEY_free(pkey);
//  }
//
//exit2:
//    //if (in_fp)
//      //  fclose(in_fp);
//    if (out_fp)
//        fclose(out_fp);
//    close(in_fd);
//exit1:
//    BIO_free(bio);
//
//  return ret;
//}
//
//int uds_EVP_DigestVerifyAlgorithm(char *pkey_file, char *in_file, char *sign_file) {
//  
//  int ret = -1;
//  EVP_PKEY *pkey = NULL;
//  EVP_MD_CTX *md_ctx;
//  EVP_PKEY_CTX *pkey_ctx = NULL;
//
//  BIO *bio;
//
//  int in_fd;
//  struct stat sta;
//  void *dat;
//
//  unsigned char sig_buf[256];
//  int sign_len = sizeof(sig_buf);
//
//  md_ctx = EVP_MD_CTX_new();
//  if (md_ctx == NULL)
//  {
//      ERROR("EVP_MD_CTX_new is NULL");
//      return -1;
//  }
//
//  INFOR("Get PEM KEY\n");
//  bio = BIO_new(BIO_s_file());
//  BIO_read_filename(bio, pkey_file);
//  PEM_read_bio_PUBKEY(bio, &pkey, NULL, NULL);
//  if (pkey == NULL) {
//      ERROR("read prikey error \n");
//      ret = -1;
//      goto exit1;
//  }
//  INFOR("Get PEM KEY Done.\n");
//   //in_fp = fopen(in_file, "r");
//   if ((ret = file_read(sign_file, sig_buf, &sign_len)) != 0)
//   {
//        ret = -9;
//        ERROR("sign file read faild %d", ret);
//        goto exit1;
//   }
//
//    if ((in_fd = open(in_file, O_RDONLY)) < 0)
//    {
//        ret = -6;
//        ERROR("Failed dst open file '%s': %s", in_file, ERRSTR);
//        goto exit1;
//    }
//
//    if (fstat(in_fd, &sta) < 0)
//    {
//        ret = -7;
//        ERROR("Failed dst get size of file '%s': %s", in_file, ERRSTR);
//        goto exit2;
//    }
//
//    if ((dat = mmap(NULL, sta.st_size, PROT_READ, MAP_PRIVATE, in_fd, 0)) == MAP_FAILED)
//    {
//        ret = -8;
//        ERROR("Failed dst map file '%s': %s", in_file, ERRSTR);
//        goto exit2;
//    }
//
//#if 0
//  EVP_MD_CTX_init(&md_ctx);
//
//  pkey = load_example_rsa_key();
//  if (pkey == NULL) {
//    goto out;
//  }
//
//  /* Test a simple AlgorithmIdentifier. */
//  if (!EVP_DigestSignInit(&md_ctx, &pkey_ctx, EVP_sha256(), NULL, pkey) |
//      !test_algorithm_roundtrip(&md_ctx, pkey)) {
//    fprintf(stderr, "RSA with SHA-256 failed\n");
//    goto out;
//  }
//
//  EVP_MD_CTX_cleanup(&md_ctx);
//#endif
//  EVP_MD_CTX_init(md_ctx);
//
//  /* Test RSA-PSS with custom parameters. */
//  if (!EVP_DigestVerifyInit(md_ctx, &pkey_ctx, EVP_sha256(), NULL, pkey) ||
//      !EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, RSA_PKCS1_PSS_PADDING) ||
//      !EVP_PKEY_CTX_set_rsa_mgf1_md(pkey_ctx, EVP_sha256())) {
//    ERROR("RSA-PSS failed\n");
//    ret = -4;
//    goto exit3;
//  }
//  EVP_DigestVerifyUpdate(md_ctx, dat, sta.st_size);
//  sign_len = sizeof(sig_buf);
//  ret = EVP_DigestVerifyFinal(md_ctx, sig_buf, sign_len);
//
//   if (ret > 0) {
//       //fsync(fileno(out_fp));
//       ret = 0;
//       INFOR("Ok");
//   }
//   else {
//        ret = -5;
//       ERROR("Failed.\n");
//   }
//
//exit3:
//  munmap(dat, sta.st_size);
//
//  if (!ret) {
//    //BIO_print_errors_fp(stderr);
//  }
//
//  //printf("--------------0-----------------\n");
//  EVP_MD_CTX_free(md_ctx);
//  //EVP_MD_CTX_cleanup(&md_ctx);
//  //printf("--------------1-----------------\n");
//  if (pkey) {
//    EVP_PKEY_free(pkey);
//  }
//  //printf("--------------2-----------------\n");
//  //if (pkey_ctx)
//    //EVP_PKEY_CTX_free(pkey_ctx);
//  //printf("--------------3-----------------\n");
//exit2:
//    close(in_fd);
//  //printf("--------------4-----------------\n");
//exit1:
//    BIO_free(bio);
//
//  //printf("--------------5-----------------\n");
//  return ret;
//}
//
//
