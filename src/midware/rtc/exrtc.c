
#include "global.h"
#include "sbox_driver.h"
#include "exrtc.h"

uint8_t addr = 0x51;

#define I2C_MASTER      0
#define I2C_INSTANCE      (0U)
extern ISR(LPI2C0_Master_Slave_IRQHandler);
int i2c_init(void)
{
	/* 使能LPI2C中断 */
	IntCtrl_Ip_InstallHandler(LPI2C0_IRQn,LPI2C0_Master_Slave_IRQHandler,NULL_PTR);
	IntCtrl_Ip_EnableIrq(LPI2C0_IRQn);

	/* 初始化主机模块 */
	Lpi2c_Ip_MasterInit(I2C_MASTER, &I2c_Lpi2cMasterChannel0);

}


/******************************************************************************
                             参数寄存器地址宏定义
******************************************************************************/

#define PCF85163_Address_Control_Status_1         (unsigned char)0x00  //控制/状态寄存器1
#define PCF85163_Address_Control_Status_2         (unsigned char)0x01  //控制/状态寄存器2

#define PCF85163_Address_Years                    (unsigned char)0x08  //年
#define PCF85163_Address_Months                   (unsigned char)0x07  //月
#define PCF85163_Address_Days                     (unsigned char)0x05  //日
#define PCF85163_Address_WeekDays                 (unsigned char)0x06  //星期
#define PCF85163_Address_Hours                    (unsigned char)0x04  //小时
#define PCF85163_Address_Minutes                  (unsigned char)0x03  //分钟
#define PCF85163_Address_Seconds                  (unsigned char)0x02  //秒

#define PCF85163_Alarm_Minutes                    (unsigned char)0x09  //分钟报警
#define PCF85163_Alarm_Hours                      (unsigned char)0x0a  //小时报警
#define PCF85163_Alarm_Days                       (unsigned char)0x0b  //日报警
#define PCF85163_Alarm_WeekDays                   (unsigned char)0x0c  //星期报警

#define PCF85163_Address_CLKOUT                   (unsigned char)0x0d  //CLKOUT频率寄存器
#define PCF85163_Address_Timer                    (unsigned char)0x0e  //定时器控制寄存器
#define PCF85163_Address_Timer_VAL                (unsigned char)0x0f  //定时器倒计数寄存器



unsigned char RTC_Bcd2Dec(unsigned char BCDValue)
{
    unsigned char tmp = 0;
    tmp = ((unsigned char)(BCDValue & (unsigned char)0xF0) >> (unsigned char)0x04) * 10;
    return (tmp + (BCDValue & (unsigned char)0x0F));
}

unsigned char RTC_Dec2Bcd(unsigned char DECValue)
{
    unsigned char bcdhigh = 0;
    while (DECValue >= 10)
    {
        bcdhigh++;
        DECValue -= 10;
    }
    return ((unsigned char)(bcdhigh << 4) | DECValue);
}

/**
 * @brief Read a sequence of bytes from a PCF85163 sensor registers
 */
static int PCF85163_register_read(uint8_t reg_addr, uint8_t *data, size_t len)
{
//    sdrv_i2c_read_async(&ctrl, addr, data, len, true, sdrv_i2c_cb, NULL);
//    while (!trans_notice_flag)
//    ;
//    trans_notice_flag = false;


	Lpi2c_Ip_StatusType err = LPI2C_IP_SUCCESS_STATUS;
	uint32 timeout = 0xFFFF;
	err = Lpi2c_Ip_MasterReceiveDataBlocking(I2C_INSTANCE,data,len,true,0xFFFF);
	if(err != LPI2C_IP_SUCCESS_STATUS){
		return false;
	}
	while(((Lpi2c_Ip_MasterGetTransferStatus(I2C_INSTANCE, NULL_PTR)) == LPI2C_IP_BUSY_STATUS) && (timeout > 0))
	{
		timeout--;
	}
}

/**
 * @brief Write N byte to a PCF85063 sensor register
 */
static int PCF85163_register_write(uint8_t reg_addr, uint8_t *data,int len)
{
//    int ret = 0;
    uint8_t wr_dat[10];
    wr_dat[0] = reg_addr;
    for(int i=0;i<len;i++)
    {
        wr_dat[i+1] = data[i];
    }
//    sdrv_i2c_write_async(&ctrl, addr, wr_dat, len+1, 0, sdrv_i2c_cb, NULL);
//    while (!trans_notice_flag)
//        ;
//    trans_notice_flag = false;
//    return 1;


	volatile Lpi2c_Ip_StatusType err = LPI2C_IP_SUCCESS_STATUS;
	uint32 timeout = 0xFFFF;
	/* 设置从机地址，选择为FMC24C256 */
	Lpi2c_Ip_MasterSetSlaveAddr(I2C_INSTANCE,addr,false);
//	while(1)
//	{
		/* I2C写入字节 */
		err =Lpi2c_Ip_MasterSendDataBlocking(I2C_INSTANCE, wr_dat, len + 1, false,0xFFFF);
//	}
	if(err != LPI2C_IP_SUCCESS_STATUS){
		return false;
	}
	while(((Lpi2c_Ip_MasterGetTransferStatus(I2C_INSTANCE,NULL_PTR)) == LPI2C_IP_BUSY_STATUS) && (timeout > 0))
	{
		timeout--;
	}
}

int PCF85163_get_Week(int y,int m,int d)
{
    int week = 0;
    if(m==1 || m == 2)
    {
        m += 12;
        y--;
    }
    week=(d+2*m+3*(m+1)/5+y+y/4-y/100+y/400)%7;
    //ret=0   星期天
    //ret=N   星期N
    return (week+1)%7;
}

//设置时间结构体,isAutoCalcWeek自动计算星期几
void PCF85163_setTime(CTime tm,int isAutoCalcWeek)
{
    uint8_t data[7] = {0};

    bool flag_19xx = true;
    uint16_t yr = tm.nYear;
    if (tm.nYear >= 2000)
    {
        flag_19xx = false;
        yr -= 2000;
    }
    else
    {
        yr -= 1900;
    }

    data[0] = RTC_Dec2Bcd(tm.nSec);
    data[1] = RTC_Dec2Bcd(tm.nMin);
    data[2] = RTC_Dec2Bcd(tm.nHour);
    data[3] = RTC_Dec2Bcd(tm.nDay);
    data[4] = RTC_Dec2Bcd(tm.nWeek);
    data[5] = RTC_Dec2Bcd(tm.nMonth);
    data[6] = RTC_Dec2Bcd(yr);

    if (flag_19xx)
    {
      data[5] |= 0x80;
    }

    PCF85163_register_write(PCF85163_Address_Seconds, data, 7);
}

//获取年月日时分秒
bool PCF85163_getTime(CTime *tm)
{
    uint8_t data[7] = {0};
    data[0] = PCF85163_Address_Seconds;
//    sdrv_i2c_write_async(&ctrl, addr, data, 1, 0, sdrv_i2c_cb, NULL);
//    while (!trans_notice_flag)
//        ;
//    trans_notice_flag = false;

    volatile Lpi2c_Ip_StatusType err = LPI2C_IP_SUCCESS_STATUS;
    	uint32 timeout = 0xFFFF;
    	/* 设置从机地址，选择为FMC24C256 */
    	Lpi2c_Ip_MasterSetSlaveAddr(I2C_INSTANCE,addr,false);
    //	while(1)
    //	{
    		/* I2C写入字节 */
    		err =Lpi2c_Ip_MasterSendDataBlocking(I2C_INSTANCE, data, 1, false,0xFFFF);
    //	}
    	if(err != LPI2C_IP_SUCCESS_STATUS){
    		return false;
    	}
    	while(((Lpi2c_Ip_MasterGetTransferStatus(I2C_INSTANCE,NULL_PTR)) == LPI2C_IP_BUSY_STATUS) && (timeout > 0))
    	{
    		timeout--;
    	}


    PCF85163_register_read(PCF85163_Address_Seconds, data,7);

    tm->nSec   = RTC_Bcd2Dec( data[0]&0x7f );
    tm->nMin   = RTC_Bcd2Dec( data[1]&0x7f );
    tm->nHour  = RTC_Bcd2Dec( data[2]&0x3f );
    tm->nDay   = RTC_Bcd2Dec( data[3]&0x3f );
    tm->nWeek  = RTC_Bcd2Dec( data[4]&0x7 );
    tm->nMonth = RTC_Bcd2Dec( data[5]&0x1f );
    tm->nYear  = RTC_Bcd2Dec( data[6] ); //0~99

    return 1;
//    bool flag_19xx = (data[5] >> 7) & 0x01; // Year:19XX_Flag
//    bool flag_vl = (data[0] >> 7) & 0x01;   //(Voltage Low)VL=1:初始数据不可靠
//    tm->nSec   = RTC_Bcd2ToBin( data[0]&0x7f );
//    tm->nMin   = RTC_Bcd2ToBin( data[1]&0x7f );
//    tm->nHour  = RTC_Bcd2ToBin( data[2]&0x3f );
//    tm->nDay   = RTC_Bcd2ToBin( data[3]&0x3f );
//    tm->nWeek  = RTC_Bcd2ToBin( data[4] );
//    tm->nMonth = RTC_Bcd2ToBin( data[5]&0x1f );
//    tm->nYear  = RTC_Bcd2ToBin( data[6] ); //0~99
//
//    if (flag_19xx)
//    {
//     tm->nYear += 1900;
//    }
//    else
//   {
//    tm->nYear += 2000;
//   }
//    return flag_vl;
}
uint8_t PCF85163_getVL()
{
	uint8_t data[7] = {0};
	    data[0] = PCF85163_Address_Seconds;
    volatile Lpi2c_Ip_StatusType err = LPI2C_IP_SUCCESS_STATUS;
    	uint32 timeout = 0xFFFF;
    	/* 设置从机地址，选择为FMC24C256 */
    	Lpi2c_Ip_MasterSetSlaveAddr(I2C_INSTANCE,addr,false);
    //	while(1)
    //	{
    		/* I2C写入字节 */
    		err =Lpi2c_Ip_MasterSendDataBlocking(I2C_INSTANCE, data, 1, false,0xFFFF);
    //	}
    	if(err != LPI2C_IP_SUCCESS_STATUS){
    		return false;
    	}
    	while(((Lpi2c_Ip_MasterGetTransferStatus(I2C_INSTANCE,NULL_PTR)) == LPI2C_IP_BUSY_STATUS) && (timeout > 0))
    	{
    		timeout--;
    	}

    	PCF85163_register_read(PCF85163_Address_Seconds, data,1);

    	uint8_t VL = data[0] >> 7;
    //	Debug_Printf(PRINT_LEVEL_LOG,"RTC_VL:%d\r\n",VL);

    	if(VL)
    	{
    		CTime tmw={2000,1,1,0,0,0,0};CTime tmr;
    		PCF85163_setTime( tmw ,1 );
    	}
    	return VL;
}
void test_exrtc()
{
//  uint8_t data[16]={0};
//  IIC_GPIO_Init();
//    //PCF8563_Start();
//  //Debug_Printf(PRINT_LEVEL_LOG,"%x,%x,%x,%x,%x,%x,%x,%x,%x,%x\r\n", data[0],data[1],data[2],data[3],data[4],data[5],data[6],data[7],data[8],data[9]);
//
//  while(1)
//  {
//      PCF8563_Read_nByte(PCF8563_Address_Control_Status_1,16,data);
//
//      Debug_Printf(PRINT_LEVEL_LOG,"%02x,%02x\r\n%02x,%02x,%02x,%02x,%02x,%02x,%02x,\r\n%02x,%02x,%02x,%02x,%02x,%02x,%02x\r\n", data[0],data[1],data[2]&0x7F,data[3]&0x7F,data[4]&0x3F,data[5]&0x3F,data[6]&0x7,data[7]&0x1F,
//                 data[8],data[9],data[10],data[11],data[12],data[13],data[14],data[15]);
//      vTaskDelay(1000);//
//  }
    uint8_t data[16]={0};
    int cnt = 0;
    //日期初始化为: 22年10月(周1)24日,09:58:50
    CTime tmw={2022,10,1,24,9,58,50};CTime tmr;

    i2c_init();
    PCF85163_setTime( tmw ,1 );

    while(1)
    {

    //    pcf8563_register_write(PCF8563_Address_Control_Status_1,data,0);//读取寄存器之前必须锚定起始位置 PCF8563_Address_Seconds
    //    PCF85063_register_read(PCF8563_Address_Control_Status_1, data,15);//PCF8563_Address_Control_Status_1
    //    Debug_Printf(PRINT_LEVEL_LOG,"%02x,%02x\r\n%02x,%02x,%02x,%02x,%02x,%02x,%02x,\r\n%02x,%02x,%02x,%02x,%02x,%02x,%02x\r\n", data[0],data[1],data[2]&0x7F,data[3]&0x7F,data[4]&0x3F,data[5]&0x3F,data[6]&0x7,data[7]&0x1F,
    //                 data[8],data[9],data[10],data[11],data[12],data[13],data[14],data[15]);
    //    Debug_Printf(PRINT_LEVEL_LOG,"20%02X/%02X/%02X %02X:%02X:%02X_%X\r\n", data[8],data[7]&0x1F,data[5]&0x3F,data[4]&0x3F,data[3]&0x7F,data[2]&0x7F,data[6]&0x7);
        PCF85163_getTime(&tmr);
        Debug_Printf(PRINT_LEVEL_LOG,"20%02d/%02d/%02d %02d:%02d:%02d\r\n", tmr.nYear,tmr.nMonth,tmr.nDay,tmr.nHour,tmr.nMin,tmr.nSec );
        vTaskDelay(1000);
    }
}
