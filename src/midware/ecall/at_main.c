//#include "FreeRTOS.h"
//#include "at.h"
//#include "queue.h"
//#include "global.h"
//#include "task.h"
//#include "pdu_decode.h"
//
//#define EMPTY 1
//
//




//
////ecall测试1
//void test_ecall_from_tcam()
//{
//  
//  msg_heard ecall_test;
//  ecall_test.type=ECALL;
//  ecall_test.len=0;
//  xQueueSend(que_to_ECALL, &ecall_test, 1);
//  memset(&ecall_test,0,sizeof(msg_heard));
//  
//  
//  msg_heard ecall_TCAM;
//  ecall_TCAM.type=OK_MSDISRECV;
//  ecall_TCAM.len=0;
//  strcpy(ecall_TCAM.data,"HvBattLimnIndcn");
//  xQueueSend(que_dbc_to_ecall, &ecall_TCAM, 1);
//  memset(&ecall_TCAM,0,sizeof(msg_heard));
//  
//}
////ecall测试2
//void test_ecall_simple()
//{
//  
//  msg_heard ecall_test;
//  ecall_test.type=ECALL;
//  ecall_test.len=0;
//  xQueueSend(que_to_ECALL, &ecall_test, 1);
//  memset(&ecall_test,0,sizeof(msg_heard));
//  
//  
//  
//}

