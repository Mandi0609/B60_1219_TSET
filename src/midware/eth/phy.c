//////////////////////////////////////////////////////////////////////
// File Name: MRVL_Q111X_Sample_Code.cpp
// Summary:   Sample code to show possible use cases of 88Q111X API.
//            User should adapt based on individual system requirements.
//////////////////////////////////////////////////////////////////////
#include "Gmac_Ip.h"
#include "Gmac_Ip_Irq.h"
#include <stdint.h>
#include "eth.h"
#include "phy.h"
#include "global.h"



//-----------------------------------------------------------------
//
// The following functions require system-dependent implementation.
// See MRVL_APHY_Device.h for details
//
//-----------------------------------------------------------------

// @desc Read out a 16-bit value from a register through SMI interface CL45.
// @param MRVL_DEV_PTR - Pointer to MRVL_DEV
// @param portAddr - port address, Q111X has single port, portAddr is equvalent to phy->phyAddr
// @param devAddr section of register map (Ex: 0x07 : Auto-Neg registers)
// @param regAddr register address within section
// @param data - Pointer to 16-bit to read from register
// @return MRVL_APHY_STATUS
MRVL_APHY_STATUS Sample_Code_readReg(MRVL_DEV_PTR phy, MRVL_APHY_U16 portAddr, uint16_t devAddr, uint16_t regAddr, uint16_t* data)
{
	//system-dependent Implementation:
	//e.g. *data = XMDIOReadRegister(portAddr, devAddr, regAddr);
//	Gmac_Ip_MDIORead(0,devAddr,regAddr,data,0xFFF);
	Gmac_Ip_MDIOReadMMD(0,portAddr,devAddr,regAddr,data,1);
//	*data = 0;
	return MRVL_APHY_STATUS_OK;
	//return MRVL_APHY_STATUS_ERROR_MDIO

}

// @desc Write a 16-bit value from a register through SMI interface CL45.
// @param MRVL_DEV_PTR - Pointer to MRVL_DEV
// @param portAddr - port address, Q111X has single port, portAddr is equvalent to phy->phyAddr
// @param devAddr section of register map (Ex: 0x07 : Auto-Neg registers)
// @param regAddr register address within section
// @param data 16-bit to write into register
// @return MRVL_APHY_STATUS
MRVL_APHY_STATUS Sample_Code_writeReg(MRVL_DEV_PTR phy, MRVL_APHY_U16 portAddr, uint16_t devAddr, uint16_t regAddr, uint16_t data)
{
	//system-dependent Implementation:
	//e.g. XMDIOWriteRegister(portAddr, devAddr, regAddr, data);
//	Gmac_Ip_MDIOWrite(0,devAddr,regAddr,data,0xFFF);
	Gmac_Ip_MDIOWriteMMD(0,portAddr,devAddr,regAddr,data,1);
	return MRVL_APHY_STATUS_OK;
	//return MRVL_APHY_STATUS_ERROR_MDIO
}

// @desc Delay for specified number of milliseconds.
// @param delayTime delay to implement
// @return MRVL_APHY_STATUS
MRVL_APHY_STATUS Sample_Code_wait(MRVL_DEV_PTR phy, uint16_t delayTime)
{
	vTaskDelay(delayTime);
	//
	return MRVL_APHY_STATUS_OK;
}

MRVL_APHY_U16 getModelNum(MRVL_DEV_PTR phy)
{
	MRVL_APHY_U16 regData = 0;
	phy->readReg(phy, phy->phyAddr, 1, 0x0003, &regData);
	regData = (regData & 0x3f0) >> 4;
	phy->modelNum = regData;
	if (MRVL_APHY_ID == regData) {
		phy->modelNum = MRVL_88Q111X_PRODUCT_ID;
		return MRVL_88Q111X_PRODUCT_ID;
	}
	return regData;
}
MRVL_APHY_U16 getRevNum(MRVL_DEV_PTR phy)
{
	MRVL_APHY_U16 regData = 0;
	phy->readReg(phy, phy->phyAddr, 1, 0x0003, &regData);
	phy->revNum = regData & 0xf;
	return phy->revNum;
}
void initTC10(MRVL_DEV_PTR phy)
{
	phy->writeReg(phy, phy->phyAddr, 3, 0xFA33, 0x4837);
	phy->writeReg(phy, phy->phyAddr, 3, 0xFC1F, 0xC1B0);
}
void configSleepRequestAbort(MRVL_DEV_PTR phy, MRVL_APHY_BOOL isAbort)
{
	if (MRVL_APHY_TRUE == isAbort) {
		phy->writeReg(phy, phy->phyAddr, 3, 0x8702, 0x0002);
	}
	else {
		phy->writeReg(phy, phy->phyAddr, 3, 0x8702, 0x0000);
	}
}
void configPowerRemoval(MRVL_DEV_PTR phy, MRVL_APHY_BOOL isEnable)
{
	if (MRVL_APHY_TRUE == isEnable) {
		phy->writeReg(phy, phy->phyAddr, 4, 0xFD21, 0x0010);
	}
	else {
		phy->writeReg(phy, phy->phyAddr, 4, 0xFD21, 0x0000);
	}
}
MRVL_APHY_BOOL checkLink(MRVL_DEV_PTR phy)
{
	uint16_t regDataRealTime = 0;
	uint16_t regDataLocalRemote = 0;
	uint16_t regDataDescramblerLock = 0;

	phy->readReg(phy, phy->phyAddr, 3, 0x8009, &regDataRealTime);			// link
	phy->readReg(phy, phy->phyAddr, 3, 0x8008, &regDataLocalRemote);		// local and remote receiver status
	phy->readReg(phy, phy->phyAddr, 3, 0x8230, &regDataDescramblerLock);	// descrambler lock status

	return (regDataRealTime & 0x4) == 0x4 && (regDataLocalRemote & 0x3000) == 0x3000 && (regDataDescramblerLock & 0x1) == 0x1 ? MRVL_APHY_TRUE : MRVL_APHY_FALSE;
}
//------------------------------------------------------------------
//
// The following functions demonstrate possible use cases of the API.
//
//------------------------------------------------------------------

// @desc Sample pseudo-code during system initialization: init device and check status
// @return see MRVL_APHY_STATUS_#### return codes

MRVL_APHY_U16 phy_test(MRVL_DEV_PTR phy)
{
	uint16_t regData[9] = {0};

		phy->readReg(phy, phy->phyAddr, 1, 0x0000, &regData[0]);
		for(int i = 0; i < 10; i++)
		{
		phy->readReg(phy, phy->phyAddr, 1, 0x0001, &regData[1]);
		}
		phy->readReg(phy, phy->phyAddr, 1, 0x0004, &regData[2]);
		phy->readReg(phy, phy->phyAddr, 3, 0x8230, &regData[3]);
		phy->readReg(phy, phy->phyAddr, 3, 0x8020, &regData[4]);
		phy->readReg(phy, phy->phyAddr, 3, 0x8021, &regData[5]);
		phy->readReg(phy, phy->phyAddr, 3, 0x8022, &regData[6]);
		phy->readReg(phy, phy->phyAddr, 3, 0x8023, &regData[7]);
		phy->readReg(phy, phy->phyAddr, 3, 0x8024, &regData[8]);

//		regData = (regData & 0x3f0) >> 4;


//		phy->writeReg(phy, phy->phyAddr, 3, 0x8000, 0x4000);
//		phy->readReg(phy, phy->phyAddr, 3, 0x8000, &regData);
}
MRVL_APHY_STATUS Sample_Code_Step_One_Init(MRVL_DEV_PTR DUT) {
	// 1) assign ptr
	DUT->smiPort = DUT_SMI_PORT;
	DUT->phyAddr = DUT_PHY_ADDR;
	DUT->readReg = Sample_Code_readReg;
	DUT->writeReg = Sample_Code_writeReg;
	DUT->wait = Sample_Code_wait;





	// 2) check device
	getModelNum(DUT);
	getRevNum(DUT);
	if (MRVL_88Q111X_PRODUCT_ID != DUT->modelNum) {
		return MRVL_APHY_STATUS_UNKNOW;
	}

//	/////////////////////////////////////////////////////////////
//	// 3) optinal: TC10 enable
//	// 3.a) enable TC10
//	initTC10(DUT);
//	// 3.b) set DUT with sleep-abort setting before system is ready
//	configSleepRequestAbort(DUT, MRVL_APHY_TRUE);
//	// 3.c) config power removal
//	configPowerRemoval(DUT, TC10_ENABLE_POWER_REMOVAL ? MRVL_APHY_TRUE : MRVL_APHY_FALSE);
//	// 3.d) wait till system ready, use timer as an example
//	DUT->wait(DUT, (MRVL_APHY_U16)SYSTEM_READY_WAIT_TIMER_MS);
//	// 3.e) clear sleep-abort setting
//	configSleepRequestAbort(DUT, MRVL_APHY_FALSE);
//	// 3) optinal: TC10 enable is done
//	/////////////////////////////////////////////////////////////


	// 4) check link
	for(int i = 0; i < 10; i++)
	{
	if (!checkLink(DUT)) {
//		return MRVL_APHY_STATUS_ERROR_GENERAL;
	}
	}
	phy_test(DUT);
	return MRVL_APHY_STATUS_OK;
}
struct _MRVL_DEV DUT;
MRVL_DEV_PTR dut;
uint8_t checklink()
{
	uint16_t regDataRealTime = 0;
	dut->readReg(dut,dut->phyAddr,3, 0x8009, &regDataRealTime);
	if((regDataRealTime & 0x4) == 0x4)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}
void phy_set_slaver()
{
	dut->writeReg(dut, dut->phyAddr, 1, 0x0834, 0x0000);
	dut->writeReg(dut, dut->phyAddr, 7, 0x0202, 0x0001);
}
void phy_set_master()
{
	uint16_t regData[9] = {0};
//			phy->readReg(phy, phy->phyAddr, 1, 0x0834, &regData[0]);
	dut->writeReg(dut, dut->phyAddr, 1, 0x0834, 0x4000);
//	phy->readReg(phy, phy->phyAddr, 1, 0x0834, &regData[0]);
	dut->writeReg(dut, dut->phyAddr, 7, 0x0202, 0x1001);
}
void set_test_mode(uint16_t mode)
{
	uint16_t regData = mode << 13;
	dut->writeReg(dut, dut->phyAddr, 1, 0x0836, regData);
}

uint16_t get_test_mode()
{
	uint16_t regData = 0;
	dut->readReg(dut, dut->phyAddr, 1, 0x0836, &regData);
	return regData >> 13;
}
void test_phy_init()
{
	dut = &DUT;
	Sample_Code_Step_One_Init(dut);
	phy_set_master();
}
ETH_LINK_STATUS eth_link_check()
{
	uint16_t regDataRealTime = 0;
	dut->readReg(dut, dut->phyAddr, 3, 0x8009, &regDataRealTime);
	if((regDataRealTime & 0x4) == 0x4)
	{
		return ETH_LINK_OK;
	}
	else
	{
		return ETH_LINK_DOWM;
	}
}
// @desc: Signal Quality Indicator (SQI) with 16 levels (15 is best quality)
// @param: phy - pointer to MRVL_DEV
// @return: quality indicator number
unsigned short getSQIReading_16Level()
{
	MRVL_APHY_U16 SQI = 0;
	MRVL_APHY_U16 regData = 0;
	dut->readReg(dut, dut->phyAddr, 3, 0x8009, &regData);
	if (0 == (regData & 0x4))
		return 0;
	dut->readReg(dut, dut->phyAddr, 3, 0x8230, &regData);
	SQI = ((regData & 0xF000) >> 12);
	return SQI;
}
// @desc: Check current master/slave setting
// @param: phy - pointer to MRVL_DEV
// @return: MRVL_APHY_TRUE if master, MRVL_APHY_FALSE if slave
MRVL_APHY_BOOL isMaster(MRVL_DEV_PTR phy)
{
	MRVL_APHY_U16 regData = 0;
	phy->readReg(phy, phy->phyAddr, 1, 0x0834, &regData);

	return (0x4000 == (regData & 0x4000)) ? MRVL_APHY_TRUE : MRVL_APHY_FALSE;
}

void setMasterSlave(MRVL_DEV_PTR phy, MRVL_APHY_OPERATION_MODE opMode) {
	MRVL_APHY_U16 regData = 0;
	phy->readReg(phy, phy->phyAddr, 1, 0x0834, &regData);

	if (MRVL_APHY_MASTER == opMode)
		regData |= 0x4000;
	else
		regData &= 0xBFFF;

	phy->writeReg(phy, phy->phyAddr, 1, 0x0834, regData);
}
// @desc: Virtual Cable Test (VCT) intended to find faults in cables and improper termination
// @param: phy - pointer to MRVL_DEV
// @param: pointer to distanceToFault
// @param: pointer to cableStatus
// @return: MRVL_APHY_STATUS - MRVL_APHY_STATUS_OK when measurement complete
//     In case method returns true, interpret results as follows:
//     cableStatus      distanceToFault     result
//     't'              0                   proper termination
//     'o'              value               open circuit at length "value"
//     's'              value               short circuit at length "value"
//     No other results possible
MRVL_APHY_STATUS getVCTReading(double *distanceToFault, char *cableStatus)
{
	MRVL_APHY_U16 retData = 0;
	
	MRVL_APHY_U16 vct_dis = 0;
	MRVL_APHY_U16 vct_polarity = 0;
	
	MRVL_APHY_U16 cnt = 0;
	MRVL_APHY_BOOL origMS = isMaster(dut);

	setMasterSlave(dut, MRVL_APHY_SLAVE);
	dut->writeReg(dut, dut->phyAddr, 1, 0, 0x8000);
	dut->wait(dut, 200);

	dut->readReg(dut, dut->phyAddr, 3, 0x8517, &retData);
	retData = retData & 0xFF3F | 0x8000;  //max mode and EN VCT
	dut->writeReg(dut, dut->phyAddr, 3, 0x8517, retData);
	dut->wait(dut, 210);
	
	while (1) {
		//make sure previouse VCT is done  
		dut->readReg(dut, dut->phyAddr, 3, 0x8517, &retData);
		if (((retData & 0x4000) >> 14) != 1) {
			dut->wait(dut, 20);
		} else {
			break;
		}
		cnt++;
		if (cnt > 10)
		{
			*cableStatus = 'n';
			if (MRVL_APHY_TRUE == origMS) {
				setMasterSlave(dut, MRVL_APHY_MASTER);
			}
			return MRVL_APHY_STATUS_ERROR_TIMEOUT;
		}
	}

	dut->readReg(dut, dut->phyAddr, 3, 0x8510, &retData);
	vct_dis = retData & 0x00FF;
	vct_polarity = (retData & 0xFF00) >= 0x8000 ? 1 : 0;
	
	if (vct_dis < 16) {
		*distanceToFault = 0;
	}
	else {
		*distanceToFault = (vct_dis - 16) * 1.5;
	}

	if (vct_dis == 0 && vct_polarity == 1) {
		*cableStatus = 't';
	}
	else if (vct_polarity == 1) {
		*cableStatus = 'o';
	}
	else {
		*cableStatus = 's';
	}

	//set master/slave back
	if (MRVL_APHY_TRUE == origMS) {
		setMasterSlave(dut, MRVL_APHY_MASTER);
	}
	if (retData == 0x00FF) {
		
		return MRVL_APHY_STATUS_ERROR_GENERAL; // VCT failed
	}
	dut->wait(dut, 5); //5ms
	return MRVL_APHY_STATUS_OK;
}
