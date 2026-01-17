#ifndef BLE_MW_H_
#define BLE_MW_H_

#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>
#include "global.h"
extern int ble_print_flage;
extern void ble_uart_init(void);
void BT_UART_SEND(const char *buf, int len);
#define USB_RESPONSE_MAX_SIZE       64
#define USB_DATA_MAX_SIZE           64

extern uint32_t rx_cmd[256];
extern uint8_t rx_cmd_char[600];
extern uint8_t tcp_flag;
extern uint32_t uart_tick[10];

void sendbt_proc(void);


typedef struct {
    uint8_t report_id;
    uint8_t size;
    uint8_t data[USB_DATA_MAX_SIZE];
} hid_data_msg_t;

typedef struct {
    uint8_t report_id;
    uint8_t size;     
    uint8_t response[USB_RESPONSE_MAX_SIZE];
} hid_response_msg_t;

#define REPORT_TRANSFER_SIZE    (sizeof(hid_data_msg_t)/sizeof(uint8_t))
#define REPORT_RESPONSE_SIZE    (sizeof(hid_response_msg_t)/sizeof(uint8_t))
#define REPORT_COMMAND_SIZE     (sizeof(hid_command_msg_t)/sizeof(uint8_t))

// HID Class-Specific Requests values. See section 7.2 of the HID specifications
#define HID_GET_REPORT                0x01
#define HID_GET_IDLE                  0x02
#define HID_GET_PROTOCOL              0x03
#define HID_SET_REPORT                0x09
#define HID_SET_IDLE                  0x0A
#define HID_SET_PROTOCOL              0x0B

#define HID_REPORT_TYPE_INPUT         0x01
#define HID_REPORT_TYPE_OUTPUT        0x02
#define HID_REPORT_TYPE_FEATURE       0x03

#define HID_REPORTID_UPGRADE_DATA_TRANSFER (5)
#define HID_REPORTID_UPGRADE_RESPONSE      (6)
#define HID_REPORTID_COMMAND               (3)

/* Only connect and disconnect commands are supported. */
#define HID_CMD_CONNECTION_REQ   (0x02)
#define HID_CMD_DISCONNECT_REQ   (0x07)

#define SHORT_MSG_SIZE (sizeof(uint8_t) + sizeof(uint16_t))
#define INTR_LENGTH		sizeof(hid_response_msg_t)

typedef struct {
    uint8_t report_id;
    uint8_t size;        
    uint8_t command[2];
} hid_command_msg_t;

typedef struct {
    uint8_t status;
    uint16_t batteryLevel;
} UPGRADE_HOST_START_CFM_T;

#define UPGRADE_HOST_START_CFM_BYTE_SIZE 3

typedef struct {
    uint32_t numBytes;
    uint32_t startOffset;
} UPGRADE_HOST_DATA_BYTES_REQ_T;

#define UPGRADE_HOST_DATA_BYTES_REQ_BYTE_SIZE 8

typedef struct {
    uint8_t upgradeState;
    uint32_t inProgressId;
    uint8_t version;
} UPGRADE_HOST_SYNC_CFM_T;

typedef struct {
    uint32_t inProgressId;
} UPGRADE_HOST_SYNC_REQ_T;

typedef struct {
    uint16_t errorCode;
} UPGRADE_HOST_ERRORWARN_IND_T;

typedef struct {
    uint16_t backOffTime;
} UPGRADE_HOST_IS_CSR_VALID_DONE_CFM_T;

typedef struct {
    /*! Current Major version of the software on the device. */
    uint16_t upgrade_version_major;
    /*! Current Minor version of the software on the device. */
    uint16_t upgrade_version_minor;
    /*! Current PS Config version of the device. */
    uint16_t ps_config_version;
} UPGRADE_HOST_VERSION_CFM_T;

typedef enum {
    UPGRADE_HOSTACTION_REJECT = 1,
    UPGRADE_HOSTACTION_ACCEPT = 0,
    UPGRADE_HOSTACTION_NO = 1,
    UPGRADE_HOSTACTION_YES = 0
} UpgradeHostActionCode;

typedef enum upgrade_error 
{
	UPGRADE_SUCCESS = 0,
	UPGRADE_ERROR_IO = -1,
	UPGRADE_ERROR_INVALID_PARAM = -2,
	UPGRADE_ERROR_ACCESS = -3,
	UPGRADE_ERROR_NO_DEVICE = -4,
	UPGRADE_ERROR_NOT_FOUND = -5,
	UPGRADE_ERROR_BUSY = -6,
	UPGRADE_ERROR_TIMEOUT = -7,
	UPGRADE_ERROR_OVERFLOW = -8,
	UPGRADE_ERROR_PIPE = -9,
	UPGRADE_ERROR_INTERRUPTED = -10,
	UPGRADE_ERROR_NO_MEM = -11,
	UPGRADE_ERROR_NOT_SUPPORTED = -12,	
	UPGRADE_ERROR_TRANSFER_ERR = -13,
	UPGRADE_ERROR_DEVICE_ERROR_IND = -14,   //device upgrade error ind, host try again.
	UPGRADE_ERROR_OTHER = -99,
}upgrade_error_e;

#define UPGRADE_HOST_MSG_BASE 0x200

typedef enum {
    UPGRADE_HOST_START_REQ = 1 + UPGRADE_HOST_MSG_BASE,
    UPGRADE_HOST_START_CFM,
    UPGRADE_HOST_DATA_BYTES_REQ,
    UPGRADE_HOST_DATA,
    UPGRADE_HOST_SUSPEND_IND,
    UPGRADE_HOST_RESUME_IND,
    UPGRADE_HOST_ABORT_REQ,
    UPGRADE_HOST_ABORT_CFM,
    UPGRADE_HOST_PROGRESS_REQ,
    UPGRADE_HOST_PROGRESS_CFM,
    UPGRADE_HOST_TRANSFER_COMPLETE_IND,
    UPGRADE_HOST_TRANSFER_COMPLETE_RES,
    UPGRADE_HOST_IN_PROGRESS_IND,
    UPGRADE_HOST_IN_PROGRESS_RES,
    UPGRADE_HOST_COMMIT_REQ,
    UPGRADE_HOST_COMMIT_CFM,
    UPGRADE_HOST_ERRORWARN_IND, /* _RES below */
    UPGRADE_HOST_COMPLETE_IND,
    UPGRADE_HOST_SYNC_REQ,
    UPGRADE_HOST_SYNC_CFM,

    UPGRADE_HOST_START_DATA_REQ,
    UPGRADE_HOST_IS_CSR_VALID_DONE_REQ,
    UPGRADE_HOST_IS_CSR_VALID_DONE_CFM,
    UPGRADE_HOST_SYNC_AFTER_REBOOT_REQ,

    UPGRADE_HOST_VERSION_REQ,
    UPGRADE_HOST_VERSION_CFM,
    UPGRADE_HOST_VARIANT_REQ,
    UPGRADE_HOST_VARIANT_CFM,

    UPGRADE_HOST_ERASE_SQIF_REQ,
    UPGRADE_HOST_ERASE_SQIF_CFM,

    UPGRADE_HOST_ERRORWARN_RES
} UpgradeMsgHost;

typedef enum {
	UPGRADE_STATE_READY,
	UPGRADE_STATE_CONNECTD,
	UPGRADE_STATE_START_CFM,
	UPGRADE_STATE_DATA_BYTES_REQ,
	UPGRADE_STATE_ABORT_CFM,
	UPGRADE_STATE_TRANSFER_COMPLETE_IND,
	UPGRADE_STATE_IN_PROGRESS_IND,
	UPGRADE_STATE_COMMIT_REQ,
	UPGRADE_STATE_ERRORWARN_IND,
	UPGRADE_STATE_COMPLETE_IND,
	UPGRADE_STATE_SYNC_CFM,
	UPGRADE_STATE_IS_CSR_VALID_DONE_CFM,
	UPGRADE_STATE_VERSION_CFM,
	UPGRADE_STATE_VARIANT_CFM,
} UpgradeState;


typedef enum {
    /*! Resume from the beginning, includes download phase. */
    UPGRADE_RESUME_POINT_START,

    /*! Resume from the start of the validation phase, i.e. download is complete. */
    UPGRADE_RESUME_POINT_PRE_VALIDATE,

    /*! Resume after the validation phase, but before the device has rebooted
     *  to action the upgrade. */
    UPGRADE_RESUME_POINT_PRE_REBOOT,

    /*! Resume after the reboot */
    UPGRADE_RESUME_POINT_POST_REBOOT,

    /*! Resume at final stage of an upgrade, ready for host to commit */
    UPGRADE_RESUME_POINT_COMMIT, 

    /*! Final stage of an upgrade, partition erase still required */
    UPGRADE_RESUME_POINT_ERASE,

    /*! Resume in error handling, before reset unhandled error message have been sent */
    UPGRADE_RESUME_POINT_ERROR

} UpdateResumePoint;
typedef void (*callback)(int progress);
typedef enum
{
    BT_OK = 0,
    BT_CALLING,
    BT_ERROR
}BT_STATUS_t;


void BT_UART_SEND(const char *buf, int len);
void set_BT_name();
void BT_send_sms(uint8_t *cmd);
void BT_SCM_CALL(msg_heard SCM_STATUS);
void bt_connect_device(char* mac);
void ble_clean_recvPtr();
void smStart(void);
#endif /* BLE_MW_H_ */
