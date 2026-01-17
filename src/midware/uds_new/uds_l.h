#ifndef __UDS_L_H__
#define __UDS_L_H__
#include <stdint.h>

#define UDS_L_CANFD_SUPPORT     1

extern uint32_t uds_l_get_time(void);
extern int uds_l_init(
    int to,
    int (*ldata_con)(void *arg, int ch, uint32_t id, int rs),
    int (*ldata_ind)(void *arg, int ch, uint32_t id, uint32_t dl, uint8_t *da, uint32_t tm),
    void *arg);
extern int uds_l_data_req(int ch, uint32_t id, uint32_t dl, uint8_t *da);
extern int uds_l_get_send_data(void);

#endif
