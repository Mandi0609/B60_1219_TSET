#ifndef __UDS_SERVER_H__
#define __UDS_SERVER_H__
#include <FreeRTOS.h>
#include "uds_define.h"

extern uint8_t   g_u8CurrentSessionType;
extern uint8_t   g_u8SecurityAccess;
extern uint8_t   g_u8suppressPosRspMsgIndicationFlag ;
extern uint32_t  g_u32DiagID;

extern uint8_t   g_u8reqmode;


typedef int (*uds_server_func)(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);

extern int uds_negative_response(uint8_t *res, int rlen, uint8_t srv_id, uint8_t nrc);
//extern int uds_data_request(UDS_TL_ID msg_id, uint8_t *pdu_data, uint16_t pdu_dlc);


int UDS_SRV_ClearDTC(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int UDS_SRV_ControlDTCSetting(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int UDS_SRV_DiagSessionCtrl(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);

//void UDS_SRV_RequestDownload(UDS_T *tUDS, uint8_t *p_u8PDU_Data, uint16_t u16PDU_DLC);
int UDS_SRV_RoutineControl(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int UDS_SRV_SecrityAcess(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int UDS_SRV_TesterPresent(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int UDS_SRV_ReadDTC(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);

//void UDS_SRV_TransferData(UDS_T *tUDS, uint8_t *p_u8PDU_Data, uint16_t u16PDU_DLC);
int UDS_SRV_EcuReset(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);

int UDS_SRV_RequestTransferExit(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int UDS_SRV_ReadDataByID(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int UDS_SRV_CommunicationControl(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int UDS_SRV_WriteDataByID(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
extern uint32_t UDS_GetCANTxStatus(void);

int uds_server_proc(uint8_t req_mode, uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);	
double uds_ecu_get_VehicleSpeed(void);
int UDS_SRV_RequestDownload(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);
int UDS_SRV_TransferData(uint8_t *pdu_data, int pdu_dlc, uint8_t *res, int res_len);

#endif
