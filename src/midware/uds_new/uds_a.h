#ifndef __UDS_A_H__
#define __UDS_A_H__

#define UDS_MSG_C_OPEN      0x01
#define UDS_MSG_C_DIAG      0x02
#define UDS_MSG_C_SHUT      0x03
#define UDS_MSG_S_SETUP     0x04
#define UDS_MSG_S_DIAG      0x05

extern void uds_init(void);
extern void uds_poll(void);

#endif