#include "event.h"

/*****************************************************************************
 *Function   :msd_commend_triger
 *Description:msd 触发后向ecall发送触发源
 *Notes      :
 * @param[in]           none
 * @return              none
 *****************************************************************************/
void  event_msd_commend_triger()
{    
  static int counter = 0;
  while(1){
     vTaskDelay(configTICK_RATE_HZ);
    counter++;
    if(0x3B2 == get_tmpid2_val() )//&& warning_flag == true)
    {
        counter=0;
      //Debug_Printf(PRINT_LEVEL_LOG,"now in issos tmpid = %02x, \r\n",tmpid);
        msg_heard ecall_test;
        ecall_test.type=ECALL;
        ecall_test.len=0;
        xQueueSend(que_to_ECALL, &ecall_test, 1);
        memset(&ecall_test,0,sizeof(msg_heard));
        //通知ECALL ok
        Debug_Printf(PRINT_LEVEL_LOG,"Msd is recv\r\n",pcTaskGetName(NULL));
        //msg_heard senddata = get_warning_send_state(wraning_info_Req);
        msg_heard senddata;
        memset(&senddata,0,sizeof(msg_heard));
        Debug_Printf(PRINT_LEVEL_LOG,"--->wraning_info_Req:%d\r\n",wraning_info_Req);
        switch(wraning_info_Req)
        {
        case 1:strcpy((char *)senddata.data, "Co2WarnForTelm"); break;
        case 2:strcpy((char *)senddata.data, "HvBattLimnIndcn"); break;
        case 3:strcpy((char *)senddata.data, "Trailing"); break;
        case 4:strcpy((char *)senddata.data, "Stolen");break;
        case 5:strcpy((char *)senddata.data, "AUTOCALL"); break;
        case 6:strcpy((char *)senddata.data, "MANUAL"); break;
        }
        senddata.type = OK_MSDISRECV;
        senddata.len = 1;
        
        xQueueSend(que_dbc_to_ecall, &senddata, 1);
        //isSos = false;
        warning_flag = false;
        //tmpid2=0;
        set_tmpid2_val(0);
        return;
       
       
    }//counter >= 8        time_8s_flag == false && warning_flag == true && 0x3B2 == tmpid2 && now_dbcdata.actv.CarModSts1 != 2
    else if(counter ==7  )
    {
      counter=0;
      msg_heard ecall_test;
      set_tmpid2_val(0);
      //tmpid2=0;
      ecall_test.type=ECALL;
      ecall_test.len=0;
      xQueueSend(que_to_ECALL, &ecall_test, 1);
      memset(&ecall_test,0,sizeof(msg_heard));
#if DBC_PRINTF 
      //通知ECALL not ok  
      Debug_Printf(PRINT_LEVEL_LOG,"Msd is not recv\r\n",pcTaskGetName(NULL));
#endif
      //msg_heard senddata = get_warning_send_state(wraning_info_Req);
      msg_heard senddata;
      memset(&senddata,0,sizeof(msg_heard));
       Debug_Printf(PRINT_LEVEL_LOG,"--->wraning_info_Req:%d\r\n",wraning_info_Req);
      switch(wraning_info_Req)
      {
      case 1:strcpy((char *)senddata.data, "Co2WarnForTelm"); break;
      case 2:strcpy((char *)senddata.data, "HvBattLimnIndcn"); break;
      case 3:strcpy((char *)senddata.data, "Trailing"); break;
      case 4:strcpy((char *)senddata.data, "Stolen");break;
      case 5:strcpy((char *)senddata.data, "AUTOCALL"); break;
      case 6:strcpy((char *)senddata.data, "MANUAL"); break;
      }
      senddata.type = ERROR_MSDNOTRECV;
      senddata.len = 1;
      
      xQueueSend(que_dbc_to_ecall, &senddata, 1);
     // isSos = false;
      warning_flag = false;
    
      return;
      }
      else
      {
        Debug_Printf(PRINT_LEVEL_LOG,"-->waite_tcam_mesgee  tmpid2=%d\r\n",get_tmpid2_val() );
       
      
      }
    }
   
}
//use isSrs /   isSos  triger   msd_commend_triger()

/*****************************************************************************
 *Function   :wraning_info_Req_handile
 *Description:判断触发类型
 *Notes      :
 * @param[in]           none
 * @return              none
 *****************************************************************************/
void  event_wraning_info_Req_handile()
{

  //ebug_Printf(PRINT_LEVEL_LOG, "------>wraning_info_Req------------2");
  //msd__triger = xTimerCreate("msd_commend_triger", pdMS_TO_TICKS(1000), pdTRUE, NULL, msd_commend_triger);
   //bug_Printf(PRINT_LEVEL_LOG, "------>wraning_info_Req------------1");

  if(can_handle_flage==1)
  {
    can_handle_flage=0;  
    //normal  wraning_info_Req=0
    if(old_wraning_info_Req==wraning_info_Req || wraning_info_Req == 0 )
    {
      old_wraning_info_Req=wraning_info_Req;
      return ;
    
    }
    Debug_Printf(PRINT_LEVEL_LOG, "------>wraning_info_Req ==%d",wraning_info_Req);
    event_msd_commend_triger();
    old_wraning_info_Req=wraning_info_Req;
    return ;
  
  
  }
  
  //other way to ansys warning_flag
//else if(wraning_info_Req && warning_flag)
//  {
//    Debug_Printf(PRINT_LEVEL_LOG, "------>wraning_info_Req ==%d\n",wraning_info_Req);
//     //xTimerStart(msd__triger, 0);
//    msd_commend_triger();
//     wraning_info_Req=0;
//    
//    //Debug_Printf(PRINT_LEVEL_LOG, "------>wraning_info_Req == WARNING_MANUAL");
//    
//    
//  }
}



