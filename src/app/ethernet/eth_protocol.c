/*
 * eth_protocol.c
 *
 *  Created on: 2025年3月5日
 *      Author: Administrator
 */

#include "eth_protocol.h"
#include "../bluetooth/ble_protocol.h"
#include "../../include/candbc_set.h"
#include "../interface/uart/uart_interface.h"
#include "../../include/at.h"
#include "../../midware/funcfg/funcfg.h"
extern AT_INFO_T at_info;
extern uint8_t linkchange_ctrl;//链路切换控制限制
extern uint8_t message_cnt;
char ios_login_flag = 0;
int eth_print_flage = 0;
extern uint8_t recv_uds_data[4096]; //APP升级用，作为OTA数据包缓存区
//extern __attribute__ ((section(".my_data1"))) uint8_t app_log_data_buffer[2048];
extern short sbox_status[SBOX_ST_MAX];//给0x34用
extern uint32_t res_index; //OTA数据包缓存区数组index
extern uint8_t mcu_recv;
extern uint8_t big_bag_rcv;//文件分包开始接收标志
extern uint8_t big_bag_get;//一个分包接收完成标志
extern uint32_t bagsize;//单包文件大小，debug用
extern uint8_t g_filecache[1024];
extern uint8_t ble_uart_recv;
extern bool   EcuResetFlag;
extern Param_Info PamBuffer;
extern char filenamelist[205][18];//系统当前日志文件名列表
extern uint32_t flash_addr;//写flash
extern xQueueHandle que_to_ECALL;//sos用
extern int write_updateflash(uint8_t *pBuffer, unsigned int addr, unsigned int size);
extern int read_updateflash(uint8_t* pBuffer, unsigned int addr, unsigned int size);
extern FIL         fp;
extern uint8_t gpsuploadnow[24];
extern uint32_t log_bag_num;//发送log帧的计数
extern void  LoginitTask();
extern BLE_ota_request_t ota_data;
extern volatile int8_t threshold_cfg[8];//配置阈值功能
extern LOG_querry_response_t log_querry_response;
extern TaskHandle_t LoginitTask_Handle;
extern void HTDM1310_CFUN(uint8_t val);
extern uint8_t app_ATDed;//是否打过电话标志
extern uint8_t ATD_copy[23];
extern uint8_t ATD_len;
extern bool atdflag;//atd标识
extern uint8_t atok_flag;//天通回ok标志
extern uint8_t callstate;  //0未通话，1通话
extern uint8_t cend_flag;//通话结束标志
extern void SCM_UART_SEND(const char *buf, int len);
extern uint8_t is_carbt_connected ;
extern uint8_t binding_code[6] ;//车机绑定码
extern uint8_t authentication_mode;
extern uint8_t gReturnEcallToApp;
extern uint8_t link_select;
extern volatile uint8_t spp_connet_sta;
extern int gSmsSendTime;
extern uint8_t tt_moudle_ota;
extern void cancb_ecu_lose(unsigned id, uint64_t time64);
int RecvAppHeartBeat = 0;
uint8_t APP_ETH_login_flag = 0;
uint8_t APP_ETH_login_cunt = 0;//防抖
uint8_t SIM_reg_flag = 0;//从车机获取SIM激活状态
uint8_t Dlc10RecvFromEth(uint8_t *receive_data, int len,int tcp_hendle)
{
	uint8_t ret = 0;
	uint8_t cmd=0;//存交互中接收数据的cmd

#if 01 //debug
	if(5 == eth_print_flage ){
	Debug_Printf(PRINT_LEVEL_LOG,"\n***ETH DLC10_rcv[len%d]:\n", len);
	for(int i=0;i<len;i++)
	{
		{
			Debug_Printf(PRINT_LEVEL_LOG,"%02x ",receive_data[i]);
		}
	}
	Debug_Printf(PRINT_LEVEL_LOG,"\n\n");
	}
#endif

	//APP升级数据
//	if(big_bag_rcv == 1)
	if(0)
	{
		memcpy(&recv_uds_data[res_index], &receive_data[4], len);
		res_index += len;
		if(res_index < bagsize)
		{
			big_bag_get = 0;
		}
		else
		{
			big_bag_get = 1;
			big_bag_rcv = 0;
			cmd = recv_uds_data[0];
			res_index = 0;
		}
	}
	else
	{
		cmd = receive_data[4];
	}

	//判断是否自定义通道 -lsj
	if(((receive_data[0]==0xf9) && ((receive_data[1]>>2) == 10)) || (mcu_recv==1))
	{
		switch(cmd)
		{
			case 0x37: /*日志列表上传*/
			{
				uint8_t seq[2+40+4] = {0};//根据协议文档
				uint8_t file_num = 0;

				seq[0]=0x38;
				seq[1]=0x01;

				file_num = get_filenum();//当前文件数

				FILINFO info;
				for(int i = 0;i<file_num;i++)
				{
					f_stat(filenamelist[i+1], &info);

					uint32_t year,month,day;
					uint8_t hour,min,sec;
					year = ((info.fdate&0b1111111000000000) >> 9) + 1980;
					month = (info.fdate&0b111100000) >> 5;
					day = info.fdate&0b11111;

					hour = (info.ftime&0b1111100000000000) >> 11;
					min = (info.ftime&0b11111100000) >> 5;
					sec = (info.ftime&0b11111) << 1;

					snprintf(&seq[2], 40, "%s,%d-%d-%d %d:%d:%d\r\n", filenamelist[i+1],year,month,day,hour,min,sec);

					MyDLCUihFrameCreate(seq, 46, 10, TO_ETH);
				}
				uint8_t seqend[6]={0x38,0x02,0,0,0,0};
				Debug_Printf(PRINT_LEVEL_LOG,"!!do 0x 37!! \n\n\n");
				MyDLCUihFrameCreate(seqend, 6, 10, TO_ETH);
				break;
			}
			case 0x01: //CMD 0x01：日志导出查询（从->主）
			{
				if(0x01 == receive_data[5])//字段1// 0x01 请求导出
				{
					uint32_t logfilesize = 0;//日志文件大小
					char filepath[18];
					snprintf(filepath,18,"%s",(char const*)(&receive_data[15]));//字段2 文件名
					m_printf("\n***filepath:%s\r\n",filepath);

					FRESULT res;
					UINT   br;

					uint32_t logfile_num = 0; //文件数量
					uint32_t seq_num = 0; //文件序号
					logfile_num = getIntBy4Bytes(&receive_data[6]);
					seq_num = getIntBy4Bytes(&receive_data[10]);
					m_printf("\n***logfile_num:%d seq_num:%d\r\n",logfile_num,seq_num);
					if(logfile_num == 1)
					{
						res = f_sync(&fp);//同步当前缓存以专心上传文件
						if(res)
						{
							m_printf("f_sync    res = %d\r\n", res);
						}

						log_close();
					}

					res = f_open(&fp, filepath, FA_READ|FA_OPEN_EXISTING);
					if(res)
					{
						m_printf("f_open    res = %d\r\n", res);
						m_printf("false file path\r\n", res);
						return -1;
					}
					logfilesize = f_size(&fp);

					memset(recv_uds_data, 0, 4096);//用之前清
					res = f_read(&fp, recv_uds_data, logfilesize, &br);//先把文件读出来
					if(res)
					{
						m_printf("f_read    res = %d\r\n", res);
					}

					uint8_t log[12] = {0};//发响应报文
					log_querry_response.log_size   = logfilesize;
					log_querry_response.bag_len    = 1024;
					uint8_t log_bagnum = 0;
					if(log_querry_response.log_size % log_querry_response.bag_len == 0)
					{
						log_bagnum = log_querry_response.log_size / log_querry_response.bag_len;
					}
					else
					{
						log_bagnum = log_querry_response.log_size / log_querry_response.bag_len +1; //0+1
					}
					log_querry_response.log_bagnum = log_bagnum;

					log[0] = (log_querry_response.log_size >> 24) & 0xff ;
					log[1] = (log_querry_response.log_size >> 16) & 0xff ;
					log[2] = (log_querry_response.log_size >> 8) & 0xff ;
					log[3] = log_querry_response.log_size & 0xff ;
					log[4] = (log_querry_response.log_bagnum >> 24) & 0xff ;
					log[5] = (log_querry_response.log_bagnum >> 16) & 0xff ;
					log[6] = (log_querry_response.log_bagnum >> 8) & 0xff ;
					log[7] = log_querry_response.log_bagnum & 0xff ;
					log[8] = (log_querry_response.bag_len >> 24) & 0xff ;
					log[9] = (log_querry_response.bag_len >> 16) & 0xff ;
					log[10] = (log_querry_response.bag_len >> 8) & 0xff ;
					log[11] = log_querry_response.bag_len & 0xff ;

					uint8_t responsefream[17] = {0};
					responsefream[0] = 0x02;
					memcpy(&responsefream[1] , log ,12);
					responsefream[13] = 0x00;
					responsefream[14] = 0x00;
					responsefream[15] = 0x00;
					responsefream[16] = 0x00;
					MyDLCUihFrameCreate(responsefream, 17, 10, TO_ETH);
					Debug_Printf(PRINT_LEVEL_LOG,"!!do 0x 01!! \n\n\n");
					res = f_close(&fp);
					if(res)
					{
						m_printf("f_close    res = %d\r\n", res);
					}

					if(logfile_num == seq_num)
					{
						m_printf("\n***log file upload end!***\r\n");
//						log_init();//最后一个文件读完，结束读文件状态，恢复到之前
						xTaskCreate(LoginitTask, "LoginitTask", configMINIMAL_STACK_SIZE * 2, NULL,(tskIDLE_PRIORITY + 2), &LoginitTask_Handle);
						vTaskDelay(1000UL);
					}
				}
				break;
			}
			case 0x03://APP响应，APP准备接收日志文件
			{
				if(0x01 == receive_data[5])
				{
					uint32_t logbagsize = 0;//本帧data len
					if(log_querry_response.log_bagnum>1)
					{
						logbagsize = log_querry_response.bag_len;
					}
					else
					{
						logbagsize = log_querry_response.log_size;
					}
//
//					app_log_data_buffer[0] = 0x04;
//
//					log_bag_num++;
//					app_log_data_buffer[1] = (log_bag_num >> 24) & 0xff ;
//					app_log_data_buffer[2] = (log_bag_num >> 16) & 0xff ;
//					app_log_data_buffer[3] = (log_bag_num >> 8) & 0xff ;
//					app_log_data_buffer[4] = log_bag_num & 0xff ;
//
//					app_log_data_buffer[5] = (logbagsize >> 24) & 0xff ;//本包长度
//					app_log_data_buffer[6] = (logbagsize >> 16) & 0xff ;
//					app_log_data_buffer[7] = (logbagsize >> 8) & 0xff ;
//					app_log_data_buffer[8] = logbagsize & 0xff ;
//
//					memcpy(&app_log_data_buffer[9], recv_uds_data, log_querry_response.bag_len);
//
//					app_log_data_buffer[logbagsize+9] = 0;
//					app_log_data_buffer[logbagsize+10] = 0;
//					app_log_data_buffer[logbagsize+11] = 0;
//					app_log_data_buffer[logbagsize+12] = 0;

//					MyDLCUihFrameCreate(app_log_data_buffer, (logbagsize + 13), 10, TO_ETH);
					Debug_Printf(PRINT_LEVEL_LOG,"!!do 0x 03!! \n\n\n");
				}
				else if(0x02 == receive_data[5])//APP收0x02帧失败
				{
					Debug_Printf(PRINT_LEVEL_LOG,"-------------> ble protocol log message rcv error\r\n");
					memset(log_querry_response.log, 0, sizeof(log_querry_response));
					log_bag_num = 0;
				}
				break;
			}
			case 0x05://日志包响应
			{
				if(0x01 == receive_data[5])//字段1
				{
					uint32_t logbagsize = 0;//本帧data len
					if(log_querry_response.log_bagnum>1)
					{
						logbagsize = log_querry_response.bag_len;
					}
					else
					{
						logbagsize = log_querry_response.log_size;
					}

//					app_log_data_buffer[0] = 0x04;
					log_bag_num = getIntBy4Bytes(&receive_data[6]);//字段2
					if(log_bag_num >=  log_querry_response.log_bagnum)//分包总数
					{
						memset(log_querry_response.log,0,sizeof(log_querry_response));
						log_bag_num = 0;
						break;
					}
					else
					{
//						memcpy(&app_log_data_buffer[9],&recv_uds_data[log_bag_num * log_querry_response.bag_len],log_querry_response.bag_len);
					}

					log_bag_num++;
//					app_log_data_buffer[1] = (log_bag_num >> 24) & 0xff ;
//					app_log_data_buffer[2] = (log_bag_num >> 16) & 0xff ;
//					app_log_data_buffer[3] = (log_bag_num >> 8) & 0xff ;
//					app_log_data_buffer[4] = log_bag_num & 0xff ;

					if(log_bag_num >= log_querry_response.log_bagnum )
					{
						logbagsize = log_querry_response.log_size - log_querry_response.bag_len * (log_querry_response.log_bagnum - 1);
					}

//					app_log_data_buffer[5] = (logbagsize >> 24) & 0xff ;//本包长度
//					app_log_data_buffer[6] = (logbagsize >> 16) & 0xff ;
//					app_log_data_buffer[7] = (logbagsize >> 8) & 0xff ;
//					app_log_data_buffer[8] = logbagsize & 0xff ;

//					app_log_data_buffer[logbagsize+9] = 0;
//					app_log_data_buffer[logbagsize+10] = 0;
//					app_log_data_buffer[logbagsize+11] = 0;
//					app_log_data_buffer[logbagsize+12] = 0;
//					MyDLCUihFrameCreate(app_log_data_buffer, (logbagsize+13), 10, TO_ETH);
				}
				else if(0x02 == receive_data[5])
				{
					//失败
					memset(log_querry_response.log, 0, sizeof(log_querry_response));
					log_bag_num = 0;
				}
				break;
			}
			case 0x12://蓝牙OTA操作请求
			{
				mcu_recv = 1;//标志进入OTA模式
				//本次升级相关管理信息存到全局变量ota_data中；
				ota_data.type = receive_data[5]; //ota类型
				Debug_Printf(PRINT_LEVEL_LOG,"\nfield-1:%02x\n", ota_data.type);
				ota_data.ver[0] = receive_data[6];
				ota_data.ver[1] = receive_data[7];
				ota_data.ver[2] = receive_data[8];
				ota_data.ver[3] = receive_data[9];
				Debug_Printf(PRINT_LEVEL_LOG,"\nfield-2:%02x %02x %02x %02x\n", ota_data.ver[0],ota_data.ver[1],ota_data.ver[2],ota_data.ver[3]);

				ota_data.size = getIntBy4Bytes(&receive_data[10]); //字段3-升级文件总大小
				Debug_Printf(PRINT_LEVEL_LOG,"\nfield-3[%d]:%02x %02x %02x %02x\n",ota_data.size, receive_data[10],receive_data[11],receive_data[12],receive_data[13]);

				ota_data.len = getIntBy4Bytes(&receive_data[14]);  //字段4-分包每包大小
				Debug_Printf(PRINT_LEVEL_LOG,"\nfield-4:%02x\n", ota_data.len);

				ota_data.bagnum = getIntBy4Bytes(&receive_data[18]); //分包后总包数
				Debug_Printf(PRINT_LEVEL_LOG,"\nfield-5[%d]:%02x %02x %02x %02x\n", ota_data.bagnum,receive_data[18],receive_data[19],receive_data[20],receive_data[21]);

				uint8_t data[6] = {0};

				data[1] = 0x01;//字段1
				data[0] = 0x13;//cmd
				MyDLCUihFrameCreate(data, sizeof(data), 10, TO_ETH);

				if(0x01 == ota_data.type)//蓝牙升级文件接收
				{
//					flash_addr = BT_FLASH_BASE;
//					PamBuffer.sys_param.ble_update_size = 0;
//					write_workflash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
//					mcu_recv = 1;
				}
				else if(0x02 == ota_data.type)//mcu升级文件接收
				{
					flash_addr = CODE_FLASH_BASE;
					mcu_recv = 1;

					big_bag_rcv = 1;
				}
				else if(0x03 == ota_data.type)//模组升级文件接收
				{
					break;
				}
				else
				{
					break;
				}
				break;

			}
			case 0x14://0x14 接收来自APP的包
			{
				uint32_t bagnum = 0; //字段1-帧序号
				uint32_t len = 0; //字段2-本包长度
				uint8_t response[10] = {0};//响应帧数据

				//crc处理
				uint16_t crc32_rcv,crc32_local;
				crc32_rcv = recv_uds_data[ota_data.len +19 -3] + (recv_uds_data[ota_data.len +19- 4] << 8);
				crc32_local = GetCRC16(&recv_uds_data[4],ota_data.len+9);
				if(crc32_rcv != crc32_local)
				{
					Debug_Printf(PRINT_LEVEL_LOG,"receive data packet crc32 error = 0x%x 0x%x\r\n",crc32_rcv,crc32_local);
					ble_uart_recv = 0;
					mcu_recv = 0;
					return;
				}

				bagnum = getIntBy4Bytes(&recv_uds_data[5]);//字段1-帧序号
				len = getIntBy4Bytes(&recv_uds_data[9]);
				if(SpiFlash_bankcheck(flash_addr) == 1) //擦flash
				{
					if(clear_uds_workflash(flash_addr) == 1)
					{
						Debug_Printf(PRINT_LEVEL_LOG, "clear flash error, address = %x\r\n", flash_addr);
					}
				}
#if 0 //debug 打印要写flash的
				Debug_Printf(PRINT_LEVEL_LOG,"\n\n**!!!!!!!!!!!!!!!*writedata!!:\n");
				for(int i=0;i<1024;i++)
				{
					{
						Debug_Printf(PRINT_LEVEL_LOG,"%02x ",recv_uds_data[i+13]);
					}
				}
#endif
				if (write_updateflash(&recv_uds_data[13], flash_addr, 1024) == 1) //写flash
				{
#if 0 //debug 读刚写的东西
					memset(g_filecache,0,1024);//清缓存
					read_updateflash(g_filecache, flash_addr, 1024);
					Debug_Printf(PRINT_LEVEL_LOG,"\n\n***read_flash:\n");
					for(int i=0;i<1024;i++)
					{
						{
							Debug_Printf(PRINT_LEVEL_LOG,"%02x ",g_filecache[i]);
						}
					}
#endif
					flash_addr += 1024;

					response[0] = 0x15;//cmd
					response[1] = 0x01;//state
					memcpy(&response[2], &recv_uds_data[5], 4);
					MyDLCUihFrameCreate(response, sizeof(response), 10, TO_ETH); //收包的应答 0x15 0x01

					big_bag_rcv = 1;//处理完毕，准备接收下一包
					memset(recv_uds_data, 0, 4096);//清缓存
				}//写flash完成

				if(bagnum == ota_data.bagnum )//接收完毕
				{
					mcu_recv = 0;

					response[0] = 0x16;//cmd
					response[1] = 0x01;//state
					memcpy(&response[2],&recv_uds_data[5],4);
					MyDLCUihFrameCreate(response, sizeof(response), 10, TO_ETH); //
					m_printf("*************receive file ok!!*************\r\n");

					if(0x01 == ota_data.type)
					{
//						ble_ota_update(flash_addr);
						break;
					}
					else if(0x02 == ota_data.type)
					{
						PamBuffer.AppFileSize = ((bagnum-1)*1024+len);
						Debug_Printf(PRINT_LEVEL_LOG,"****save file size[%d]****\r\n ",PamBuffer.AppFileSize);
						PamBuffer.sys_param.bootparam = 0xAA55AA01;
						write_param();
						sys_sleep_ms(1000);

						read_param();
						Debug_Printf(PRINT_LEVEL_LOG,"****read back[%x] [%d]****\r\n ",PamBuffer.sys_param.bootparam,PamBuffer.AppFileSize);

						EcuResetFlag = true;
						break;
					}
				}
				break;
			}
			case 0x30: /*定位信息上报*/
			{
//				m_printf("\r\nGNSS report to app_ETH!\r\n");
				uint8_t dataupload[1+1+24+4] = {0};
				dataupload[0] = 0x31;  //cmd
				dataupload[1] = 0x01;  //字段1
				strncpy(&dataupload[2],gpsuploadnow,24);  //字段2
				dataupload[26] = 0x00;  //4字节crc
				dataupload[27] = 0x00;
				dataupload[28] = 0x00;
				dataupload[29] = 0x00;
				MyDLCUihFrameCreate(dataupload, 30, 10, TO_ETH);
				m_printf("\r\nGNSS[%s] report to app_ETH!\r\n",&dataupload[2]);
				m_log("\r\nGNSS[%s] report to app_ETH1!\r\n",&dataupload[2]);
				break;
			}
			case 0x32: /*SOS*/
			{

//				if( (PamBuffer.SinReg == 1) && (PamBuffer.TspReg==1) )
//				{
//
//				}
//				else
//				{
//					Debug_Printf(PRINT_LEVEL_LOG,"\n no SinReg&TspReg,can not Ecall !!\r\n");
//					return ;
//				}

				if(0x01 == receive_data[5])
				{
					//0927 修改为此处只触发，给将命令和号码传给ecall就完了；
					msg_heard ecall_test = {0};
					ecall_test.type = MANUALECACLL;
					ecall_test.len = 0;
					xQueueSend(que_to_ECALL, &ecall_test, 1);
					m_printf("\r\nETH SOS!(0x32)\r\n");
					m_log("eth1 sos!!!\r\n");
					gReturnEcallToApp |= ECALL_SOS_KEY;
					/* 回应触发的电话号码和短信平台号码 */
//				    unsigned int tmp_len = 16;
//				    uint8_t sms_forward_num[16] = {0};
//				    uint8_t call_center[16] = {0};
//				    cfg_get_para(CFG_ITEM_SMS_FORWARD_NUM, sms_forward_num, &tmp_len);
//				    cfg_get_para(CFG_ITEM_CALL_CENTER_NUM, call_center, &tmp_len);


//				    uint8_t response[42+4] = {0};
//				    response[0] = 0x52;  //cmd
//				    response[1] = 0x01;  //类型
//				    memcpy(&response[2], call_center, 16);
//				    memset(&response[18], 0xff, 4);
//				    memcpy(&response[22], sms_forward_num, 16);
//				    memset(&response[38], 0xff, 4);
//
//				    MyDLCUihFrameCreate(response, 42+4, 10, TO_ETH);
					uint8_t response[2+20+20+4]= {0};
					unsigned int len = 16;
					uint8_t default_num[20] = {0};
					memset(default_num, 0x20, 20);
					cfg_get_para(CFG_ITEM_SMS_FORWARD_NUM, defalut_sms_phone_number, &len);
					cfg_get_para(CFG_ITEM_CALL_CENTER_NUM, defalut_call_phone_number, &len);
					response[0] = 0x33;

					if(memcmp(default_num, defalut_call_phone_number, 16) == 0)
					{
						/* ecall 无效 */
						response[1] = 0x03;
					}
					else
					{
						response[1] = 0x01;
					}

					memcpy(&response[2], defalut_call_phone_number, 20);
					memcpy(&response[22], defalut_sms_phone_number, 20);

					MyDLCUihFrameCreate(response, (2+20+20+4), 10, TO_ETH);
				}
				else if(0x02 == receive_data[5])
				{
					uint8_t response[2+20+20+4]= {0};
					unsigned int len = 16;
					cfg_get_para(CFG_ITEM_SMS_FORWARD_NUM, defalut_sms_phone_number, &len);
					cfg_get_para(CFG_ITEM_CALL_CENTER_NUM, defalut_call_phone_number, &len);
					response[0] = 0x33;
					response[1] = 0x02;
					memcpy(&response[2], defalut_call_phone_number, 20);
					memcpy(&response[22], defalut_sms_phone_number, 20);

					MyDLCUihFrameCreate(response, (2+20+20+4), 10, TO_ETH);
				}

				break;
			}
			case 0x34: /*app-sbox接口-配置查询，上报*/
			{
				UpdateSboxStatus(SBOX_ST_SIMACTION, PamBuffer.SinReg);
				UpdateSboxStatus(SBOX_ST_TSPACTION, PamBuffer.TspReg);
				extern uint8_t checklink();
				if(checklink())
				{
					 UpdateSboxStatus(SBOX_ST_BTCONNECT, 2);
				}
				else
				{
					 UpdateSboxStatus(SBOX_ST_BTCONNECT, 0);
				}
				uint8_t dbgdata[SBOX_ST_MAX*2]={0};
				memcpy(dbgdata,sbox_status,SBOX_ST_MAX*2);

				uint8_t dataupload[1+1+SBOX_ST_MAX*2+4] = {0};
				dataupload[0] = 0x35;  //cmd
				dataupload[1] = 0x01;  //字段1
				memcpy(&dataupload[2],sbox_status,SBOX_ST_MAX*2);  //字段2
				dataupload[SBOX_ST_MAX*2+2] = 0x00;  //4字节crc
				dataupload[SBOX_ST_MAX*2+3] = 0x00;
				dataupload[SBOX_ST_MAX*2+4] = 0x00;
				dataupload[SBOX_ST_MAX*2+5] = 0x00;
				MyDLCUihFrameCreate(dataupload, 1+1+SBOX_ST_MAX*2+4, 10, TO_ETH);
				break;
			}
			case 0x39: /*app连接认证*/
			{
				if(0x01 == receive_data[5])//车机绑定码  binding_code
				{
					authentication_mode = 1;//进入绑定验证模式
					m_printf("\neth!!!into authentication_mode!!!\r\n");
					m_log("into authentication_mode\r\n");
					memcpy(binding_code,&receive_data[6],6);
					Debug_Printf(PRINT_LEVEL_LOG,"\n car binding_code rcv:");
					for(uint8_t i=0;i<6;i++)
					{
						Debug_Printf(PRINT_LEVEL_LOG,"%02x ",binding_code[i]);
					}
					m_printf("\r\n");
					uint8_t seqend[6]={0x40,0x02,0,0,0,0};//响应车机app绑定码下发
					MyDLCUihFrameCreate(seqend, 6,10,1);
				}
				if(0x02 == receive_data[5])//手机正在输入绑定码
				{
					m_printf("\nphone code conmming...\r\n");
				}
				break;
			}
			case 0x41: /*车机登录，回0x42*/
			{
				if(0x01 == receive_data[5])
				{
					m_printf("ICC login!!!\r\n");
					m_log("eth1-ICC login!!!\r\n");
					is_carbt_connected = 1;//车机连接标志
					if(authentication_mode == 1)
					{
						authentication_mode = 0;
					}
					lwip_connect_icc = tcp_hendle;
				}
				if(0x02 == receive_data[5])
				{
					m_printf("\n*****phone bt login*****\r\n");
				}
				if(0x03 == receive_data[5])
				{
					Debug_Printf(PRINT_LEVEL_LOG, "enter enginner mode!!!\r\n");
					m_log("enter enginner mode!!!\r\n");
					gEnginnerModeFlag = 1;
					Debug_Printf(PRINT_LEVEL_LOG, "enter enginner mode!!!\r\n");
				}

				if(0x04 == receive_data[5])
				{
					//字段1s

					m_log("eth1-ios login!!!\r\n");
					m_printf("\nAPP_ETH login!\r\n");
					ios_login_flag = 1;
					Debug_Printf(PRINT_LEVEL_LOG, "ios login!!!\r\n");
					lwip_connect_ios = tcp_hendle;
				}
				uint8_t seqend[6]={0x42,0,0,0,0,0};//响应
				seqend[1]=receive_data[5];
//				uint8_t vin[17] = {0};
//				uint8_t iccid[25] = {0};
//			    unsigned int tmp_len = 17;
//			    cfg_get_para(CFG_ITEM_VIN, vin, &tmp_len);
//			    tmp_len = 25;
//			    cfg_get_para(CFG_ITEM_ICCID, iccid, &tmp_len);

//			    memcpy(&response[2], vin, 17);
//			    memcpy(&response[19], iccid, 20);
	//				BT_UART_SEND(seqend, 4);
//				Debug_Printf(PRINT_LEVEL_LOG,"!!do 0x 37!! \n\n\n");
				MyDLCUihFrameCreate(seqend, 6,10,TO_ETH);

				break;
			}
			case 0x45: /*阈值配置。回0x46*/
			{
				if(0x01 == receive_data[5]) //阈值下发
				{
					m_printf("\nrcv threshold_cfg-1:%02x %02x\r\n",receive_data[6],receive_data[7]);
					memcpy(threshold_cfg,&receive_data[6],2);

				}
				if(0x02 == receive_data[5]) //阈值下发
				{
					m_printf("\nrcv threshold_cfg-2:%02x %02x\r\n",receive_data[6],receive_data[7]);
					memcpy(&threshold_cfg[2],&receive_data[6],2);

				}
				if(0x03 == receive_data[5]) //阈值下发
				{
					m_printf("\nrcv threshold_cfg-3:%02x %02x\r\n",receive_data[6],receive_data[7]);
					memcpy(&threshold_cfg[4],&receive_data[6],2);

				}
				if(0x04 == receive_data[5]) //阈值下发
				{
					m_printf("\nrcv threshold_cfg-4:%02x %02x\r\n",receive_data[6],receive_data[7]);
					memcpy(&threshold_cfg[6],&receive_data[6],2);

				}
				if(0x05 == receive_data[5])  //阈值查询
				{
					uint8_t dataupload[1+1+8+4] = {0};
					dataupload[0] = 0x46;  //cmd
					dataupload[1] = 0x01;  //字段1
					memcpy(&dataupload[2],threshold_cfg, 8);  //字段2
					dataupload[8+2] = 0x00;  //4字节crc
					dataupload[8+3] = 0x00;
					dataupload[8+4] = 0x00;
					dataupload[8+5] = 0x00;
					MyDLCUihFrameCreate(dataupload, 14, 10, TO_ETH);//阈值查询响应
					MyDLCUihFrameCreate(dataupload, 14, 10, TO_ETH);//阈值查询响应
					m_printf("\nthreshold_cfg Report:\r\n");
					for(int i=0;i<8;i++)
					{
						m_printf("%02x ",threshold_cfg[i]);
					}
					m_printf("\r\n");
				}
				break;
			}
			case 0x47: /*白名单管理。回0x48*/
			{
				if(0x01 == receive_data[5])
				{
				}
				uint8_t seqmac[6+12*5]={0};//mac响应
				seqmac[0] = 0x48;
				seqmac[1] = 0x01;
				for(uint8_t i = 0;i<WHITELISTNUM;i++)
				{
					memcpy(&seqmac[2+i*12],&PamBuffer.Whitelist[i][1],12);
				}
				MyDLCUihFrameCreate(seqmac, (6+12*5),10,TO_ETH);
				break;
			}
			case 0x54: /*心跳交互。回0x55*/
			{
				RecvAppHeartBeat = xTaskGetTickCount();
				if(0x01 == receive_data[5])
				{
					lwip_connect_icc = tcp_hendle;
				}
				else if(0x02 == receive_data[5])
				{
					lwip_connect_ios = tcp_hendle;
				}
				if(0x01 == receive_data[6])//请求入网
				{
					m_printf("\ninline!\r\n");
					HTDM1310_CFUN(1);
				}
				if(0x02 == receive_data[6])//请求退网
				{
					m_printf("\noutline!\r\n");
					HTDM1310_CFUN(0);
				}
				if(0x03 == receive_data[6])//登录事件
				{
					if(at_info.cfun == 0)
					{
						APP_ETH_login_cunt++;
						if(APP_ETH_login_cunt>1)//
						{
							APP_ETH_login_cunt=0;
							APP_ETH_login_flag = 1;//表示登录了，此时cfun=1
						}
					}
				}
				uint8_t response[2+4+4+1+1+1+1]= {0};//{0x55,0x01,0,0,0,0};//心跳响应
			    response[0] = 0x55;
			    response[1] = 0x01;
			    response[2] = at_info.cfun;//cfun
			    response[3] = spp_connet_sta;//bt连接状态
			    response[4] = link_select;//焦点状态
			    response[5] = callstate;//通话状态
			    response[6] = linkchange_ctrl;//检点切换限制状态
			    response[7] = gReturnEcallToApp; //当前通话状态（未使用）
			    response[8] = sbox_cmgs_state; //sreg状态: 0-未执行; 1-执行中
			    response[9] = sbox_ota_flag; //ota状态: 0-未执行; 1-执行中
				MyDLCUihFrameCreate(response, (2+4+4+1+1+1+1), 10, TO_ETH);
				break;
			}
			case 0x56: /*链路切换控制交互。回0x57*/
			{

				link_select = receive_data[5];
				uint8_t req_link[7]={0};
				req_link[0] = 0x57;
				req_link[1] = 0x01;
				req_link[2] = link_select;
				MyDLCUihFrameCreate(req_link, 7,10,TO_ETH);
				MyDLCUihFrameCreate(req_link, 7,10,TO_ETH2);
				MyDLCUihFrameCreate(req_link, 7,10,1);
				m_log("eth1 set link_select%d\r\n", link_select);
				m_printf("eth set link_select%d\r\n", link_select);
				break;
			}
			case 0x50:
			{
				// if(0x01 == receive_data[5])
				// {
				// 	extern void req_ivi_eth_connect_stop();
				// 	req_ivi_eth_connect_stop();  //终止主动连接车机请求
				// }
			}
			case 0x60: /*版本号交互。回0x61*/
			{
//				receive_data[5];

				uint8_t response[2+17+20+11+11+20+30+4]= {0};

				uint8_t vin[17] = {0};
				uint8_t iccid[25] = {0};
				unsigned int tmp_len = 17;
				cfg_get_para(CFG_ITEM_VIN, vin, &tmp_len);
				tmp_len = 25;
				cfg_get_para(CFG_ITEM_ICCID, iccid, &tmp_len);

				response[0] = 0x61;
				response[1] = 0x01;
				memcpy(&response[2], vin, 17);
				memcpy(&response[19], iccid, 20);

				BOOT_VERSION version = {0};
    			ReadIntWorkFlash(&version,BOOT_VERSION_BASE,sizeof(BOOT_VERSION));
				memcpy(&response[39], version.minor_ver, 11);
				memcpy(&response[50], funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].mcu_minor_ver, 11);
				uint8_t tmp_version[30] = {0x00};
				tmp_len = 20;
				cfg_get_para(CFG_ITEM_BT_VERSION, tmp_version, &tmp_len);//蓝牙版本
				memcpy(&response[61], tmp_version, 20);
				tmp_len = 30;
				cfg_get_para(CFG_ITEM_TT_SW_VERSION, tmp_version, &tmp_len);//天通版本
				memcpy(&response[81], tmp_version, 30);
				MyDLCUihFrameCreate(response, (2+17+20+11+11+20 +30 +4), 10, TO_ETH);
				break;
			}
			case 0x62: /*链路切换控制交互。回0x63*/
			{
				linkchange_ctrl = receive_data[5];
				uint8_t response[2+1+4]= {0};
				response[0] = 0x63;
				response[1] = 0x01;
				response[2] = linkchange_ctrl;
				MyDLCUihFrameCreate(response, (2+1+4), 10, 1);
				MyDLCUihFrameCreate(response, (2+1+4), 10, TO_ETH);//发给两边
				MyDLCUihFrameCreate(response, (2+1+4), 10, TO_ETH2);//发给两边
				m_printf("eth set linkchange_ctrl%d\r\n", linkchange_ctrl);
				m_log("eth1 set linkchange_ctrl%d\r\n", linkchange_ctrl);
				break;
			}
			case 0x17: /*注网条件交互。回0x18*/
			{
				uint8_t response[2+2+4]= {0};
				response[0] = 0x18;
				response[1] = 0x01;
				response[2] = (char)GetSboxStatus(SBOX_ST_SIM);
				response[3] = (char)GetSboxStatus(SBOX_ST_TTANT);
				MyDLCUihFrameCreate(response, (2+2+4), 10, TO_ETH);
				break;
			}
			case 0x64: /*SIM激活状态交互。回0x65*/
			{
				SIM_reg_flag = receive_data[5];
				uint8_t response[2+4]= {0};
				response[0] = 0x65;
				response[1] = 0x01;
				MyDLCUihFrameCreate(response, (2+2+4), 10, TO_ETH);
				m_printf("eth1 set SIM_reg_flag%d\r\n", SIM_reg_flag);
				m_log("eth1 set SIM_reg_flag%d\r\n", SIM_reg_flag);
				break;
			}
			default:
				break;

		}
		ret = 1;
	}
	else
	{
		ret = 0;
	}
	return ret;
}

void ETH_status_handle(uint8_t * data, int len,int tcp_handle)
{
	if(scm_ota_start == 0)//天通ota
	{
		return;
	}
	if(eth_print_flage == 1)
    {
		Debug_Printf(PRINT_LEVEL_LOG,"\n------>ETH1[%d]:\r\n",len );
		uart_transmit_interface(5, data, len, 0xffff);
		m_printf("\r\n");
    }
	else if(eth_print_flage == 2)
	{
		m_printf("\n------>ETH1[%d]:\r\n",len );
		for(int i=0;i<len;i++)
		{
			{
				m_printf("%02x ",data[i]);
			}
		}
		m_printf("\n\n");
	}

	uint8_t cmd[512] = {0};
	memcpy(cmd, data, len);

	if(message_cnt == 0)
    {
    	message_cnt = 9;
    }
    else if(message_cnt < 9)
    {
    	message_cnt --;
    	m_log("%s", cmd);
    }

	if(((cmd[0] == 0xf9) && ((cmd[1]>>2) == 10)) || (mcu_recv == 1))
	{
		extern uint32_t scm_tx_cunt_dlc10;
		scm_tx_cunt_dlc10+=len;
		Dlc10RecvFromEth(cmd, len,tcp_handle);
	}
	else    //原始数据
	{
		uint8_t check0[3] = {0x41, 0x54, 0x44};  //ATD
		if(memcmp(&cmd[4], check0, sizeof(check0)) == 0)  //打电话
		{
			callstate = 1;
			app_ATDed = 1;//表示收到app的atd
			m_printf("\n**eth1 ATD call!!**\r\n");
			m_log("\n**eth1 ATD call!!**\r\n");
//			ATD_len = len;
//			memcpy(ATD_copy,&cmd[6],ATD_len);
//			atok_flag = 1;//开始进行ATD重发
//			at_log=0;
//			if(atdflag)
//			{
				//atdflag = 0;
				char mux_cmd[17] = "AT^VOICEMODE=1\r\n";
				UihFrameCreate(mux_cmd, 16);
				UihFrameCreate("AT^VOICEMODE?\r\n", sizeof("AT^VOICEMODE?\r\n"));
//			}
		}
		
		if(memcmp(&cmd[4], "AT+CHUP", strlen("AT+CHUP")) == 0)  //APP挂电话
		{
//			callstate = 0;
			m_printf("\n**eth1 call--down!!**\r\n");
			m_log("\n*eth1 call--down**\r\n");
		}

		if(memcmp(&cmd[4], "AT+CMGS", strlen("AT+CMGS")) == 0)
		{
			gSmsSendTime = xTaskGetTickCount();
			Debug_Printf(PRINT_LEVEL_LOG,"\n**ICC send sms!!**\r\n");
			m_log("\n**eth1 send sms!!**\r\n");
			message_cnt --;
//			m_log("%s\r\n", cmd);
			rcv_cmgs = 1;
			rcv_cmgs_reset();
		}
		else if(memcmp(&cmd[4], "AT+CFUN=1", strlen("AT+CFUN=1")) == 0)
		{
			m_log("APP AT+CFUN=1\r\n");
			m_printf("\n**APP AT+CFUN=1!!**\r\n");
			rcv_cfun = 1;
			rcv_cfun0 = 0;
		}
		else if(memcmp(&cmd[4], "AT+CFUN=0", strlen("AT+CFUN=0")) == 0)
		{
			m_log("APP AT+CFUN=0\r\n");
			m_printf("\n**APP AT+CFUN=0!!**\r\n");
			rcv_cfun = 1;
			rcv_cfun0 = 1;
		}
		else if(memcmp(&cmd[4], "AT+CMMS", strlen("AT+CMMS")) == 0)
		{
			m_log("APP AT+CMMS\r\n");
			m_printf("\n**APP AT+CMMS!**\r\n");
			APP_cmgs_flag = 1;
		}

//		if((PamBuffer.SinReg == 1) && (PamBuffer.TspReg==1))
//		{
//
//		}
//		else
//		{
//			if(((cmd[7]>>2) == 2)  ||  ((cmd[7]>>2) == 3))
//			{
//				Debug_Printf(PRINT_LEVEL_LOG,"\n no SinReg&TspReg,can not call& MSG !!\r\n");
//				return ;
//			}
//		}
		extern uint32_t scm_rx_cunt;
		extern uint32_t scm_tx_cunt;
		scm_tx_cunt+=len;

		if(SCM_START_FLAGE)
		{
#if SINGLE_LINK_FLAG
			if(link_select == 1)
#else
			if(((link_select == 1) &&(lwip_connect_icc == lwip_connect_tcp1))
					|| ((link_select == 3) && (lwip_connect_ios == lwip_connect_tcp1)))
#endif
			{
				if(tt_moudle_ota != 1)
				{
					SCM_UART_SEND(cmd, len);
				}
			}
		}
	}
}

uint8_t Dlc10RecvFromEth2(uint8_t *receive_data, int len,int tcp_hendle)
{
	uint8_t ret = 0;
	uint8_t cmd=0;//存交互中接收数据的cmd

#if 01 //debug
	if(5 == eth_print_flage ){
	Debug_Printf(PRINT_LEVEL_LOG,"\n***ETH2 DLC10_rcv[len%d]:\n", len);
	for(int i=0;i<len;i++)
	{
		{
			Debug_Printf(PRINT_LEVEL_LOG,"%02x ",receive_data[i]);
		}
	}
	Debug_Printf(PRINT_LEVEL_LOG,"\n\n");
	}
#endif

	//APP升级数据
//	if(big_bag_rcv == 1)
	if(0)
	{
		memcpy(&recv_uds_data[res_index], &receive_data[4], len);
		res_index += len;
		if(res_index < bagsize)
		{
			big_bag_get = 0;
		}
		else
		{
			big_bag_get = 1;
			big_bag_rcv = 0;
			cmd = recv_uds_data[0];
			res_index = 0;
		}
	}
	else
	{
		cmd = receive_data[4];
	}

	//判断是否自定义通道 -lsj
	if(((receive_data[0]==0xf9) && ((receive_data[1]>>2) == 10)) || (mcu_recv==1))
	{
		switch(cmd)
		{
			case 0x37: /*日志列表上传*/
			{
				uint8_t seq[2+40+4] = {0};//根据协议文档
				uint8_t file_num = 0;

				seq[0]=0x38;
				seq[1]=0x01;

				file_num = get_filenum();//当前文件数

				FILINFO info;
				for(int i = 0;i<file_num;i++)
				{
					f_stat(filenamelist[i+1], &info);

					uint32_t year,month,day;
					uint8_t hour,min,sec;
					year = ((info.fdate&0b1111111000000000) >> 9) + 1980;
					month = (info.fdate&0b111100000) >> 5;
					day = info.fdate&0b11111;

					hour = (info.ftime&0b1111100000000000) >> 11;
					min = (info.ftime&0b11111100000) >> 5;
					sec = (info.ftime&0b11111) << 1;

					snprintf(&seq[2], 40, "%s,%d-%d-%d %d:%d:%d\r\n", filenamelist[i+1],year,month,day,hour,min,sec);

					MyDLCUihFrameCreate(seq, 46, 10, TO_ETH2);
				}
				uint8_t seqend[6]={0x38,0x02,0,0,0,0};
				Debug_Printf(PRINT_LEVEL_LOG,"!!do 0x 37!! \n\n\n");
				MyDLCUihFrameCreate(seqend, 6, 10, TO_ETH2);
				break;
			}
			case 0x01: //CMD 0x01：日志导出查询（从->主）
			{
				if(0x01 == receive_data[5])//字段1// 0x01 请求导出
				{
					uint32_t logfilesize = 0;//日志文件大小
					char filepath[18];
					snprintf(filepath,18,"%s",(char const*)(&receive_data[15]));//字段2 文件名
					m_printf("\n***filepath:%s\r\n",filepath);

					FRESULT res;
					UINT   br;

					uint32_t logfile_num = 0; //文件数量
					uint32_t seq_num = 0; //文件序号
					logfile_num = getIntBy4Bytes(&receive_data[6]);
					seq_num = getIntBy4Bytes(&receive_data[10]);
					m_printf("\n***logfile_num:%d seq_num:%d\r\n",logfile_num,seq_num);
					if(logfile_num == 1)
					{
						res = f_sync(&fp);//同步当前缓存以专心上传文件
						if(res)
						{
							m_printf("f_sync    res = %d\r\n", res);
						}

						log_close();
					}

					res = f_open(&fp, filepath, FA_READ|FA_OPEN_EXISTING);
					if(res)
					{
						m_printf("f_open    res = %d\r\n", res);
						m_printf("false file path\r\n", res);
						return -1;
					}
					logfilesize = f_size(&fp);

					memset(recv_uds_data, 0, 4096);//用之前清
					res = f_read(&fp, recv_uds_data, logfilesize, &br);//先把文件读出来
					if(res)
					{
						m_printf("f_read    res = %d\r\n", res);
					}

					uint8_t log[12] = {0};//发响应报文
					log_querry_response.log_size   = logfilesize;
					log_querry_response.bag_len    = 1024;
					uint8_t log_bagnum = 0;
					if(log_querry_response.log_size % log_querry_response.bag_len == 0)
					{
						log_bagnum = log_querry_response.log_size / log_querry_response.bag_len;
					}
					else
					{
						log_bagnum = log_querry_response.log_size / log_querry_response.bag_len +1; //0+1
					}
					log_querry_response.log_bagnum = log_bagnum;

					log[0] = (log_querry_response.log_size >> 24) & 0xff ;
					log[1] = (log_querry_response.log_size >> 16) & 0xff ;
					log[2] = (log_querry_response.log_size >> 8) & 0xff ;
					log[3] = log_querry_response.log_size & 0xff ;
					log[4] = (log_querry_response.log_bagnum >> 24) & 0xff ;
					log[5] = (log_querry_response.log_bagnum >> 16) & 0xff ;
					log[6] = (log_querry_response.log_bagnum >> 8) & 0xff ;
					log[7] = log_querry_response.log_bagnum & 0xff ;
					log[8] = (log_querry_response.bag_len >> 24) & 0xff ;
					log[9] = (log_querry_response.bag_len >> 16) & 0xff ;
					log[10] = (log_querry_response.bag_len >> 8) & 0xff ;
					log[11] = log_querry_response.bag_len & 0xff ;

					uint8_t responsefream[17] = {0};
					responsefream[0] = 0x02;
					memcpy(&responsefream[1] , log ,12);
					responsefream[13] = 0x00;
					responsefream[14] = 0x00;
					responsefream[15] = 0x00;
					responsefream[16] = 0x00;
					MyDLCUihFrameCreate(responsefream, 17, 10, TO_ETH2);
					Debug_Printf(PRINT_LEVEL_LOG,"!!do 0x 01!! \n\n\n");
					res = f_close(&fp);
					if(res)
					{
						m_printf("f_close    res = %d\r\n", res);
					}

					if(logfile_num == seq_num)
					{
						m_printf("\n***log file upload end!***\r\n");
//						log_init();//最后一个文件读完，结束读文件状态，恢复到之前
						xTaskCreate(LoginitTask, "LoginitTask", configMINIMAL_STACK_SIZE * 2, NULL,(tskIDLE_PRIORITY + 2), &LoginitTask_Handle);
						vTaskDelay(1000UL);
					}
				}
				break;
			}
			case 0x03://APP响应，APP准备接收日志文件
			{
				if(0x01 == receive_data[5])
				{
					uint32_t logbagsize = 0;//本帧data len
					if(log_querry_response.log_bagnum>1)
					{
						logbagsize = log_querry_response.bag_len;
					}
					else
					{
						logbagsize = log_querry_response.log_size;
					}

//					app_log_data_buffer[0] = 0x04;
//
//					log_bag_num++;
//					app_log_data_buffer[1] = (log_bag_num >> 24) & 0xff ;
//					app_log_data_buffer[2] = (log_bag_num >> 16) & 0xff ;
//					app_log_data_buffer[3] = (log_bag_num >> 8) & 0xff ;
//					app_log_data_buffer[4] = log_bag_num & 0xff ;
//
//					app_log_data_buffer[5] = (logbagsize >> 24) & 0xff ;//本包长度
//					app_log_data_buffer[6] = (logbagsize >> 16) & 0xff ;
//					app_log_data_buffer[7] = (logbagsize >> 8) & 0xff ;
//					app_log_data_buffer[8] = logbagsize & 0xff ;
//
//					memcpy(&app_log_data_buffer[9], recv_uds_data, log_querry_response.bag_len);
//
//					app_log_data_buffer[logbagsize+9] = 0;
//					app_log_data_buffer[logbagsize+10] = 0;
//					app_log_data_buffer[logbagsize+11] = 0;
//					app_log_data_buffer[logbagsize+12] = 0;

//					MyDLCUihFrameCreate(app_log_data_buffer, (logbagsize + 13), 10, TO_ETH2);
					Debug_Printf(PRINT_LEVEL_LOG,"!!do 0x 03!! \n\n\n");
				}
				else if(0x02 == receive_data[5])//APP收0x02帧失败
				{
					Debug_Printf(PRINT_LEVEL_LOG,"-------------> ble protocol log message rcv error\r\n");
					memset(log_querry_response.log, 0, sizeof(log_querry_response));
					log_bag_num = 0;
				}
				break;
			}
			case 0x05://日志包响应
			{
				if(0x01 == receive_data[5])//字段1
				{
					uint32_t logbagsize = 0;//本帧data len
					if(log_querry_response.log_bagnum>1)
					{
						logbagsize = log_querry_response.bag_len;
					}
					else
					{
						logbagsize = log_querry_response.log_size;
					}

//					app_log_data_buffer[0] = 0x04;
					log_bag_num = getIntBy4Bytes(&receive_data[6]);//字段2
					if(log_bag_num >=  log_querry_response.log_bagnum)//分包总数
					{
						memset(log_querry_response.log,0,sizeof(log_querry_response));
						log_bag_num = 0;
						break;
					}
					else
					{
//						memcpy(&app_log_data_buffer[9],&recv_uds_data[log_bag_num * log_querry_response.bag_len],log_querry_response.bag_len);
					}

					log_bag_num++;
//					app_log_data_buffer[1] = (log_bag_num >> 24) & 0xff ;
//					app_log_data_buffer[2] = (log_bag_num >> 16) & 0xff ;
//					app_log_data_buffer[3] = (log_bag_num >> 8) & 0xff ;
//					app_log_data_buffer[4] = log_bag_num & 0xff ;

					if(log_bag_num >= log_querry_response.log_bagnum )
					{
						logbagsize = log_querry_response.log_size - log_querry_response.bag_len * (log_querry_response.log_bagnum - 1);
					}

//					app_log_data_buffer[5] = (logbagsize >> 24) & 0xff ;//本包长度
//					app_log_data_buffer[6] = (logbagsize >> 16) & 0xff ;
//					app_log_data_buffer[7] = (logbagsize >> 8) & 0xff ;
//					app_log_data_buffer[8] = logbagsize & 0xff ;
//
//					app_log_data_buffer[logbagsize+9] = 0;
//					app_log_data_buffer[logbagsize+10] = 0;
//					app_log_data_buffer[logbagsize+11] = 0;
//					app_log_data_buffer[logbagsize+12] = 0;
//					MyDLCUihFrameCreate(app_log_data_buffer, (logbagsize+13), 10, TO_ETH2);
				}
				else if(0x02 == receive_data[5])
				{
					//失败
					memset(log_querry_response.log, 0, sizeof(log_querry_response));
					log_bag_num = 0;
				}
				break;
			}
			case 0x12://蓝牙OTA操作请求
			{
				mcu_recv = 1;//标志进入OTA模式
				//本次升级相关管理信息存到全局变量ota_data中；
				ota_data.type = receive_data[5]; //ota类型
				Debug_Printf(PRINT_LEVEL_LOG,"\nfield-1:%02x\n", ota_data.type);
				ota_data.ver[0] = receive_data[6];
				ota_data.ver[1] = receive_data[7];
				ota_data.ver[2] = receive_data[8];
				ota_data.ver[3] = receive_data[9];
				Debug_Printf(PRINT_LEVEL_LOG,"\nfield-2:%02x %02x %02x %02x\n", ota_data.ver[0],ota_data.ver[1],ota_data.ver[2],ota_data.ver[3]);

				ota_data.size = getIntBy4Bytes(&receive_data[10]); //字段3-升级文件总大小
				Debug_Printf(PRINT_LEVEL_LOG,"\nfield-3[%d]:%02x %02x %02x %02x\n",ota_data.size, receive_data[10],receive_data[11],receive_data[12],receive_data[13]);

				ota_data.len = getIntBy4Bytes(&receive_data[14]);  //字段4-分包每包大小
				Debug_Printf(PRINT_LEVEL_LOG,"\nfield-4:%02x\n", ota_data.len);

				ota_data.bagnum = getIntBy4Bytes(&receive_data[18]); //分包后总包数
				Debug_Printf(PRINT_LEVEL_LOG,"\nfield-5[%d]:%02x %02x %02x %02x\n", ota_data.bagnum,receive_data[18],receive_data[19],receive_data[20],receive_data[21]);

				uint8_t data[6] = {0};

				data[1] = 0x01;//字段1
				data[0] = 0x13;//cmd
				MyDLCUihFrameCreate(data, sizeof(data), 10, TO_ETH2);

				if(0x01 == ota_data.type)//蓝牙升级文件接收
				{
//					flash_addr = BT_FLASH_BASE;
//					PamBuffer.sys_param.ble_update_size = 0;
//					write_workflash((uint8_t*)&PamBuffer,PARAM_FLASH_BASE,sizeof(Param_Info));
//					mcu_recv = 1;
				}
				else if(0x02 == ota_data.type)//mcu升级文件接收
				{
					flash_addr = CODE_FLASH_BASE;
					mcu_recv = 1;

					big_bag_rcv = 1;
				}
				else if(0x03 == ota_data.type)//模组升级文件接收
				{
					break;
				}
				else
				{
					break;
				}
				break;

			}
			case 0x14://0x14 接收来自APP的包
			{
				uint32_t bagnum = 0; //字段1-帧序号
				uint32_t len = 0; //字段2-本包长度
				uint8_t response[10] = {0};//响应帧数据

				//crc处理
				uint16_t crc32_rcv,crc32_local;
				crc32_rcv = recv_uds_data[ota_data.len +19 -3] + (recv_uds_data[ota_data.len +19- 4] << 8);
				crc32_local = GetCRC16(&recv_uds_data[4],ota_data.len+9);
				if(crc32_rcv != crc32_local)
				{
					Debug_Printf(PRINT_LEVEL_LOG,"receive data packet crc32 error = 0x%x 0x%x\r\n",crc32_rcv,crc32_local);
					ble_uart_recv = 0;
					mcu_recv = 0;
					return;
				}

				bagnum = getIntBy4Bytes(&recv_uds_data[5]);//字段1-帧序号
				len = getIntBy4Bytes(&recv_uds_data[9]);
				if(SpiFlash_bankcheck(flash_addr) == 1) //擦flash
				{
					if(clear_uds_workflash(flash_addr) == 1)
					{
						Debug_Printf(PRINT_LEVEL_LOG, "clear flash error, address = %x\r\n", flash_addr);
					}
				}
#if 0 //debug 打印要写flash的
				Debug_Printf(PRINT_LEVEL_LOG,"\n\n**!!!!!!!!!!!!!!!*writedata!!:\n");
				for(int i=0;i<1024;i++)
				{
					{
						Debug_Printf(PRINT_LEVEL_LOG,"%02x ",recv_uds_data[i+13]);
					}
				}
#endif
				if (write_updateflash(&recv_uds_data[13], flash_addr, 1024) == 1) //写flash
				{
#if 0 //debug 读刚写的东西
					memset(g_filecache,0,1024);//清缓存
					read_updateflash(g_filecache, flash_addr, 1024);
					Debug_Printf(PRINT_LEVEL_LOG,"\n\n***read_flash:\n");
					for(int i=0;i<1024;i++)
					{
						{
							Debug_Printf(PRINT_LEVEL_LOG,"%02x ",g_filecache[i]);
						}
					}
#endif
					flash_addr += 1024;

					response[0] = 0x15;//cmd
					response[1] = 0x01;//state
					memcpy(&response[2], &recv_uds_data[5], 4);
					MyDLCUihFrameCreate(response, sizeof(response), 10, TO_ETH2); //收包的应答 0x15 0x01

					big_bag_rcv = 1;//处理完毕，准备接收下一包
					memset(recv_uds_data, 0, 4096);//清缓存
				}//写flash完成

				if(bagnum == ota_data.bagnum )//接收完毕
				{
					mcu_recv = 0;

					response[0] = 0x16;//cmd
					response[1] = 0x01;//state
					memcpy(&response[2],&recv_uds_data[5],4);
					MyDLCUihFrameCreate(response, sizeof(response), 10, TO_ETH2); //
					m_printf("*************receive file ok!!*************\r\n");

					if(0x01 == ota_data.type)
					{
//						ble_ota_update(flash_addr);
						break;
					}
					else if(0x02 == ota_data.type)
					{
						PamBuffer.AppFileSize = ((bagnum-1)*1024+len);
						Debug_Printf(PRINT_LEVEL_LOG,"****save file size[%d]****\r\n ",PamBuffer.AppFileSize);
						PamBuffer.sys_param.bootparam = 0xAA55AA01;
						write_param();
						sys_sleep_ms(1000);

						read_param();
						Debug_Printf(PRINT_LEVEL_LOG,"****read back[%x] [%d]****\r\n ",PamBuffer.sys_param.bootparam,PamBuffer.AppFileSize);

						EcuResetFlag = true;
						break;
					}
				}
				break;
			}
			case 0x30: /*定位信息上报*/
			{
//				m_printf("\r\nGNSS report to app_ETH!\r\n");
				uint8_t dataupload[1+1+24+4] = {0};
				dataupload[0] = 0x31;  //cmd
				dataupload[1] = 0x01;  //字段1
				strncpy(&dataupload[2],gpsuploadnow,24);  //字段2
				dataupload[26] = 0x00;  //4字节crc
				dataupload[27] = 0x00;
				dataupload[28] = 0x00;
				dataupload[29] = 0x00;
				MyDLCUihFrameCreate(dataupload, 30, 10, TO_ETH2);
				m_printf("\r\nGNSS[%s] report to app_ETH!\r\n",&dataupload[2]);
				m_log("\r\nGNSS[%s] report to ETH1!\r\n",&dataupload[2]);
				break;
			}
			case 0x32: /*SOS*/
			{

//				if( (PamBuffer.SinReg == 1) && (PamBuffer.TspReg==1) )
//				{
//
//				}
//				else
//				{
//					Debug_Printf(PRINT_LEVEL_LOG,"\n no SinReg&TspReg,can not Ecall !!\r\n");
//					return ;
//				}

				if(0x01 == receive_data[5])
				{
					//0927 修改为此处只触发，给将命令和号码传给ecall就完了；
					msg_heard ecall_test = {0};
					ecall_test.type = MANUALECACLL;
					ecall_test.len = 0;
					xQueueSend(que_to_ECALL, &ecall_test, 1);
					m_printf("\r\nETH SOS!(0x32)\r\n");
					m_log("eth1 sos!!!\r\n");
					gReturnEcallToApp |= ECALL_SOS_KEY;
					/* 回应触发的电话号码和短信平台号码 */
//				    unsigned int tmp_len = 16;
//				    uint8_t sms_forward_num[16] = {0};
//				    uint8_t call_center[16] = {0};
//				    cfg_get_para(CFG_ITEM_SMS_FORWARD_NUM, sms_forward_num, &tmp_len);
//				    cfg_get_para(CFG_ITEM_CALL_CENTER_NUM, call_center, &tmp_len);


//				    uint8_t response[42+4] = {0};
//				    response[0] = 0x52;  //cmd
//				    response[1] = 0x01;  //类型
//				    memcpy(&response[2], call_center, 16);
//				    memset(&response[18], 0xff, 4);
//				    memcpy(&response[22], sms_forward_num, 16);
//				    memset(&response[38], 0xff, 4);
//
//				    MyDLCUihFrameCreate(response, 42+4, 10, TO_ETH2);
					uint8_t response[2+20+20+4]= {0};
					unsigned int len = 16;
					uint8_t default_num[20] = {0};
					memset(default_num, 0x20, 20);
					cfg_get_para(CFG_ITEM_SMS_FORWARD_NUM, defalut_sms_phone_number, &len);
					cfg_get_para(CFG_ITEM_CALL_CENTER_NUM, defalut_call_phone_number, &len);
					response[0] = 0x33;

					if(memcmp(default_num, defalut_call_phone_number, 16) == 0)
					{
						/* ecall 无效 */
						response[1] = 0x03;
					}
					else
					{
						response[1] = 0x01;
					}

					memcpy(&response[2], defalut_call_phone_number, 20);
					memcpy(&response[22], defalut_sms_phone_number, 20);

					MyDLCUihFrameCreate(response, (2+20+20+4), 10, TO_ETH2);
				}
				else if(0x02 == receive_data[5])
				{
					uint8_t response[2+20+20+4]= {0};
					unsigned int len = 16;
					cfg_get_para(CFG_ITEM_SMS_FORWARD_NUM, defalut_sms_phone_number, &len);
					cfg_get_para(CFG_ITEM_CALL_CENTER_NUM, defalut_call_phone_number, &len);
					response[0] = 0x33;
					response[1] = 0x02;
					memcpy(&response[2], defalut_call_phone_number, 20);
					memcpy(&response[22], defalut_sms_phone_number, 20);

					MyDLCUihFrameCreate(response, (2+20+20+4), 10, TO_ETH2);
				}

				break;
			}
			case 0x34: /*app-sbox接口-配置查询，上报*/
			{
				UpdateSboxStatus(SBOX_ST_SIMACTION, PamBuffer.SinReg);
				UpdateSboxStatus(SBOX_ST_TSPACTION, PamBuffer.TspReg);
				extern uint8_t checklink();
				if(checklink())
				{
					 UpdateSboxStatus(SBOX_ST_BTCONNECT, 2);
				}
				else
				{
					 UpdateSboxStatus(SBOX_ST_BTCONNECT, 0);
				}
				uint8_t dbgdata[SBOX_ST_MAX*2]={0};
				memcpy(dbgdata,sbox_status,SBOX_ST_MAX*2);

				uint8_t dataupload[1+1+SBOX_ST_MAX*2+4] = {0};
				dataupload[0] = 0x35;  //cmd
				dataupload[1] = 0x01;  //字段1
				memcpy(&dataupload[2],sbox_status,SBOX_ST_MAX*2);  //字段2
				dataupload[SBOX_ST_MAX*2+2] = 0x00;  //4字节crc
				dataupload[SBOX_ST_MAX*2+3] = 0x00;
				dataupload[SBOX_ST_MAX*2+4] = 0x00;
				dataupload[SBOX_ST_MAX*2+5] = 0x00;
				MyDLCUihFrameCreate(dataupload, 1+1+SBOX_ST_MAX*2+4, 10, TO_ETH2);
				break;
			}
			case 0x39: /*app连接认证*/
			{
				if(0x01 == receive_data[5])//车机绑定码  binding_code
				{
					authentication_mode = 1;//进入绑定验证模式
					m_printf("\neth!!!into authentication_mode!!!\r\n");
					m_log("into authentication_mode\r\n");
					memcpy(binding_code,&receive_data[6],6);
					Debug_Printf(PRINT_LEVEL_LOG,"\n car binding_code rcv:");
					for(uint8_t i=0;i<6;i++)
					{
						Debug_Printf(PRINT_LEVEL_LOG,"%02x ",binding_code[i]);
					}
					m_printf("\r\n");
					uint8_t seqend[6]={0x40,0x02,0,0,0,0};//响应车机app绑定码下发
					MyDLCUihFrameCreate(seqend, 6,10,TO_ETH2);
				}
				if(0x02 == receive_data[5])//手机正在输入绑定码
				{
					m_printf("\nphone code conmming...\r\n");
				}
				break;
			}
			case 0x41: /*app登录，回0x42*/
			{
				if(0x01 == receive_data[5])
				{
					m_printf("ICC login!!!\r\n");
					m_log("eth2-ICC login!!!\r\n");
					is_carbt_connected = 1;//车机连接标志
					if(authentication_mode == 1)
					{
						authentication_mode = 0;
					}
					lwip_connect_icc = tcp_hendle;

				}
				if(0x02 == receive_data[5])
				{
					m_printf("\n*****phone bt login*****\r\n");
				}
				if(0x03 == receive_data[5])
				{
					Debug_Printf(PRINT_LEVEL_LOG, "enter enginner mode!!!\r\n");
					m_log("enter enginner mode!!!\r\n");
					gEnginnerModeFlag = 1;
					Debug_Printf(PRINT_LEVEL_LOG, "enter enginner mode!!!\r\n");
				}
				if(0x04 == receive_data[5])
				{
					m_log("eth2-ios login!!!\r\n");
					ios_login_flag = 1;
					Debug_Printf(PRINT_LEVEL_LOG, "ios login!!!\r\n");
					lwip_connect_ios = tcp_hendle;
				}
				uint8_t seqend[6]={0x42,0,0,0,0,0};//响应
				seqend[1]=receive_data[5];
				MyDLCUihFrameCreate(seqend, 6,10,TO_ETH2);
				break;
			}

			case 0x45: /*阈值配置。回0x46*/
			{
				if(0x01 == receive_data[5]) //阈值下发
				{
					m_printf("\nrcv threshold_cfg-1:%02x %02x\r\n",receive_data[6],receive_data[7]);
					memcpy(threshold_cfg,&receive_data[6],2);

				}
				if(0x02 == receive_data[5]) //阈值下发
				{
					m_printf("\nrcv threshold_cfg-2:%02x %02x\r\n",receive_data[6],receive_data[7]);
					memcpy(&threshold_cfg[2],&receive_data[6],2);

				}
				if(0x03 == receive_data[5]) //阈值下发
				{
					m_printf("\nrcv threshold_cfg-3:%02x %02x\r\n",receive_data[6],receive_data[7]);
					memcpy(&threshold_cfg[4],&receive_data[6],2);

				}
				if(0x04 == receive_data[5]) //阈值下发
				{
					m_printf("\nrcv threshold_cfg-4:%02x %02x\r\n",receive_data[6],receive_data[7]);
					memcpy(&threshold_cfg[6],&receive_data[6],2);

				}
				if(0x05 == receive_data[5])  //阈值查询
				{
					uint8_t dataupload[1+1+8+4] = {0};
					dataupload[0] = 0x46;  //cmd
					dataupload[1] = 0x01;  //字段1
					memcpy(&dataupload[2],threshold_cfg, 8);  //字段2
					dataupload[8+2] = 0x00;  //4字节crc
					dataupload[8+3] = 0x00;
					dataupload[8+4] = 0x00;
					dataupload[8+5] = 0x00;
					MyDLCUihFrameCreate(dataupload, 14, 10, TO_ETH2);//阈值查询响应
					MyDLCUihFrameCreate(dataupload, 14, 10, TO_ETH2);//阈值查询响应
					m_printf("\nthreshold_cfg Report:\r\n");
					for(int i=0;i<8;i++)
					{
						m_printf("%02x ",threshold_cfg[i]);
					}
					m_printf("\r\n");
				}
				break;
			}
			case 0x47: /*白名单管理。回0x48*/
			{
				if(0x01 == receive_data[5])
				{
				}
				uint8_t seqmac[6+12*5]={0};//mac响应
				seqmac[0] = 0x48;
				seqmac[1] = 0x01;
				for(uint8_t i = 0;i<WHITELISTNUM;i++)
				{
					memcpy(&seqmac[2+i*12],&PamBuffer.Whitelist[i][1],12);
				}
				MyDLCUihFrameCreate(seqmac, (6+12*5),10,TO_ETH2);
				break;
			}
			case 0x54: /*心跳交互。回0x55*/
			{
				RecvAppHeartBeat = xTaskGetTickCount();
				if(0x01 == receive_data[5])
				{
					lwip_connect_icc = tcp_hendle;
				}
				else if(0x02 == receive_data[5])
				{
					lwip_connect_ios = tcp_hendle;
				}

				if(0x01 == receive_data[6])//请求入网
				{
					m_printf("\ninline!\r\n");
					HTDM1310_CFUN(1);
				}
				if(0x02 == receive_data[6])//请求退网
				{
					m_printf("\noutline!\r\n");
					HTDM1310_CFUN(0);
				}
				if(0x03 == receive_data[6])//登录事件
				{
//					m_printf("\nAPP_ETH login!\r\n");
					if(at_info.cfun == 0)
					{
						APP_ETH_login_cunt++;
						if(APP_ETH_login_cunt>1)//
						{
							APP_ETH_login_cunt=0;
							APP_ETH_login_flag = 1;//表示登录了，此时cfun=1
//							m_printf("\nAPP_ETH login --> do AT+CFUN=1!\r\n");
//							HTDM1310_CFUN(1);//打开cfun
						}
					}
				}

				uint8_t response[2+4+4+1+1+1+1]= {0};//{0x55,0x01,0,0,0,0};//心跳响应

//				uint8_t vin[17] = {0};
//				uint8_t iccid[25] = {0};
//			    unsigned int tmp_len = 17;
//			    cfg_get_para(CFG_ITEM_VIN, vin, &tmp_len);
//			    tmp_len = 25;
//			    cfg_get_para(CFG_ITEM_ICCID, iccid, &tmp_len);

				response[0] = 0x55;
				response[1] = 0x01;
//			    memcpy(&response[2], vin, 17);
//			    memcpy(&response[19], iccid, 20);
	//				BT_UART_SEND(seqend, 4);
//				Debug_Printf(PRINT_LEVEL_LOG,"!!do 0x 37!! \n\n\n");
				response[2] = at_info.cfun;//cfun
				response[3] = spp_connet_sta;//bt连接状态
				response[4] = link_select;//焦点状态
				response[5] = callstate;//通话状态
				response[6] = linkchange_ctrl;//检点切换限制状态
				response[7] = gReturnEcallToApp; //当前通话状态（未使用）
				response[8] = sbox_cmgs_state; //sreg状态: 0-未执行; 1-执行中
				response[9] = sbox_ota_flag; //ota状态: 0-未执行; 1-执行中
				MyDLCUihFrameCreate(response, (2+4+4+1+1+1+1), 10, TO_ETH2);

				break;
			}
			case 0x56: /*链路切换控制交互。回0x57*/
			{

				link_select = receive_data[5];
				uint8_t req_link[7]={0};
				req_link[0] = 0x57;
				req_link[1] = 0x01;
				req_link[2] = link_select;
				MyDLCUihFrameCreate(req_link, 7,10,TO_ETH);
				MyDLCUihFrameCreate(req_link, 7,10,TO_ETH2);
				MyDLCUihFrameCreate(req_link, 7,10,1);
				m_log("eth2 set link_select%d\r\n", link_select);
				m_printf("eth set link_select%d\r\n", link_select);
				break;
			}
			case 0x50:
			{
				// if(0x01 == receive_data[5])
				// {
				// 	extern void req_ivi_eth_connect_stop();
				// 	req_ivi_eth_connect_stop();  //终止主动连接车机请求
				// }
			}
			case 0x60: /*版本号交互。回0x61*/
			{
//				receive_data[5];

				uint8_t response[2+17+20+11+11+20+30+4]= {0};

				uint8_t vin[17] = {0};
				uint8_t iccid[25] = {0};
				unsigned int tmp_len = 17;
				cfg_get_para(CFG_ITEM_VIN, vin, &tmp_len);
				tmp_len = 25;
				cfg_get_para(CFG_ITEM_ICCID, iccid, &tmp_len);

				response[0] = 0x61;
				response[1] = 0x01;
				memcpy(&response[2], vin, 17);
				memcpy(&response[19], iccid, 20);

				BOOT_VERSION version = {0};
    			ReadIntWorkFlash(&version,BOOT_VERSION_BASE,sizeof(BOOT_VERSION));
				memcpy(&response[39], version.minor_ver, 11);
				memcpy(&response[50], funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].mcu_minor_ver, 11);
				uint8_t tmp_version[30] = {0x00};
				tmp_len = 20;
				cfg_get_para(CFG_ITEM_BT_VERSION, tmp_version, &tmp_len);//蓝牙版本
				memcpy(&response[61], tmp_version, 20);
				tmp_len = 30;
				cfg_get_para(CFG_ITEM_TT_SW_VERSION, tmp_version, &tmp_len);//天通版本
				memcpy(&response[81], tmp_version, 30);
				MyDLCUihFrameCreate(response, (2+17+20+11+11+20 +30 +4), 10, TO_ETH2);
				break;
			}
			case 0x62: /*链路切换锁。回0x63*/
			{
				linkchange_ctrl = receive_data[5];
				uint8_t response[2+1+4]= {0};
				response[0] = 0x63;
				response[1] = 0x01;
				response[2] = linkchange_ctrl;
				MyDLCUihFrameCreate(response, (2+1+4), 10, 1);
				MyDLCUihFrameCreate(response, (2+1+4), 10, TO_ETH);//发给两边
				MyDLCUihFrameCreate(response, (2+1+4), 10, TO_ETH2);//发给两边
				m_printf("eth2 set linkchange_ctrl%d\r\n", linkchange_ctrl);
				m_log("eth2 set linkchange_ctrl%d\r\n", linkchange_ctrl);

				break;
			}
			case 0x17: /*注网条件交互。回0x18*/
			{
				uint8_t response[2+2+4]= {0};
				response[0] = 0x18;
				response[1] = 0x01;
				response[2] = (char)GetSboxStatus(SBOX_ST_SIM);
				response[3] = (char)GetSboxStatus(SBOX_ST_TTANT);
				MyDLCUihFrameCreate(response, (2+2+4), 10, TO_ETH2);
				break;
			}
			case 0x64: /*SIM激活状态交互。回0x65*/
			{
				SIM_reg_flag = receive_data[5];
				uint8_t response[2+4]= {0};
				response[0] = 0x65;
				response[1] = 0x01;
				MyDLCUihFrameCreate(response, (2+2+4), 10, TO_ETH2);
				m_printf("eth2 set SIM_reg_flag%d\r\n", SIM_reg_flag);
				m_log("eth2 set SIM_reg_flag%d\r\n", SIM_reg_flag);
				break;
			}
			default:
				break;

		}
		ret = 1;
	}
	else
	{
		ret = 0;
	}
	return ret;
}

void ETH2_status_handle(uint8_t * data, int len,int tcp_handle)
{
	if(scm_ota_start == 0)//天通ota
	{
		return;
	}
	if(eth_print_flage == 1)
    {
		Debug_Printf(PRINT_LEVEL_LOG,"\n------>ETH2[%d]:\r\n",len );
		uart_transmit_interface(5, data, len, 0xffff);
		m_printf("\r\n");
    }
	else if(eth_print_flage == 2)
	{
		m_printf("\n------>ETH2[%d]:\r\n",len );
		for(int i=0;i<len;i++)
		{
			{
				m_printf("%02x ",data[i]);
			}
		}
		m_printf("\n\n");
	}

	uint8_t cmd[512] = {0};
	memcpy(cmd, data, len);

	if(message_cnt == 0)
    {
    	message_cnt = 9;
    }
    else if(message_cnt < 9)
    {
    	message_cnt --;
    	m_log("%s", cmd);
    }

	if(((cmd[0] == 0xf9) && ((cmd[1]>>2) == 10)) || (mcu_recv == 1))
	{
		extern uint32_t scm_tx_cunt_dlc10;
		scm_tx_cunt_dlc10+=len;
		Dlc10RecvFromEth2(cmd, len,tcp_handle);
	}
	else    //原始数据
	{
		uint8_t check0[3] = {0x41, 0x54, 0x44};  //ATD
		if(memcmp(&cmd[4], check0, sizeof(check0)) == 0)  //打电话
		{
			callstate = 1;
			app_ATDed = 1;//表示收到app的atd
			m_printf("\n**eth2 ATD call!!**\r\n");
			m_log("\n**eth2 ATD call!!**\r\n");
//			ATD_len = len;
//			memcpy(ATD_copy,&cmd[6],ATD_len);
//			atok_flag = 1;//开始进行ATD重发
//			at_log=0;
//			if(atdflag)
//			{
				//atdflag = 0;
				char mux_cmd[17] = "AT^VOICEMODE=1\r\n";
				UihFrameCreate(mux_cmd, 16);
				UihFrameCreate("AT^VOICEMODE?\r\n", sizeof("AT^VOICEMODE?\r\n"));
//			}
		}

		if(memcmp(&cmd[4], "AT+CHUP", strlen("AT+CHUP")) == 0)  //APP挂电话
		{
//			callstate = 0;
			m_printf("\n**eth2 call--down!!**\r\n");
			m_log("\n**eth2 call--down!!**\r\n");
		}

		if(memcmp(&cmd[4], "AT+CMGS", strlen("AT+CMGS")) == 0)
		{
			gSmsSendTime = xTaskGetTickCount();
			Debug_Printf(PRINT_LEVEL_LOG,"\n**IOS send sms!!**\r\n");
			m_log("\n**eth2 send sms!!**\r\n");
			message_cnt --;
//			m_log("%s\r\n", cmd);
			rcv_cmgs = 1;
			rcv_cmgs_reset();
		}
		else if(memcmp(&cmd[4], "AT+CFUN=1", strlen("AT+CFUN=1")) == 0)
		{
			m_log("APP AT+CFUN=1\r\n");
			m_printf("\n**APP AT+CFUN=1!!**\r\n");
			rcv_cfun = 1;
			rcv_cfun0 = 0;
		}
		else if(memcmp(&cmd[4], "AT+CFUN=0", strlen("AT+CFUN=0")) == 0)
		{
			m_log("APP AT+CFUN=0\r\n");
			m_printf("\n**APP AT+CFUN=0!!**\r\n");
			rcv_cfun = 1;
			rcv_cfun0 = 1;
		}
		else if(memcmp(&cmd[4], "AT+CMMS", strlen("AT+CMMS")) == 0)
		{
			m_log("APP AT+CMMS\r\n");
			m_printf("\n**APP AT+CMMS!**\r\n");
			APP_cmgs_flag = 1;
		}


		extern uint32_t scm_rx_cunt;
		extern uint32_t scm_tx_cunt;
		scm_tx_cunt+=len;

		if(SCM_START_FLAGE)
		{
			if(((link_select == 1) &&(lwip_connect_icc == lwip_connect_tcp2))
				|| ((link_select == 3) && (lwip_connect_ios == lwip_connect_tcp2)))
			{
				if(tt_moudle_ota != 1)
				{
					SCM_UART_SEND(cmd, len);
				}
			}
		}
	}
}

