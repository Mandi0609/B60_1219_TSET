#include <stdint.h>
#include <stdarg.h>
#include <stddef.h>
//#include <mid/kernel/kernel.h>
//#include <mid/kernel/task.h>
#include "uds_e.h"
#include "uds_s.h"
#include <string.h>
#include <stdlib.h>
#include "global.h"
#include "queue.h"
#include "../app/update/uds_define.h"

/*
Idle state */
#define S_STAT_IDLE         (0)
/*
Waitting for coming request as a server */
#define S_STAT_WAIT_COM     (S_MODE_SERVER + 0)
/*
Receiving coming request as a server */
#define S_STAT_RECV_REQ     (S_MODE_SERVER + 1)
/*
Waitting for doing service from application */
#define S_STAT_WAIT_SVC     (S_MODE_SERVER + 2)
/*
Transmitting response to requester as a server */
#define S_STAT_SEND_RES     (S_MODE_SERVER + 3)
/*
Waitting for request calling from application */
#define S_STAT_WAIT_REQ     (S_MODE_CLIENT + 0)
/*
Transmitting request to target as a client */
#define S_STAT_SEND_REQ     (S_MODE_CLIENT + 1)
/*
Waitting for responses from target as a client */
#define S_STAT_WAIT_RES     (S_MODE_CLIENT + 2)
/*
Waitting for responses from target as a client */
#define S_STAT_SEND_FUN_REQ     (S_MODE_CLIENT + 3)

// /*kcy add 20240424*/
// int recv_uds_len = 0;

//extern void Init_UDS_CanCommunictaionCtr(void);

extern xQueueHandle uds_que_data;

static int uds_s_match_tar_pa(uds_s_t *uds_s, uint32_t pa)
{
    int i;

    if (uds_s->tar_nr <= 0)
    {
        return -1;
    }

    for (i = 0; i < uds_s->tar_nr && pa != uds_s->tar_pa[i]; i++)
    {
        ;
    }

    return i == uds_s->tar_nr? -1 : i;
}

static int uds_s_match_tar_ra(uds_s_t *uds_s, uint32_t ra)
{
    int i;

    if (uds_s->tar_nr <= 0)
    {
        return -1;
    }

    for (i = 0; i < uds_s->tar_nr && ra != uds_s->tar_ra[i]; i++)
    {
        ;
    }

    return i == uds_s->tar_nr ? -1 : i;

}


static void* uds_s_make_buff(uds_s_t *uds_s, uint32_t size)
{
    uint8_t *buff = NULL;

    if (size <= UDS_S_MAX_BUFSIZ - uds_s->bpos)
    {
        buff = uds_s->buff + uds_s->bpos;
        uds_s->bpos += size;
    }

    return buff;
}

static void uds_s_free_buff(uds_s_t *uds_s, void *buff)
{
	//UNUSED(uds_s);
	//UNUSED(buff);
}

static void uds_s_init_buff(uds_s_t *uds_s)
{
    uds_s->bpos = 0;
}

void uds_s_ndata_con(uds_s_t *uds_s, int res, uint32_t ta)
{
	//UNUSED(ta);
    switch (uds_s->state)
    {
        case S_STAT_SEND_RES:
            uds_s->state = S_STAT_WAIT_COM;
            uds_s->tmr_s = uds_l_get_time();
            break;

        case S_STAT_SEND_REQ:
            if (res == N_OK)
            {
                /*
                Maybe current request try to enter non-default session */
                if (uds_s->cur_ses == 0)
                {
                    uds_s->tmr_s = uds_l_get_time();
                }

                uds_s->cur_ses = uds_s->nxt_ses;
                /*
                Restart the P2_client timer and wait for response */
				uds_s_init_buff(uds_s);
                uds_s->state = S_STAT_WAIT_RES;
                uds_s->tmr_p = uds_l_get_time();
                /*
                Only the cur_diag if fun,tmr_p3 is ok */
                if (uds_s->cur_diag == 1)
                {
                    uds_s->tmr_p3 = uds_l_get_time();
                }
            }
            else
            {
                //uds_s->req_ack(res, -1, NULL, 0);
                uds_s->state = S_STAT_WAIT_REQ;
            }
            break;

        default:
            /*
            Only the TestPresent request could be, restart the S3 timer */
            if (res == N_OK)
            {
                uds_s->tmr_s = uds_l_get_time();
            }
    }
}


void* uds_s_ndata_FF_ind(uds_s_t *uds_s, uint32_t ra, unsigned int len)
{
    uint32_t mask;
    uint8_t *buff = NULL;

    switch (uds_s->state)
    {
        /*
        Waitting communication as server */
        case S_STAT_WAIT_COM:
            if (len <= sizeof(uds_s->buff))
            {
                uds_s->state = S_STAT_RECV_REQ;
                buff = uds_s->buff;
            }
            break;
        /*
        Waitting response as client */
        case S_STAT_WAIT_RES:
            mask = 1 << (uds_s_match_tar_ra(uds_s, ra));

            if ((uds_s->tar_done & mask) && (uds_s->tar_icom & mask) &&
                (buff = uds_s_make_buff(uds_s, len)) != NULL)
            {
                uds_s->tar_pend &= ~mask;
                uds_s->tar_icom &= ~mask;
                uds_s->tmr_p = uds_l_get_time();
            }


    }

    return buff;
}

#define MYUDSTEST  0
void uds_s_ndata_ind(uds_s_t *uds_s,  int res, uint32_t ra, uint8_t *dat, int len)
{
    if(N_WRONG_SN == res){
        Debug_Printf(PRINT_LEVEL_LOG,"111\r\n");
        return;
    }
    
    int idx;
    uint32_t mask;
	uint8_t temp_ses = 0;
	uint8_t temp[6];
	int temp_data = 0;

    switch (uds_s->state)
    {
        case S_STAT_WAIT_COM:
        case S_STAT_RECV_REQ:
            if (res != N_OK)
            {
                uds_s->state = S_STAT_WAIT_COM;
                uds_s->tmr_s = uds_l_get_time();
                break;
            }

            switch (dat[0])
            {
                /*
                Intercept DSC request message */
                case 0x10:
#if MYUDSTEST
                    if(len != 2)
                    {
                            temp[0] = 0x7F;		/* negative response */
                            temp[1] = dat[0];	/* sid */
                            temp[2] = 0x13; 	/* 0x13 NRC_IncorrectMessageLengthOrInvailFormat */
                            if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, temp, 3) == 0)
                            {
                                    uds_s->state = S_STAT_SEND_RES;
                                    return;
                            }
                    }
#endif

                    temp_ses = (dat[1] & 0x7F) - 1;
#if MYUDSTEST
                    if((temp_ses != 0) && (temp_ses != 1) && (temp_ses != 2))
                    {
                        temp[0] = 0x7F;     /* negative response */
                        temp[1] = dat[0];   /* sid */
                        temp[2] = 0x12;     /* 0x12 NRC_SubFuncationNotSupported */

                        if(uds_s->req_mode == 0)
                            {
                                    if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, temp, 3) == 0)
                                    {
                                            uds_s->state = S_STAT_SEND_RES;
                                            return;
                                    }
                            }
                        else
                        {
                            return;
                        }
                    }

                    /*
                    session swith conditon?~{(:~}?default cannot switch to program direct,
                    extend cannot switch to extene direct */
                    if(((uds_s->cur_ses == 0) && ( temp_ses == 1)) \
                            || ((uds_s->cur_ses == 1) && ( temp_ses == 2)))
                    {
                            temp[0] = 0x7F;		/* negative response */
                            temp[1] = dat[0];	/* sid */
                            temp[2] = 0x22; 	/* 0x22 NRC_ConditionsNotCorrect */

                            if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, temp, 3) == 0)
                            {
                                    uds_s->state = S_STAT_SEND_RES;
                                    return;
                            }
                    }
#endif

                    uds_s->cur_ses = temp_ses;

                    /*
                    uds session ctr req send mpu, not need mpu respone,because the response exist here */
                    //dat[1] = uds_s->cur_ses + 1;
#if MYUDSTEST
                    uds_s->req_ind(dat, 2);
#endif

                    /*
                    positive response sessiton ctr positive response with tm param */
                    temp[0] = dat[0] | 0x40;
                    temp[1] = dat[1];

                    temp_data = uds_s->tmo_p2/10;    	/* unit ms */
                    temp[2] = (uint8_t)(temp_data >> 8);
                    temp[3] = (uint8_t)(temp_data);

                    temp_data = uds_s->tmo_p2e/10/10;	/* unit 10ms */
                    temp[4] = (uint8_t)(temp_data >> 8);
                    temp[5] = (uint8_t)(temp_data);

                    if ((dat[1] & 0x80) == 0)
                    {
#if MYUDSTEST
                        if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, temp, 6) == 0)
                        {
                        	uds_s->state = S_STAT_SEND_RES;
                        }
#endif
                    }
                    else
                    {
                        uds_s->state = S_STAT_WAIT_COM;
                        uds_s->tmr_s = uds_l_get_time();
                    }
					break;

                case 0x3e:
#if 1
                    if(len != 2)
                    {
                            temp[0] = 0x7F;		/* negative response */
                            temp[1] = dat[0];	/* sid */
                            temp[2] = 0x13; 	/* 0x13 NRC_IncorrectMessageLengthOrInvailFormat */

                            if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, temp, 3) == 0)
                            {
                                    uds_s->state = S_STAT_SEND_RES;
                                    return ;
                            }
                    }

                    if((dat[1]&0x7F) != 0)
                    {
                            temp[0] = 0x7F;		/* negative response */
                            temp[1] = dat[0];	/* sid */
                            temp[2] = 0x12; 	/* 0x12 NRC_SubFuncationNotSupported */

                            if(ra == UDS_CAN_ID_PHY)//ÎïÀíÑ°Ö·
                            {
                                    if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, temp, 3) == 0)
                                    {
                                            uds_s->state = S_STAT_SEND_RES;
                                            return ;
                                    }
                            }
                            else
                            {
                                    return;
                            }
                    }
#endif

                    /*
                    positive response */                  
                    if ((dat[1] & 0x80) == 0)
                    {
#if 1
                        dat[0] |= 0x40;
                        if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, dat, len) == 0)
                    	{
                        	uds_s->state = S_STAT_SEND_RES;
                    	}
                        return ;
#endif
                    }
                    else
                    {
                        uds_s->state = S_STAT_WAIT_COM;
                        uds_s->tmr_s = uds_l_get_time();
                        return ;
                    }
                    break;
                /*
                The other request message */
                default:
                    uds_s->state = S_STAT_WAIT_SVC;
                    uds_s->tmr_p = uds_l_get_time();
                    uds_s->own_pend = 0;
                    uds_s->req_sid  = dat[0];
                    uds_s->req_mode = ra == uds_s->bus_fa;
                    //uds_s->req_ind(dat, len);

            }
            break;

        case S_STAT_WAIT_RES:
            mask = 1 << (idx = uds_s_match_tar_ra(uds_s, ra));
            /*
            Current reception was done before */
            if ((uds_s->tar_done & mask) == 0)
            {
                break;
            }

            switch (res)
            {
                /*
                Unexpected PDU is got, abandon current reception */
                case N_UNEXP_PDU:
                    uds_s->tar_icom |= mask;
                    //no break
                case N_CHN_RESET:
                    uds_s_free_buff(uds_s, dat);
                    break;

                case N_OK:
                    /*
                    NCR78: make current reception to be pending */
                    if (dat[0] == 0x7f && dat[2] == 0x78)
                    {
                        uds_s->tar_pend |= mask;
                        uds_s->tmr_p = uds_l_get_time();
                        break;
                    }

                    /*
                    Other SF response: same as a FF coming in */
#if UDS_L_CANFD_SUPPORT
                    if (len <= 62)
#else
                    if (len <= 7)
#endif
                    {
                        uds_s->tar_pend &= ~mask;
                        uds_s->tar_icom &= ~mask;
                        uds_s->tmr_p = uds_l_get_time();
                    }
                /*
                Either a response or a error is got, make current reception to be
                done */
                    //no break
                default:
                    /*
                    Last one response, stop all reception */
                    if ((uds_s->tar_done &= ~mask) == 0)
                    {    
                        uds_s->state = S_STAT_WAIT_REQ;
                    }
                    else
                    {
                        res |= SRES_PARTIAL;
                    }

                    //uds_s->req_ack(res, uds_s->tar_ra[idx], dat, len);
            }
    }

    if (dat[0] == 0x3e && (dat[1] & 0x80))//²¹¶¡
    {
        return;
    }

    uds_pack_t *pack = (uds_pack_t *)pvPortMalloc(sizeof(uds_pack_t));
    if (!pack) {
        Debug_Printf(PRINT_LEVEL_LOG, "mem alloc failed for uds_pack_t\r\n");
        return;
    }

    pack->docan_data = (uint8_t *)pvPortMalloc(len);
    if (!pack->docan_data) {
        Debug_Printf(PRINT_LEVEL_LOG, "mem alloc failed for docan_data(%d)\r\n",len);
        vPortFree(pack);
        return;
    }

    pack->uds_recv_len = len;
    pack->docan_msgId = ra;
    memcpy(pack->docan_data, dat, len);

    if (xQueueSend(uds_que_data, &pack, 1)) {
        // Successfully sent to queue, memory will be freed by receiver
    } else {
        Debug_Printf(PRINT_LEVEL_LOG, "Failed to send to queue\r\n");
        vPortFree(pack->docan_data);
        vPortFree(pack);
    }
    
#if 0
    int idx;
    uint32_t mask;
	uint8_t temp_ses = 0;
	uint8_t temp[6];
	int temp_data = 0;

    switch (uds_s->state)
    {
        case S_STAT_WAIT_COM:
        case S_STAT_RECV_REQ:
            if (res != N_OK)
            {
                uds_s->state = S_STAT_WAIT_COM;
                uds_s->tmr_s = uds_l_get_time();
                break;
            }
#if 1
            switch (dat[0])
            {
#if 0
                /*
                Intercept DSC request message */
                case 0x10:
                    if(len != 2)
                    {
                            temp[0] = 0x7F;		/* negative response */
                            temp[1] = dat[0];	/* sid */
                            temp[2] = 0x13; 	/* 0x13 NRC_IncorrectMessageLengthOrInvailFormat */
                            if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, temp, 3) == 0)
                            {
                                    uds_s->state = S_STAT_SEND_RES;
                                    return;
                            }
                    }

                    temp_ses = (dat[1] & 0x7F) - 1;
                    if((temp_ses != 0) && (temp_ses != 1) && (temp_ses != 2))
                    {
                        temp[0] = 0x7F;     /* negative response */
                        temp[1] = dat[0];   /* sid */
                        temp[2] = 0x12;     /* 0x12 NRC_SubFuncationNotSupported */

                        if(uds_s->req_mode == 0)
                            {
                                    if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, temp, 3) == 0)
                                    {
                                            uds_s->state = S_STAT_SEND_RES;
                                            return;
                                    }
                            }
                        else
                        {
                            return;
                        }
                    }

                    /*
                    session swith conditon?~{(:~}?default cannot switch to program direct,
                    extend cannot switch to extene direct */
                    if(((uds_s->cur_ses == 0) && ( temp_ses == 1)) \
                            || ((uds_s->cur_ses == 1) && ( temp_ses == 2)))
                    {
                            temp[0] = 0x7F;		/* negative response */
                            temp[1] = dat[0];	/* sid */
                            temp[2] = 0x22; 	/* 0x22 NRC_ConditionsNotCorrect */

                            if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, temp, 3) == 0)
                            {
                                    uds_s->state = S_STAT_SEND_RES;
                                    return;
                            }
                    }

                    uds_s->cur_ses = temp_ses;

                    /*
                    uds session ctr req send mpu, not need mpu respone,because the response exist here */
                    //dat[1] = uds_s->cur_ses + 1;
                    //uds_s->req_ind(dat, 2);

                    /*
                    positive response sessiton ctr positive response with tm param */
                    temp[0] = dat[0] | 0x40;
                    temp[1] = dat[1];

                    temp_data = uds_s->tmo_p2/10;    	/* unit ms */
                    temp[2] = (uint8_t)(temp_data >> 8);
                    temp[3] = (uint8_t)(temp_data);

                    temp_data = uds_s->tmo_p2e/10/10;	/* unit 10ms */
                    temp[4] = (uint8_t)(temp_data >> 8);
                    temp[5] = (uint8_t)(temp_data);

                    if ((dat[1] & 0x80) == 0)
                    {
                        if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, temp, 6) == 0)
                        {
                        	uds_s->state = S_STAT_SEND_RES;
                        }
                    }
                    else
                    {
                        uds_s->state = S_STAT_WAIT_COM;
                        uds_s->tmr_s = uds_l_get_time();
                    }
					break;

                case 0x3e:
					if(len != 2)
					{
						temp[0] = 0x7F;		/* negative response */
						temp[1] = dat[0];	/* sid */
						temp[2] = 0x13; 	/* 0x13 NRC_IncorrectMessageLengthOrInvailFormat */

						if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, temp, 3) == 0)
						{
							uds_s->state = S_STAT_SEND_RES;
							return ;
						}
					}

					if((dat[1]&0x7F) != 0)
					{
						temp[0] = 0x7F;		/* negative response */
						temp[1] = dat[0];	/* sid */
						temp[2] = 0x12; 	/* 0x12 NRC_SubFuncationNotSupported */

						if(uds_s->req_mode == 0)
						{
							if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, temp, 3) == 0)
							{
								uds_s->state = S_STAT_SEND_RES;
								return ;
							}
						}
						else
						{
							return;
						}
					}

					/*
					positive response */
                    dat[0] |= 0x40;
                    if ((dat[1] & 0x80) == 0)
                    {
                        if(uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, dat, len) == 0)
                    	{
                        	uds_s->state = S_STAT_SEND_RES;
                    	}
                    }
                    else
                    {
                        uds_s->state = S_STAT_WAIT_COM;
                        uds_s->tmr_s = uds_l_get_time();
                    }
                    break;
#endif
                /*
                The other request message */
                default:
                    uds_s->state = S_STAT_WAIT_SVC;
                    uds_s->tmr_p = uds_l_get_time();
                    uds_s->own_pend = 0;
                    uds_s->req_sid  = dat[0];
                    uds_s->req_mode = ra == uds_s->bus_fa;
                    //uds_s->req_ind(dat, len);

            }
#endif
            break;

        case S_STAT_WAIT_RES:
            mask = 1 << (idx = uds_s_match_tar_ra(uds_s, ra));
            /*
            Current reception was done before */
            if ((uds_s->tar_done & mask) == 0)
            {
                break;
            }

            switch (res)
            {
                /*
                Unexpected PDU is got, abandon current reception */
                case N_UNEXP_PDU:
                    uds_s->tar_icom |= mask;
                    //no break
                case N_CHN_RESET:
                    uds_s_free_buff(uds_s, dat);
                    break;

                case N_OK:
                    /*
                    NCR78: make current reception to be pending */
                    if (dat[0] == 0x7f && dat[2] == 0x78)
                    {
                        uds_s->tar_pend |= mask;
                        uds_s->tmr_p = uds_l_get_time();
                        break;
                    }

                    /*
                    Other SF response: same as a FF coming in */
#if UDS_L_CANFD_SUPPORT
                    if (len <= 62)
#else
                    if (len <= 7)
#endif
                    {
                        uds_s->tar_pend &= ~mask;
                        uds_s->tar_icom &= ~mask;
                        uds_s->tmr_p = uds_l_get_time();
                    }
                /*
                Either a response or a error is got, make current reception to be
                done */
                    //no break
                default:
                    /*
                    Last one response, stop all reception */
                    if ((uds_s->tar_done &= ~mask) == 0)
                    {    
                        uds_s->state = S_STAT_WAIT_REQ;
                    }
                    else
                    {
                        res |= SRES_PARTIAL;
                    }

                    //uds_s->req_ack(res, uds_s->tar_ra[idx], dat, len);
            }
    }
#endif
}

void uds_s_npdu_ind(uds_s_t *uds_s)
{
    //uds_s->pdu_ind();
}

int uds_s_respond(uds_s_t *uds_s, uint8_t *dat, int len)
{
    int res;

//    if (uds_s->state != S_STAT_WAIT_SVC)
//    {
//        return S_BUSY;
//    }

    if (dat == NULL || len <= 0)
    {
        uds_s->state = S_STAT_WAIT_COM;
        uds_s->tmr_s = uds_l_get_time();
        return S_OK;

    }

//    if (dat[0] != (uds_s->req_sid | 0x40) && !(dat[0] == 0x7f && dat[1] == uds_s->req_sid))
//    {
//        return S_INVAL_SID;
//    }
//
//    if (uds_s->req_mode && dat[0] == 0x7f && (dat[2] == 0x11 || dat[2] == 0x12 || dat[2] == 0x31))
//    {
//        uds_s->state = S_STAT_WAIT_COM;
//        uds_s->tmr_s = uds_l_get_time();
//        return S_OK;
//    }

    if ((res = uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, dat, len)) != 0)
    {
        return res;
    }

    uds_s->state = S_STAT_SEND_RES;
    return S_OK;
}

int uds_s_request(uds_s_t *uds_s, uint32_t ta, uint8_t *dat, int len)
{
    int res;

    uint32_t tm;
    tm = uds_l_get_time();

    if (uds_s->state != S_STAT_WAIT_REQ)
    {
        //printk(PRINTK_LEVEL_ERROR, "uds_s->state:%d", uds_s->state);
        return S_BUSY;
    }

    if (len > UDS_S_MAX_BUFSIZ)
    {
        return S_DATA_OVFL;
    }

    if (ta == uds_s->bus_fa)
    {
        uds_s->tar_icom = uds_s->tar_done = (1 << uds_s->tar_nr) - 1;
    }
    else if ((res = uds_s_match_tar_pa(uds_s, ta)) >= 0)
    {
        uds_s->tar_icom = uds_s->tar_done = 1 << res;
    }
    else
    {
        return S_INVAL_ADDR;
    }

    uds_s_init_buff(uds_s);
    memcpy(uds_s->buff, dat, len);

    if(ta == uds_s->bus_fa)
    {
        uds_s->cur_diag = 1;
        if(tm - uds_s->tmr_p3 >= uds_s->tmo_p3)
        {
            if ((res = uds_n_data_req(&uds_s->uds_n, ta, uds_s->buff, len)) != 0)
            {
                return res;
            }

            if (dat[0] == 0x10)
            {
                uds_s->nxt_ses = (dat[1] & 0x7f)-1;
            }
            uds_s->tar_pend = 0;
        }
        else
        {
            uds_s->req_pend = 1;
            uds_s->len = len;
            uds_s->state    = S_STAT_SEND_FUN_REQ;
            return S_OK;
        }
    }
    else
    {
        uds_s->cur_diag = 0;
        if ((res = uds_n_data_req(&uds_s->uds_n, ta, uds_s->buff, len)) != 0)
        {
            return res;
        }

        if (dat[0] == 0x10)
        {
            uds_s->nxt_ses = (dat[1] & 0x7f)-1;
        }

        uds_s->tar_pend = 0;

    }

    uds_s->state    = S_STAT_SEND_REQ;
    return S_OK;
}

static uint32_t uds78cnt;
static int uds_78_abnormal_recovery(uds_s_t *uds_s)
{
    uint8_t dat[] = {0x7F, uds_s->req_sid, 0x22};
    if (S_STAT_WAIT_SVC == uds_s->state)
    {
        if (uds78cnt >= 15)
        {
            Debug_Printf(PRINT_LEVEL_LOG, "78 Abnormal Recovery %d", uds78cnt);
            uds78cnt = 0;
            uds_s_respond(uds_s, dat, 3);
            return -1;
        }
    }
    else
    {
        uds78cnt = 0;
    }
    return 0;
}

extern bool DiagFlag;
void uds_s_poll(uds_s_t *uds_s)
{
    uint32_t to;

    uds_n_poll(&uds_s->uds_n);
    if (uds_78_abnormal_recovery(uds_s) != 0)
    {
        return;
    }

    switch (uds_s->state)
    {
        case S_STAT_WAIT_SVC:
            /*
            Check for P2_server/P2*_server timing out */
            to = uds_s->own_pend ? uds_s->tmo_p2e : uds_s->tmo_p2;

            if (uds_l_get_time() - uds_s->tmr_p >= to)
            {
                // uds_recv_is_ok = false;
                Debug_Printf(PRINT_LEVEL_LOG,"P2_server timeout\r\n");
                uint8_t tmp[3] = {0x7f, uds_s->req_sid, 0x78};
                if (uds_n_data_req(&uds_s->uds_n, uds_s->own_ra, tmp, 3) == 0)
                {
                    uds_s->own_pend = 1;
                    uds78cnt++;
                    uds_s->tmr_p = uds_l_get_time();
                }
            }
            break;

        case S_STAT_WAIT_COM:

        	//Debug_Printf(PRINT_LEVEL_LOG,"uds_s->cur_ses = %d, uds_l_get_time() [%d] - uds_s->tmr_s [%d]\r\n",
        	//		uds_s->cur_ses, uds_l_get_time(), uds_s->tmr_s);
            if (uds_s->cur_ses && uds_l_get_time() - uds_s->tmr_s >= uds_s->tmo_s3)
            {
                uds_s->cur_ses = 0;

                /*
                server s3 timeout, send session ctr to MPU, not need respose,becaus MCU response sid 0x3E */
                uint8_t temp[2];

                temp[0] = 0x10;
                temp[1] = uds_s->cur_ses + 1;
                uds_s->req_ind(temp, 2);

                // uds_recv_is_ok = false;
//                DiagFlag = false;  //nm~{W(SC~}

                extern void udsSet_Seesion_Default(void);
                udsSet_Seesion_Default();
                Debug_Printf(PRINT_LEVEL_LOG,"server s3 timeout\r\n");
            }
            break;
    }
}

void uds_s_init(uds_s_t *uds_s)
{
    uds_s->state   = S_STAT_IDLE;
    uds_s->req_pend    = 0;
    uds_n_init(&uds_s->uds_n, uds_s);
}

void uds_s_shut(uds_s_t *uds_s)
{
    uds_n_shut(&uds_s->uds_n);
    uds_s->state  = S_STAT_IDLE;
}

/*
The variable arguments of this function depend on the [mode] type.
[mode] = S_MODE_SERVER:
    void (*req_ind)(uint8_t*, int)  : request indication call back
    uint32_t pai    : own physical address
    uint32_t rai    : own response address

[mode] = S_MODE_CLIENT:
    void (*req_ack)(int, uint32_t, uint8_t*, int)  : request acknowlegement call back
    uint32_t pai[]  : target physical address list
    uint32_t rai[]  : target response address list
    int      cnt    : target number */


int uds_s_setup(uds_s_t *uds_s,
    int ch, int bs, int cr,
    int to_p2, int to_p2e, int to_s3,
    uint32_t fai,
    int st_min, int st_bs, int st_pad,int st_canmod,
    int mode, ...)
{
    va_list va;
    nflt_t  flt[UDS_N_MAX_CHN];

    uds_s_shut(uds_s);

    uds_s->bus_fa  = fai;
    uds_s->cur_ses = 0;
    uds_s->tmo_p2  = to_p2;
    uds_s->tmo_p2e = to_p2e;
    uds_s->tmo_s3  = to_s3;
    uds_s->tmo_p3 = P3_TIMEROUT;
    if (mode == S_MODE_SERVER)
    {
        va_start(va, mode);
	uds_s->req_ind = (void(*)(uint8_t *, int))va_arg(va, void*);
	uds_s->own_pa  = va_arg(va, uint32_t);
        uds_s->own_ra  = va_arg(va, uint32_t);
        va_end(va);

//        if (uds_s->req_ind == NULL)
//        {
//            return S_INVAL_PTR;
//        }

        flt[0].ra = uds_s->bus_fa;
        flt[0].ta = -1;
        flt[1].ra = uds_s->own_pa;
        flt[1].ta = uds_s->own_ra;

        uds_s->state = S_STAT_WAIT_COM;
        uds_n_open(&uds_s->uds_n, ch, bs, cr, flt, 2,st_min,st_bs,st_pad,st_canmod);

        return S_OK;
    }
    else if (mode == S_MODE_CLIENT)
    {
        int i, cnt;
        uint32_t *pai, *rai;

        va_start(va, mode);
        //uds_s->req_ack = va_arg(va, void*);
        pai = va_arg(va, void*);
        rai = va_arg(va, void*);
        cnt = va_arg(va, int);
		va_end(va);

//        if (pai == NULL || rai == NULL || uds_s->req_ack == NULL)
//        {
//            return S_INVAL_PTR;
//        }

        if (cnt < 0 || cnt > UDS_S_MAX_TARGET)
        {
            return S_TAR_OVFL;
        }

        flt[0].ra = -1;
        flt[0].ta = uds_s->bus_fa;

        for (i = 0; i < cnt; i++)
        {
            uds_s->tar_pa[i] = flt[i + 1].ta = pai[i];
            uds_s->tar_ra[i] = flt[i + 1].ra = rai[i];
        }

        uds_s->nxt_ses = 0;
        uds_s->tar_nr  = cnt;
        uds_s->state   = S_STAT_WAIT_REQ;
        uds_n_open(&uds_s->uds_n, ch, bs, cr, flt, cnt + 1,st_min,st_bs,st_pad,st_canmod);
        return S_OK;
    }

    return S_INVAL_MODE;
}


