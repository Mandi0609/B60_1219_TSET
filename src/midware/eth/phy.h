#ifndef _PHY_H_
#define _PHY_H_

#define MRVL_88Q111X_PRODUCT_ID     0x0001
#define MRVL_88Q111X_B0				0x0001
#define MRVL_APHY_ID	0x0032
#define DUT_PHY_ADDR 4
#define DUT_SMI_PORT 0
#define TC10_ENABLE_POWER_REMOVAL 0
#define TC10_SLEEP_TIMEOUT 100
#define SYSTEM_READY_WAIT_TIMER_MS 500

typedef enum {
	MRVL_APHY_FALSE = 0,
	MRVL_APHY_TRUE = 1
} MRVL_APHY_BOOL;
typedef unsigned char        MRVL_APHY_U8;
typedef unsigned short       MRVL_APHY_U16;
typedef unsigned int         MRVL_APHY_U32;
typedef unsigned long long   MRVL_APHY_U64;
typedef enum {
	MRVL_APHY_STATUS_OK = 0x0000,
	MRVL_APHY_STATUS_ERROR_GENERAL = 0x0001,
	MRVL_APHY_STATUS_ERROR_TIMEOUT = 0x0002,
	MRVL_APHY_STATUS_ERROR_MDIO = 0x0004,
	MRVL_APHY_STATUS_ERROR_NOTSUPPORT = 0x0010,
	MRVL_APHY_STATUS_UNKNOW = 0x1000
} MRVL_APHY_STATUS;
typedef struct _MRVL_DEV MRVL_DEV;
typedef MRVL_DEV* MRVL_DEV_PTR;
typedef MRVL_APHY_STATUS(*READ_REG_XMDIO)(MRVL_DEV_PTR pDev, MRVL_APHY_U16 portAddr, MRVL_APHY_U16 devAddr, MRVL_APHY_U16 regAddr, MRVL_APHY_U16* data);
typedef MRVL_APHY_STATUS(*WRITE_REG_XMDIO)(MRVL_DEV_PTR pDev, MRVL_APHY_U16 portAddr, MRVL_APHY_U16 devAddr, MRVL_APHY_U16 regAddr, MRVL_APHY_U16 data);
typedef MRVL_APHY_STATUS(*WAIT_FUNC)(MRVL_DEV_PTR pDev, MRVL_APHY_U16 waitTime);

struct _MRVL_DEV {
	MRVL_APHY_U8 phyAddr;
	MRVL_APHY_U8 smiPort;
	MRVL_APHY_U16 modelNum;
	MRVL_APHY_U8 revNum;
	// @desc: Read out a 16-bit value from a register through XMDIO interface.
	// @param: MRVL_DEV_PTR - Pointer to MRVL_DEV
	// @param: portAddr - port address
	// @param: devAddr - MMD, device address
	// @param: regAddr - register address within section
	// @param: data - pointer to register value
	// @return: MRVL_APHY_STATUS
	READ_REG_XMDIO readReg;
	// @desc: Write a 16-bit value into a register through XMDIO interface.
	// @param: MRVL_DEV_PTR - Pointer to MRVL_DEV
	// @param: portAddr - port address
	// @param: devAddr - MMD, device address
	// @param: regAddr - register address within section
	// @param: data - 16-bit to write into register
	// @return: MRVL_APHY_STATUS
	WRITE_REG_XMDIO writeReg;
	// @desc: Delay for specified number of milliseconds.
	// @param: waitTime - delay time
	// @return: MRVL_APHY_STATUS
	WAIT_FUNC wait;
};

typedef enum {
	MRVL_APHY_SLAVE = 0,
	MRVL_APHY_MASTER = 1,
	MRVL_APHY_OP_NA
} MRVL_APHY_OPERATION_MODE;

MRVL_APHY_STATUS getVCTReading(double *distanceToFault, char *cableStatus);
unsigned short getSQIReading_16Level();
#endif