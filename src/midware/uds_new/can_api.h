/****************************************************************
 file:         can_api.h
 description:  the header file of can definition
 date:         2024/04/15
 author        kcy
 ****************************************************************/

#ifndef __CAN_API_H__
#define __CAN_API_H__

//#include <sys/_stdint.h>
#include <FreeRTOS.h>

#define CAN_SPI_SEND_LEN(x) (sizeof(CAN_MSG) - 64 + x)

/***** API for the application layer *****/
/* Type definition to hold a CAN message */
//#pragma pack(1)
typedef struct
{
    uint32_t  MsgID;       /* CAN Message ID (11-bit or 29-bit) */
    uint32_t  dlc;         /* data length */
    uint32_t  type;        /* can message or can Tag */
    uint32_t  format;
    uint32_t  canFD;       /* canFD flag */
    uint32_t  miscUptime;
    uint8_t   Data[64];
} CAN_MSG;
//#pragma pack(0)

//#pragma pack(1)
//typedef struct
//{
//    unsigned int  uptime;
//    unsigned int  miscUptime;
//    unsigned int  MsgID;       /* CAN Message ID (11-bit or 29-bit) */
//    unsigned int  type      : 8;   /* can message or can Tag */
//    unsigned int  dlc       : 7;   /* data length */
//    unsigned int  brs       : 1;   /* bit rate switch */
//    unsigned int  esi       : 1;   /* error state indicator */
//    unsigned int  canFD     : 1;   /* canFD flag */
//    unsigned int  isRTR     : 1;   /* RTR flag */
//    unsigned int  isEID     : 1;   /* EID flag */
//    unsigned int  port      : 3;   /* can port */
//    unsigned int  invalid   : 1;   /* mcu time invalid */ 
//    unsigned int  res       : 8;
//    unsigned int  DataA;       /* CAN Message Data Bytes 0-3 */
//    unsigned int  DataB;       /* CAN Message Data Bytes 4-7 */
//    unsigned char Data[64-4-4];
//} CAN_MSG_BUF;
//#pragma pack(0)
//
///* Type definition to send a CAN message */
//typedef struct
//{
//    unsigned int : 13;
//    unsigned int PAD : 8;
//    unsigned int DLC : 7;
//    unsigned int BRS : 1;
//    unsigned int canFD:1;
//    unsigned int isRTR : 1;
//    unsigned int isEID : 1;
//    unsigned int MsgID;     /* CAN Message ID (11-bit or 29-bit) */
//    unsigned char Data[64]; /* CAN Message Data Bytes 0-63 */
//} CAN_SEND_MSG;
//
//typedef struct
//{
//    unsigned char rtype; /* see also CAN_REPORT_TYPE */
//    unsigned char port; /* CAN PORT */
//    unsigned int val; /* the unit of interval is ms, the minimum precision is 50ms */
//    unsigned int times; /* send times, 0: send until the stop */
//    CAN_SEND_MSG msg;
//}CAN_REPORT_CFG;
//
//
///***** definition for the middle layer of flexcan and spican *****/
//#define NATIVE_CAN_MAX                  3
//#define EXTENDED_CAN_MAX                2
//
//enum
//{
//    CAN_PORT0 = 0U,  // flexcan 0
//    CAN_PORT1,       // flexcan 1
//    CAN_PORT2,       // flexcan 2
//    CAN_PORT3,       // spi can 0
//    CAN_PORT4,       // spi can 1
//    CAN_PORT_MAX,
//};
//
//typedef enum
//{
//    RX_CAN_STD = 0,         /* ������????����?����?? */
//    RX_CAN_EXT = 1,         /* ��??1???����?����?? */
//    TX_CAN_UDS = 2,            
//    TX_CAN_NM = 3,
//    TX_CAN_GENERAL1 = 4,
//    TX_CAN_GENERAL2 = 5,
//    TX_CAN_BUFF_MAX = 6,    
//} FXCAN_BUFF_TYPE;
//
//typedef enum
//{
//    SPI_CAN_GENERAL0,       //spi can mailbox 0
//    SPI_CAN_GENERAL1,       //spi can mailbox 1
//    SPI_CAN_GENERAL2,       //spi can mailbox 2
//    SPI_CAN_BUFF_MAX,
//} SPICAN_BUFF_TYPE;
//
//typedef struct
//{
//    unsigned char type;
//    unsigned char port;
//    unsigned short cycles;
//    unsigned int per_time;
//    unsigned int cur_val;
//    CAN_SEND_MSG mes;
//} MES_PARAM_STR;
//
//void can_device_init(void);
//void can_deinit(uint8_t canport);
//void can_deinit_all(void);
//
//uint8_t can_send(uint8_t canport, uint8_t can_mail, CAN_SEND_MSG *canMsg);
//void can_mes_set(CAN_SEND_MSG *canMsg, uint8_t port, uint32_t cycles, uint32_t period);
//void can_mes_stop(CAN_SEND_MSG *canMsg, uint8_t port);

#endif
