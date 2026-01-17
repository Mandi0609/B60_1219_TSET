#ifndef APP_STCM_SCMUP_H_
#define APP_STCM_SCMUP_H_

typedef enum {
	TT_UP_RST,
	TT_UP_INIT,
	TT_UP_UPDATE,
	TT_UP_READY,
	TT_UP_BAUD,
	TT_UP_INITCRC,
	TT_UP_LOADX,
	TT_UP_XMODEM_C,
	TT_UP_XMODEM_128,
	TT_UP_XMODEM,
	TT_UP_CHECK_STATUS,
	TT_UP_FAILED,
	TT_UP_OK,
	TT_UP_IDLE,
} SCM_UpgradeSt;

extern void scm_up(SCM_UpgradeSt upgrade_status, int* error_cnt);
void scmup_start(void);
void set_scmup_filesize(unsigned int filesize);
#endif /* APP_STCM_SCMUP_H_ */
