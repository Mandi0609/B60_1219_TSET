#include "global.h"
#include "sbox_driver.h"


#include "./interface/uart/uart_interface.h"
#include "./midware/dbg/dbg.h"
#include "./interface/rtc/rtc_interface.h"
#include "./midware/wdg/wdg.h"
#include "./midware/exflash/exflash.h"
#include "./midware/flash/flash.h"

#include "./midware/can/can.h"
#include "../midware/pm/power.h"
#include "../app/tboxcan/can_nm_autosar.h"
#include "./midware/hse/HseTest.h"
#include "candbc_set.h"
#include "./midware/adc/adc.h"
#include "./midware/cfg/cfg_api.h"
#include "./midware/eth/eth.h"
#include "../interface/gpio/gpio_interface.h"
#include "global.h"
#include "./midware/funcfg/funcfg.h"




//#include "./midware/dbg/dbg.h"

uint8_t ucHeap[RTOS_HEAP_SIZE_BLOCK1];
__attribute__ ((section(".my_shared"))) uint8_t ucHeap2[RTOS_HEAP_SIZE_BLOCK2];
//__attribute__ ((section(".my_heap"))) uint8_t ucHeap3[RTOS_HEAP_SIZE_BLOCK3];
HeapRegion_t xHeapRegions[] =
{
	{ ( uint8_t * )ucHeap, RTOS_HEAP_SIZE_BLOCK1 },
    { ( uint8_t * )ucHeap2, RTOS_HEAP_SIZE_BLOCK2 },
//	{ ( uint8_t * )ucHeap3, RTOS_HEAP_SIZE_BLOCK3 },
    { NULL, 0 }
};


C40_Ip_StatusType C40_Ip_Status ;
C40_Ip_VirtualSectorsType vSector ;
int sys_start_time;

TaskHandle_t InitTask_Handle = NULL;
TaskHandle_t HSETask_Handle = NULL;
extern void log_init();
extern void fatfs_init();
extern void log_systeminit();
uint8_t AllIsOk_GoToUpdateBoot = 0;
extern uint8_t g_sleep_flag;


void HSE_Task(void *pvParameters)
{
   hse_init();
   hse_demo();

   while(1)
   {
   	vTaskDelete(HSETask_Handle);
   }
}

/**
 * @brief FakeSwitchPart()                 
 * @param null
 *
 * @return null
 *     -<em>false</em> fail
 *     -<em>true</em> succeed
 */
extern int copytoboot(int update_retry);
extern void BackupCopy();
extern void getwakeup_once();
void FakeSwitchPart()
{
    // uint8_t ReqSwitchPart[8] = {0};               //          
	// FLASH_READ(0x1000A000, 8, ReqSwitchPart);
	// if(ReqSwitchPart[0] == 0xA2)           //                          A                                    B
	// {
	// 	Flash_SE(0x1000A000);

	// 	uint8_t data[8] = {0};
	// 	Flash_WriteBufferDirect(data, 0x10002000, 8);

	//     uint8_t CurrentPart = 0;
	//     uint8_t CurrentPartLen = 1;
	//     cfg_get_para(CFG_ITEM_CURRENT_PART, &CurrentPart, &CurrentPartLen);

	//     if(CurrentPart == 0x41)
	//     {
	// 	    uint8_t TmpCurrentPart = 0x42;
	// 	    cfg_set_para(CFG_ITEM_CURRENT_PART, &TmpCurrentPart, 1);
	//     }
	//     else if(CurrentPart == 0x42)
	//     {
	// 	    uint8_t TmpCurrentPart = 0x41;
	//   	    cfg_set_para(CFG_ITEM_CURRENT_PART, &TmpCurrentPart, 1);
	//     }

	//     Debug_Printf(PRINT_LEVEL_LOG,"Switch part Ok.\r\n");
	// }

#if 1 //boot update
//    AllIsOk_GoToUpdateBoot = 1;
//    PamBuffer.BootValid = 0x01;

	if(PamBuffer.BootValid == 0x01 || PamBuffer.BootValid == 0x02 /*&& AllIsOk_GoToUpdateBoot*/)
	{
		Debug_Printf(PRINT_LEVEL_LOG,"\r\n\r\nupdate copy boot start. %d\r\n", xTaskGetTickCount());
		if(memcmp(PamBuffer.BootHash256, PamBuffer.BootLastHash256, 32))
		{
			Debug_Printf(PRINT_LEVEL_LOG,"BootHash256 diff.\r\n");
			vTaskDelay(1000UL);
			PamBuffer.BootValid = 0x02;
			// copytoboot();

			memcpy(PamBuffer.BootLastHash256, PamBuffer.BootHash256, 32);
			write_param();
		}
		else
		{
			Debug_Printf(PRINT_LEVEL_LOG,"BootHash256 same.\r\n");
			PamBuffer.BootValid = 0x03;   //APP           03; 01      ; 00      ;02        
			write_param();
		}
		Debug_Printf(PRINT_LEVEL_LOG,"update copy boot end. %d\r\n\r\n", xTaskGetTickCount());

		// AllIsOk_GoToUpdateBoot = 0;
	}
#endif
}
void GmacIf_RxNotification();
void GmacIf_TxNotification();

void SENDBT_Task(void* pvParameters);

void InitSystem_Entry(void *pvParameters)
{
	
//	vTaskDelay(1000);
//	PowerInit();

	debuguart_init();

	InitQueue();
	/* initializes Semaphore */
	InitSemaphore();
	SpiFlash_Init();
	cfg_init_para();
	ConfigCode_Init();  //          
	xTaskCreate(CANFD_Task, "CANFDTask", configMINIMAL_STACK_SIZE*2, NULL, (tskIDLE_PRIORITY + 2), NULL);
	xTaskCreate(CAN_NM_task, "CAN_NM_task", configMINIMAL_STACK_SIZE*2, NULL, (tskIDLE_PRIORITY + 2), NULL);   //            
	
	//SpiFlash_Init();
	vTaskDelay(20UL);
	InitParamBuf();

	sys_start_time = xTaskGetTickCount();

	xTaskCreate(Shell_Task, "ShellTask", configMINIMAL_STACK_SIZE * 4, NULL, (tskIDLE_PRIORITY + 2), NULL);
    xTaskCreate(Ble_Task, "BTTask", configMINIMAL_STACK_SIZE*3, NULL, (tskIDLE_PRIORITY + 2), NULL);
    xTaskCreate(SCM300B_Task, "SCM300BTask", configMINIMAL_STACK_SIZE*2, NULL, (tskIDLE_PRIORITY + 2), NULL);
//    xTaskCreate(GNSS_Task, "GNSSTask", configMINIMAL_STACK_SIZE*3, NULL, (tskIDLE_PRIORITY + 2), NULL);
    xTaskCreate(PM_Task, "PowerManagerTask", configMINIMAL_STACK_SIZE, NULL, (tskIDLE_PRIORITY + 2), NULL);
    xTaskCreate(SENDBT_Task, "SENDBT_Task", configMINIMAL_STACK_SIZE*2, NULL, (tskIDLE_PRIORITY + 2), NULL);

    xTaskCreate(ECALL_Task, "ECALLTask", configMINIMAL_STACK_SIZE*3, NULL, (tskIDLE_PRIORITY + 2), NULL);
    xTaskCreate(UDS_Task, "UDSTask", configMINIMAL_STACK_SIZE*4, NULL, (tskIDLE_PRIORITY + 2), NULL);

//    Siul2_Dio_Ip_WritePin(PHY_RST_PORT,PHY_RST_PIN,1);
//    Power_Ip_SetMode(&Power_Ip_aModeConfigPB[2]);
//    IntCtrl_Ip_InstallHandler(EMAC_1_IRQn, GMAC0_CH_TX_IRQHandler, NULL_PTR);
//    	IntCtrl_Ip_SetPriority(EMAC_1_IRQn, 8);
//    	IntCtrl_Ip_EnableIrq(EMAC_1_IRQn);
//    	IntCtrl_Ip_InstallHandler(EMAC_2_IRQn, GMAC0_CH_RX_IRQHandler, NULL_PTR);
//    	IntCtrl_Ip_SetPriority(EMAC_2_IRQn, 7);
//    	IntCtrl_Ip_EnableIrq(EMAC_2_IRQn);
//    	IntCtrl_Ip_InstallHandler(EMAC_0_IRQn, GMAC0_Common_IRQHandler, NULL_PTR);
//    	IntCtrl_Ip_SetPriority(EMAC_0_IRQn, 6);
//    	IntCtrl_Ip_EnableIrq(EMAC_0_IRQn);
//    	Eth_T_EnableIRQs();
//
//    	/* Initialize Os Interface */
//    		OsIf_Init(NULL_PTR);
//    		IP_DCM_GPR->DCMRWF1 |= 0x80;
//    	/* Initialize and enable the GMAC module */
//    	Gmac_Ip_Init(INST_GMAC_0, &Gmac_0_ConfigPB);
//    	Gmac_Ip_EnableMDIO(0, FALSE, 100000000UL);
//
//
//    	//vlan config
//    	{
//    		Gmac_Ip_VlanConfigType gmac_0_vlanConfig = {
//    				/* .enDoubleVlan = */ TRUE,
//    				/* .enSvlan = */ TRUE,
//    				/* .outerVlanIns = */ GMAC_VLAN_TAG_INSERTION,
//    				/* .innerVlanIns = */ GMAC_VLAN_TAG_DELETION,
//    				/* .outerVlanStrip = */ GMAC_VLAN_TAG_STRIP_IF_FILTER_PASS,
//    				/* .innerVlanStrip = */ GMAC_VLAN_TAG_STRIP_IF_FILTER_PASS,
//    		};
//
//    		Gmac_Ip_VlanRxFilterType gmac_0_vlanRxFilterConfig = {
//    		/* .enInnerVlanMatch = */ FALSE,
//    		/* .enSvlanMatch = */ FALSE,
//    		/* .disVlanTypeMatch = */ FALSE,
//    		/* .enInverseMatch = */ FALSE,
//    		/* .en12bitMatch = */ TRUE,
//    		};
//    		/* Enable VLAN tag processing. */
//    		Gmac_Ip_EnableVlan(INST_GMAC_0, &gmac_0_vlanConfig);
//    		/* Set the outer VLAN tag to inserted for each transmitted packet (a different tag is inserted
//    		depending on the used transmission ring). */
//    		Gmac_Ip_SetTxOuterVlanTagForInsertion(INST_GMAC_0, 0U, GMAC_VLAN_TYPE_C_VLAN, 0x2U);
//    		/* Set the inner VLAN tag to be replaced for each transmitted packet. */
//    		Gmac_Ip_SetTxOuterVlanTagForReplacement(INST_GMAC_0, GMAC_VLAN_TYPE_S_VLAN, 0x2U);
//    		/* Enable VLAN tag Rx filters. */
//    		Gmac_Ip_SetVlanTagRxFilter(INST_GMAC_0, TRUE, &gmac_0_vlanRxFilterConfig);
//    		/* Add different VLAN tags to the perfect filters. */
//    //		Gmac_Ip_AddVlanTagToRxFilter(INST_GMAC_0, 0U, 0x6003U);
//    //		Gmac_Ip_AddVlanTagToRxFilter(INST_GMAC_0, 1U, 0x6001U);
//    		Gmac_Ip_AddVlanTagToRxFilter(INST_GMAC_0, 2U, 0x2U);
//
//    		/* Add VLAN tags to the hash table for group filtering. */
//    		Gmac_Ip_AddVlanTagToHashTable(INST_GMAC_0, 0x2U);
//    	}
//
//
//
//    	/* Initialize Ethernet Phy */
//    	test_phy_init();


    xTaskCreate(mainLoopTask, "mainloop", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1, NULL);
     xTaskCreate(lwip_Task, "lwipTask", configMINIMAL_STACK_SIZE*4, NULL, tskIDLE_PRIORITY + 2, NULL);
     xTaskCreate(sms_reg_Task, "sms_reg_Task", configMINIMAL_STACK_SIZE*2, NULL, tskIDLE_PRIORITY + 2, NULL);
//    xTaskCreate(can_busoff, "BusOffTask", configMINIMAL_STACK_SIZE, NULL, (tskIDLE_PRIORITY + 2), NULL);
	// xTaskCreate(HSE_Task, "HSETask", configMINIMAL_STACK_SIZE, NULL, (tskIDLE_PRIORITY + 1), &HSETask_Handle);
    vTaskPrioritySet(InitTask_Handle, (tskIDLE_PRIORITY + 1));
//	while (check_vin_status() != VIN_STATUS_OK)
//	{
//        vTaskDelay(100UL);
//	}

//	IntCtrl_Ip_EnableIrq(HSE_MU0_RX_IRQn);
//	IntCtrl_Ip_EnableIrq(HSE_MU0_ORED_IRQn);
//	IntCtrl_Ip_SetPriority(HSE_MU0_RX_IRQn,1);
//	IntCtrl_Ip_SetPriority(HSE_MU0_ORED_IRQn,1);
//	hse_init();
//	hse_demo();
    fatfs_init();
    log_init();
    log_systeminit();
//	hse_init();
//	hse_demo();

    BackUp_Info BackUp = {0};
	BackUp_read(&BackUp);       //        
	Debug_Printf(PRINT_LEVEL_LOG,"Back up = %x (A5:roll-back)\r\n", BackUp.info);
	Debug_Printf(PRINT_LEVEL_LOG,"Appvalid(%d) BootValid(%d)\r\n", PamBuffer.Appvalid, PamBuffer.BootValid);
	
	PamBuffer.Appvalid = 0x04;//app        

	if(PamBuffer.ScmValid == 0x0A)
	{
		/*
		 * 0x0A                          1
		 */
		PamBuffer.ScmValid = 0x0B;
	}

	if(PamBuffer.Btvalid == 0x0A)
	{
		/*
		 * 0x0A                          1
		 */
		PamBuffer.Btvalid = 0x0B;
	}

	if(BackUp.info >= 0xA5 && BackUp.info <= 0xA8)
	{
		if (PamBuffer.upgrade_event.fail_code == writeapp_destroy)//        app            
		{
			Debug_Printf(PRINT_LEVEL_LOG,"\r\n\r\nupdate success,clear back up flag\r\n\r\n");
			//m_log("\r\n\r\nupdate success,clear back up flag\r\n\r\n");
			PamBuffer.upgrade_event.fail_code = 0;
			write_param();
		}
		else
		{
			//
		}
	}
	// else if (BackUp.info > 0xA8)
	// {
	// }

	if (PamBuffer.upgrade_event.fail_code)
	{
		Debug_Printf(PRINT_LEVEL_LOG,"\r\n\r\nupdate fail,reason[0x%02x],time[%d-%d-%d %d:%d:%d]\r\n\r\n",PamBuffer.upgrade_event.fail_code,
                PamBuffer.upgrade_event.tm.tm_year, PamBuffer.upgrade_event.tm.tm_mon, PamBuffer.upgrade_event.tm.tm_mday, 
				PamBuffer.upgrade_event.tm.tm_hour, PamBuffer.upgrade_event.tm.tm_min, PamBuffer.upgrade_event.tm.tm_sec);
		// m_log("\r\n\r\nupdate fail,reason[0x%02x],time[%d-%d-%d %d:%d:%d]\r\n\r\n",PamBuffer.upgrade_event.fail_code,
        //         PamBuffer.upgrade_event.tm.tm_year, PamBuffer.upgrade_event.tm.tm_mon, PamBuffer.upgrade_event.tm.tm_mday, 
		// 		PamBuffer.upgrade_event.tm.tm_hour, PamBuffer.upgrade_event.tm.tm_min, PamBuffer.upgrade_event.tm.tm_sec);
		memset(&PamBuffer.upgrade_event,0,sizeof(PamBuffer.upgrade_event));
		write_param();
	}
	
    //FakeSwitchPart();
	Debug_Printf(PRINT_LEVEL_LOG,"mcu_version:%s %s\r\n",funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].ecu_soft_ver,
			funconfig_Vehtype_table[Function_Configuration_ptr()->veh_info_index].mcu_minor_ver);

	AUTO_PART_Info AutoPart = {0};
	AutoPart_read(&AutoPart);
	if(AutoPart.cnt != 0)
	{
		AutoPart.info = 0;
		AutoPart.cnt = 0;
		AutoPart_write(&AutoPart);
	}

	vTaskDelete(InitTask_Handle);
}

void time_delay(uint32_t time)
{
	volatile  uint32_t Ftime = 0x1000*time;
	while(Ftime--){}
}
int main(void)
{
	extern void dcache_deinit();
	dcache_deinit();
	C40_Ip_Status = C40_Ip_Init(&C40_Ip_InitCfg);
	while(C40_IP_STATUS_SUCCESS != C40_Ip_Status);
	
	/* Set RMII configuration for EMAC in DCM module */
//	IP_DCM_GPR->DCMRWF1 = (IP_DCM_GPR->DCMRWF1 & ~DCM_GPR_DCMRWF1_MAC_CONF_SEL_MASK) | DCM_GPR_DCMRWF1_MAC_CONF_SEL(0U);

	/* Initialize all pins using the Port driver */
	    Siul2_Port_Ip_PortStatusType Status_Init_Port = SIUL2_PORT_ERROR;
	    Status_Init_Port = Siul2_Port_Ip_Init(NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals, g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals);
	    Siul2_Dio_Ip_WritePin(PHY_RST_PORT,PHY_RST_PIN,1);
	    toggle_gpio_output(WDI_PORT,WDI_PIN);
	    time_delay(1000);
    /* Initialize Clock */
    Clock_Ip_Init(Clock_Ip_aClockConfig);

    /*        PMC,                 */
	Power_Ip_Init(&Power_Ip_HwIPsConfigPB);
//	Power_Ip_SetMode(&Power_Ip_aModeConfigPB[0]);

    /*           API                           */
    Rtc_Ip_DisableInterrupt(RTC_INST, RTC_IP_API_INTERRUPT);


    getwakeup_once();

PowerCtrlX(V3V3_EN,ON);
	/*                */
	IntCtrl_Ip_Init(&IntCtrlConfig_0);

//	IntCtrl_Ip_InstallHandler(EMAC_1_IRQn, GMAC0_CH_TX_IRQHandler, NULL_PTR);
//	IntCtrl_Ip_SetPriority(EMAC_1_IRQn, 8);
//	IntCtrl_Ip_EnableIrq(EMAC_1_IRQn);
//
//	IntCtrl_Ip_InstallHandler(EMAC_2_IRQn, GMAC0_CH_RX_IRQHandler, NULL_PTR);
//	IntCtrl_Ip_SetPriority(EMAC_2_IRQn, 7);
//	IntCtrl_Ip_EnableIrq(EMAC_2_IRQn);
//
//	IntCtrl_Ip_InstallHandler(EMAC_0_IRQn, GMAC0_Common_IRQHandler, NULL_PTR);
//	IntCtrl_Ip_SetPriority(EMAC_0_IRQn, 6);
//	IntCtrl_Ip_EnableIrq(EMAC_0_IRQn);
//
//	Eth_T_EnableIRQs();
//
//	/* Initialize Os Interface */
//		OsIf_Init(NULL_PTR);
//
//	/* Initialize and enable the GMAC module */
//	Gmac_Ip_Init(INST_GMAC_0, &Gmac_0_ConfigPB);

	/* Initialize Ethernet Phy */
//	Eth_T_InitPhys();



//        IntCtrl_Ip_InstallHandler(HSE_MU0_RX_IRQn, &Mu_Ip_Mu0_OredRx_Isr, NULL_PTR);
//        IntCtrl_Ip_InstallHandler(HSE_MU0_ORED_IRQn, &Mu_Ip_Mu0_OredGP_Isr, NULL_PTR);
        //Hse_Ip_RegisterGenericCallback(0, 0xFFFFFFFFF, Hse_Mu0_GP_Callback);

//        IntCtrl_Ip_EnableIrq(HSE_MU0_RX_IRQn);
//        IntCtrl_Ip_EnableIrq(HSE_MU0_ORED_IRQn);
//    	IntCtrl_Ip_ConfigIrqRouting(&intRouteConfig);

	Rm_Init(NULL_PTR);

//        hse_init();

	/*       DMA */
	Dma_Ip_Init(&Dma_Ip_xDmaInitPB);
	/*       DMA     */
	IntCtrl_Ip_InstallHandler(DMATCD4_IRQn, Dma0_Ch4_IRQHandler, NULL_PTR);
	IntCtrl_Ip_EnableIrq(DMATCD4_IRQn);
	IntCtrl_Ip_InstallHandler(DMATCD5_IRQn, Dma0_Ch5_IRQHandler, NULL_PTR);
	IntCtrl_Ip_EnableIrq(DMATCD5_IRQn);

	IntCtrl_Ip_InstallHandler(DMATCD2_IRQn, Dma0_Ch2_IRQHandler, NULL_PTR);
	IntCtrl_Ip_EnableIrq(DMATCD2_IRQn);
	IntCtrl_Ip_InstallHandler(DMATCD3_IRQn, Dma0_Ch3_IRQHandler, NULL_PTR);
	IntCtrl_Ip_EnableIrq(DMATCD3_IRQn);
	

	    IntCtrl_Ip_InstallHandler(EMAC_1_IRQn, GMAC0_CH_TX_IRQHandler, NULL_PTR);
	    	IntCtrl_Ip_SetPriority(EMAC_1_IRQn, 8);
	    	IntCtrl_Ip_EnableIrq(EMAC_1_IRQn);
	    	IntCtrl_Ip_InstallHandler(EMAC_2_IRQn, GMAC0_CH_RX_IRQHandler, NULL_PTR);
	    	IntCtrl_Ip_SetPriority(EMAC_2_IRQn, 7);
	    	IntCtrl_Ip_EnableIrq(EMAC_2_IRQn);
	    	IntCtrl_Ip_InstallHandler(EMAC_0_IRQn, GMAC0_Common_IRQHandler, NULL_PTR);
	    	IntCtrl_Ip_SetPriority(EMAC_0_IRQn, 6);
	    	IntCtrl_Ip_EnableIrq(EMAC_0_IRQn);
	    	Eth_T_EnableIRQs();

	    	/* Initialize Os Interface */
	    		OsIf_Init(NULL_PTR);
	    		IP_DCM_GPR->DCMRWF1 |= 0x80;
	    	/* Initialize and enable the GMAC module */
	    	Gmac_Ip_Init(INST_GMAC_0, &Gmac_0_ConfigPB);
	    	Gmac_Ip_EnableMDIO(0, FALSE, 100000000UL);


	    	//vlan config
	    	{
	    		Gmac_Ip_VlanConfigType gmac_0_vlanConfig = {
	    				/* .enDoubleVlan = */ TRUE,
	    				/* .enSvlan = */ TRUE,
	    				/* .outerVlanIns = */ GMAC_VLAN_TAG_INSERTION,
	    				/* .innerVlanIns = */ GMAC_VLAN_TAG_DELETION,
	    				/* .outerVlanStrip = */ GMAC_VLAN_TAG_STRIP_IF_FILTER_PASS,
	    				/* .innerVlanStrip = */ GMAC_VLAN_TAG_STRIP_IF_FILTER_PASS,
	    		};

	     		Gmac_Ip_VlanRxFilterType gmac_0_vlanRxFilterConfig = {
	    		/* .enInnerVlanMatch = */ FALSE,
	    		/* .enSvlanMatch = */ FALSE,
	    		/* .disVlanTypeMatch = */ FALSE,
	    		/* .enInverseMatch = */ FALSE,
	    		/* .en12bitMatch = */ TRUE,
	    		};
	    		/* Enable VLAN tag processing. */
	    		Gmac_Ip_EnableVlan(INST_GMAC_0, &gmac_0_vlanConfig);
	    		/* Set the outer VLAN tag to inserted for each transmitted packet (a different tag is inserted
	    		depending on the used transmission ring). */
	    		Gmac_Ip_SetTxOuterVlanTagForInsertion(INST_GMAC_0, 0U, GMAC_VLAN_TYPE_C_VLAN, 0x2U);
	    		/* Set the inner VLAN tag to be replaced for each transmitted packet. */
	    		Gmac_Ip_SetTxOuterVlanTagForReplacement(INST_GMAC_0, GMAC_VLAN_TYPE_S_VLAN, 0x2U);
	    		/* Enable VLAN tag Rx filters. */
	    		Gmac_Ip_SetVlanTagRxFilter(INST_GMAC_0, TRUE, &gmac_0_vlanRxFilterConfig);
	    		/* Add different VLAN tags to the perfect filters. */
	    //		Gmac_Ip_AddVlanTagToRxFilter(INST_GMAC_0, 0U, 0x6003U);
	    //		Gmac_Ip_AddVlanTagToRxFilter(INST_GMAC_0, 1U, 0x6001U);
	    		Gmac_Ip_AddVlanTagToRxFilter(INST_GMAC_0, 2U, 0x2U);

	    		/* Add VLAN tags to the hash table for group filtering. */
	    		Gmac_Ip_AddVlanTagToHashTable(INST_GMAC_0, 0x2U);
	    	}



	    	/* Initialize Ethernet Phy */
	    	test_phy_init();


    //      fls
	C40_Ip_Status = C40_Ip_Init(&C40_Ip_InitCfg);
	while(C40_IP_STATUS_SUCCESS != C40_Ip_Status);

//    /*initializes WDG1*/
//	driverWDGInit();
//	/*disable WDG1*/
//	driverWDGDisable();

	PowerCtrlX(WDI_EN,ON);
	toggle_gpio_output(WDI_PORT,WDI_PIN);

	vPortDefineHeapRegions(xHeapRegions);
	g_sleep_flag = 0;
    /* Create  task */
	xTaskCreate(InitSystem_Entry, "InitSystem_Entry", configMINIMAL_STACK_SIZE * 2, NULL,(tskIDLE_PRIORITY + 2), &InitTask_Handle);
    vTaskStartScheduler();

    for( ;; );

    return 0;
}




void SENDBT_Task(void* pvParameters)
{


    while (1)
    {
    	sendbt_proc();
		vTaskDelay(20);
    }
}

/** @} */
